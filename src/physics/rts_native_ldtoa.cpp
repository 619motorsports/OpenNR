#include "rts_native_float_binary.h"

namespace nr::physics {

// rts.dll 0x10022750, 659 bytes. Negative precision retains the native unchecked buffer access.
std::int32_t __cdecl rts_ldtoa_10022750(RtsExtended10 input, std::int32_t precision,
                                      std::int32_t mode, RtsDecimalDigits* output) {
    auto* stored = reinterpret_cast<volatile RtsDecimalDigits*>(output);
    const auto exponent = input.exponent & 0x7fff;
    const auto sign = input.exponent & 0x8000;
    RtsWord96 tenth{{0xcccccccc, 0xcccccccc, 0x3ffbcccc}};
    stored->sign = sign == 0 ? ' ' : '-';
    const auto zero = [&] {
        stored->decimal_point &= 0;
        stored->sign = ' ';
        stored->digit_count = 1;
        stored->digits[0] = '0';
        stored->digits[1] &= 0;
        return 1;
    };
    if (exponent == 0 && input.high == 0 && input.low == 0) return zero();
    if (exponent == 0x7fff) {
        stored->decimal_point = 1;
        const char* diagnostic;
        std::uint8_t count;
        if ((input.high != 0x80000000 || input.low != 0) && (input.high & 0x40000000) == 0) {
            diagnostic = rts_signaling_nan_100260b4;
            count = 6;
        } else if (sign != 0 && input.high == 0xc0000000 && input.low == 0) {
            diagnostic = rts_indefinite_100260ac;
            count = 5;
        } else if (input.high == 0x80000000 && input.low == 0) {
            diagnostic = rts_infinity_100260a4;
            count = 5;
        } else {
            diagnostic = rts_quiet_nan_1002609c;
            count = 6;
        }
        rts_strcpy(output->digits, diagnostic);
        stored->digit_count = count;
        return 0;
    }
    RtsWord96 scaled;
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(&scaled);
    *reinterpret_cast<volatile std::uint16_t*>(bytes) = 0;
    *reinterpret_cast<volatile std::uint16_t*>(bytes + 10) = static_cast<std::uint16_t>(exponent);
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 6) = input.high;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 2) = input.low;
    const auto estimate = static_cast<std::int32_t>(
        ((exponent >> 8) + (input.high >> 24) * 2) * 0x4d +
        0xecbced0cu + exponent * 0x4d10) >> 16;
    auto decimal_point = estimate;
    rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&scaled),
                       -static_cast<std::int32_t>(static_cast<std::int16_t>(estimate)), 1);
    if (*reinterpret_cast<volatile std::uint16_t*>(bytes + 10) >= 0x3fff) {
        ++decimal_point;
        rts_multiply12_10023a6c(reinterpret_cast<RtsExtended12*>(&scaled),
                              reinterpret_cast<const RtsExtended12*>(&tenth));
    }
    stored->decimal_point = static_cast<std::int16_t>(decimal_point);
    auto count = precision;
    if ((mode & 1) != 0) {
        count = rts_float_add(precision, static_cast<std::int16_t>(decimal_point));
        if (count <= 0) return zero();
    }
    if (count > 21) count = 21;
    const auto shift = *reinterpret_cast<volatile std::uint16_t*>(bytes + 10) - 0x3ffe;
    *reinterpret_cast<volatile std::uint16_t*>(bytes + 10) &= 0;
    for (unsigned i = 0; i != 8; ++i) rts_shl12_10022121(&scaled);
    if (shift < 0) {
        for (unsigned i = (-shift) & 0xff; i != 0; --i) rts_shr12_1002214f(&scaled);
    }
    char* cursor = output->digits;
    const auto generated = rts_float_add(count, 1);
    if (generated > 0) {
        for (auto remaining = generated; remaining != 0; --remaining) {
            RtsWord96 saved{{scaled.words[0], scaled.words[1], scaled.words[2]}};
            rts_shl12_10022121(&scaled);
            rts_shl12_10022121(&scaled);
            rts_add12_100220c3(&scaled, &saved);
            rts_shl12_10022121(&scaled);
            const auto digit = bytes[11];
            bytes[11] &= 0;
            rts_float_byte(cursor++) = static_cast<char>(digit + '0');
        }
    }
    const auto rounding_digit = static_cast<std::int8_t>(rts_float_read(rts_float_offset(cursor, -1)));
    auto* last = rts_float_offset(cursor, -2);
    const auto at_or_after_start = [&] {
        return reinterpret_cast<std::uintptr_t>(last) >= reinterpret_cast<std::uintptr_t>(output->digits);
    };
    if (rounding_digit >= '5') {
        while (at_or_after_start() && rts_float_read(last) == '9') {
            rts_float_byte(last) = '0';
            last = rts_float_offset(last, -1);
        }
        if (!at_or_after_start()) {
            last = rts_float_offset(last, 1);
            ++stored->decimal_point;
        }
        ++rts_float_byte(last);
    } else {
        while (at_or_after_start() && rts_float_read(last) == '0') last = rts_float_offset(last, -1);
        if (!at_or_after_start()) return zero();
    }
    const auto digit_count = static_cast<std::uint8_t>(
        reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(output) - 3);
    stored->digit_count = digit_count;
    rts_float_byte(rts_float_offset(reinterpret_cast<char*>(output),
                                  static_cast<std::int8_t>(digit_count) + 4)) &= 0;
    return 1;
}

}
