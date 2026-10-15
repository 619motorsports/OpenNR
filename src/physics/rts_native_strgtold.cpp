#include "rts_native_float_binary.h"

namespace nr::physics {

// rts.dll 0x10022243, 1185 bytes. The native states retain their rollback and rounding rules.
std::int32_t __cdecl rts_strgtold12_10022243(RtsExtended12* output, const char** end,
    const char* text, std::int32_t keep_extra, std::int32_t default_exponent,
    std::int32_t default_fraction, std::int32_t implicit_exponent) {
    enum State { initial, leading_zero, signed_value, integer, fraction, initial_point,
                 exponent_marker, exponent_sign, exponent_zero, exponent_digits, done, implicit_sign };
    State state = initial;
    std::int8_t digits[25];
    auto* next_digit = digits;
    std::uint32_t digit_count = 0;
    std::uint32_t sign = 0;
    bool valid = false;
    bool point_seen = false;
    bool exponent_seen = false;
    std::int32_t exponent_direction = 1;
    std::int32_t exponent_value = 0;
    std::int32_t scale = 0;
    const char* rollback = text;
    const char* cursor = text;
    const auto read = [](const char* p) {
        return *reinterpret_cast<const volatile std::uint8_t*>(p);
    };
    const auto is_digit = [](std::uint8_t character) {
        if (*reinterpret_cast<volatile std::int32_t*>(&rts_profile_multibyte_width_1002c83c) > 1) {
            return rts_isctype(character, 4) != 0;
        }
        auto* table = *reinterpret_cast<std::uint16_t* volatile*>(&rts_profile_character_pointer_1002c630);
        return (*reinterpret_cast<const volatile std::uint8_t*>(
                    reinterpret_cast<const std::uint8_t*>(table) + character * 2) & 4) != 0;
    };
    const auto nonzero_digit = [](std::uint8_t character) {
        return static_cast<std::int8_t>(character) >= '1' && static_cast<std::int8_t>(character) <= '9';
    };
    const auto decimal = [] {
        return *reinterpret_cast<volatile std::uint8_t*>(&rts_decimal_point_1002c840);
    };
    for (;;) {
        const auto character = read(cursor);
        if (character != ' ' && character != '\t' && character != '\n' && character != '\r') break;
        ++cursor;
    }
    const char* finished;
    for (;;) {
        auto character = read(cursor++);
        switch (state) {
        case initial:
        case signed_value:
            if (nonzero_digit(character)) {
                state = integer;
                --cursor;
            } else if (character == decimal()) {
                state = initial_point;
            } else if (state == initial && character == '+') {
                sign = 0;
                state = signed_value;
            } else if (state == initial && character == '-') {
                sign = 0x8000;
                state = signed_value;
            } else if (character == '0') {
                state = leading_zero;
            } else {
                finished = state == signed_value ? rollback : cursor - 1;
                goto parsed;
            }
            break;
        case leading_zero:
            valid = true;
            if (nonzero_digit(character)) {
                state = integer;
                --cursor;
                break;
            }
            if (character == decimal()) {
                state = fraction;
                break;
            }
            if (character == '0') break;
            goto after_mantissa;
        case integer:
            valid = true;
            while (is_digit(character)) {
                if (digit_count < 25) {
                    ++digit_count;
                    *next_digit++ = static_cast<std::int8_t>(character - '0');
                } else scale = rts_float_add(scale, 1);
                character = read(cursor++);
            }
            if (character == decimal()) {
                state = fraction;
                break;
            }
            goto after_mantissa;
        case fraction:
            valid = true;
            point_seen = true;
            if (digit_count == 0) {
                while (character == '0') {
                    scale = rts_float_add(scale, -1);
                    character = read(cursor++);
                }
            }
            while (is_digit(character)) {
                if (digit_count < 25) {
                    ++digit_count;
                    scale = rts_float_add(scale, -1);
                    *next_digit++ = static_cast<std::int8_t>(character - '0');
                }
                character = read(cursor++);
            }
            goto after_mantissa;
        case initial_point:
            point_seen = true;
            if (is_digit(character)) {
                state = fraction;
                --cursor;
                break;
            }
            finished = rollback;
            goto parsed;
        case exponent_marker:
            rollback = cursor - 2;
            if (nonzero_digit(character)) {
                state = exponent_digits;
                --cursor;
            } else if (character == '+') {
                state = exponent_sign;
            } else if (character == '-') {
                exponent_direction = -1;
                state = exponent_sign;
            } else if (character == '0') {
                state = exponent_zero;
            } else {
                finished = rollback;
                goto parsed;
            }
            break;
        case exponent_sign:
            if (nonzero_digit(character)) {
                state = exponent_digits;
                --cursor;
            } else if (character == '0') {
                state = exponent_zero;
            } else {
                finished = rollback;
                goto parsed;
            }
            break;
        case exponent_zero:
            exponent_seen = true;
            while (character == '0') character = read(cursor++);
            if (nonzero_digit(character)) {
                state = exponent_digits;
                --cursor;
                break;
            }
            finished = cursor - 1;
            goto parsed;
        case exponent_digits:
            exponent_seen = true;
            exponent_value = 0;
            while (is_digit(character)) {
                exponent_value = static_cast<std::int32_t>(
                    static_cast<std::uint32_t>(exponent_value) * 10 +
                    static_cast<std::int8_t>(character) - '0');
                if (exponent_value > 5200) {
                    exponent_value = 5201;
                    break;
                }
                character = read(cursor++);
            }
            while (is_digit(character)) character = read(cursor++);
            finished = cursor - 1;
            goto parsed;
        case implicit_sign:
            if (implicit_exponent == 0) {
                state = done;
                finished = --cursor;
                goto parsed;
            }
            rollback = cursor - 1;
            if (character == '+') {
                state = exponent_sign;
            } else if (character == '-') {
                exponent_direction = -1;
                state = exponent_sign;
            } else {
                finished = rollback;
                goto parsed;
            }
            break;
        case done:
            finished = cursor;
            goto parsed;
        }
        continue;
    after_mantissa:
        if (character == '+' || character == '-') {
            state = implicit_sign;
            --cursor;
        } else if ((static_cast<std::int8_t>(character) >= 'D' && static_cast<std::int8_t>(character) <= 'E') ||
                   (static_cast<std::int8_t>(character) >= 'd' && static_cast<std::int8_t>(character) <= 'e')) {
            state = exponent_marker;
        } else {
            finished = cursor - 1;
            goto parsed;
        }
    }
parsed:
    *reinterpret_cast<const char* volatile*>(end) = finished;
    std::uint32_t low = 0, middle = 0, high = 0, result_exponent = 0;
    std::int32_t status = valid ? 0 : 4;
    if (valid) {
        if (digit_count > 24) {
            // The native code increments digit 24 from its own value, then discards digit 25.
            if (digits[23] >= 5) ++digits[23];
            digit_count = 24;
            --next_digit;
            scale = rts_float_add(scale, 1);
        }
        if (digit_count != 0) {
            while (*--next_digit == 0) {
                --digit_count;
                scale = rts_float_add(scale, 1);
            }
            struct { RtsWord96 words; std::uint32_t untouched; } value;
            rts_digits12_1002217c(digits, digit_count, &value.words);
            if (exponent_direction < 0) exponent_value = static_cast<std::int32_t>(0u - exponent_value);
            auto power = rts_float_add(exponent_value, scale);
            if (!exponent_seen) power = rts_float_add(power, default_exponent);
            if (!point_seen) power = rts_float_add(power, static_cast<std::int32_t>(0u - default_fraction));
            if (power > 5200) {
                high = 0x80000000;
                result_exponent = 0x7fff;
                status = 2;
            } else if (power < -5200) {
                status = 1;
            } else {
                rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&value.words), power, keep_extra);
                const auto* bytes = reinterpret_cast<const volatile std::uint8_t*>(&value);
                low = *reinterpret_cast<const volatile std::uint32_t*>(bytes);
                middle = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 2);
                high = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 6);
                result_exponent = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 10);
            }
        }
    }
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(output);
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 6) = high;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 2) = middle;
    *reinterpret_cast<volatile std::uint16_t*>(bytes + 10) = static_cast<std::uint16_t>(result_exponent | sign);
    *reinterpret_cast<volatile std::uint16_t*>(bytes) = static_cast<std::uint16_t>(low);
    return status;
}

}
