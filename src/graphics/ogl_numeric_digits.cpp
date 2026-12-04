#include "ogl_numeric_backends.h"

namespace nr::graphics {

// rend_ogl.dll 0x10063624, 659 bytes. Negative precision retains the native unchecked buffer access.
std::int32_t __cdecl convert_ogl_extended_digits_10063624(OglExtended10 input, std::int32_t precision,
                                      std::int32_t mode, OglDecimalDigits* output) {
    auto* stored = reinterpret_cast<volatile OglDecimalDigits*>(output);
    const auto exponent = input.exponent & 0x7fff;
    const auto sign = input.exponent & 0x8000;
    OglWord96 tenth{{0xcccccccc, 0xcccccccc, 0x3ffbcccc}};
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
            diagnostic = ogl_signaling_nan_10067a28;
            count = 6;
        } else if (sign != 0 && input.high == 0xc0000000 && input.low == 0) {
            diagnostic = ogl_indefinite_10067a20;
            count = 5;
        } else if (input.high == 0x80000000 && input.low == 0) {
            diagnostic = ogl_infinity_10067a18;
            count = 5;
        } else {
            diagnostic = ogl_quiet_nan_10067a10;
            count = 6;
        }
        ogl_strcpy_1005fed0(output->digits, diagnostic);
        stored->digit_count = count;
        return 0;
    }
    OglWord96 scaled;
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(&scaled);
    *reinterpret_cast<volatile std::uint16_t*>(bytes) = 0;
    *reinterpret_cast<volatile std::uint16_t*>(bytes + 10) = static_cast<std::uint16_t>(exponent);
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 6) = input.high;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 2) = input.low;
    const auto estimate = static_cast<std::int32_t>(
        ((exponent >> 8) + (input.high >> 24) * 2) * 0x4d +
        0xecbced0cu + exponent * 0x4d10) >> 16;
    auto decimal_point = estimate;
    scale_ogl_decimal_10063f62(reinterpret_cast<OglExtended12*>(&scaled),
                       -static_cast<std::int32_t>(static_cast<std::int16_t>(estimate)), 1);
    if (*reinterpret_cast<volatile std::uint16_t*>(bytes + 10) >= 0x3fff) {
        ++decimal_point;
        multiply_ogl_extended_10063d42(reinterpret_cast<OglExtended12*>(&scaled),
                              reinterpret_cast<const OglExtended12*>(&tenth));
    }
    stored->decimal_point = static_cast<std::int16_t>(decimal_point);
    auto count = precision;
    if ((mode & 1) != 0) {
        count = ogl_float_add(precision, static_cast<std::int16_t>(decimal_point));
        if (count <= 0) return zero();
    }
    if (count > 21) count = 21;
    const auto shift = *reinterpret_cast<volatile std::uint16_t*>(bytes + 10) - 0x3ffe;
    *reinterpret_cast<volatile std::uint16_t*>(bytes + 10) &= 0;
    for (unsigned i = 0; i != 8; ++i) shiftleft_ogl_words_10063502(&scaled);
    if (shift < 0) {
        for (unsigned i = (-shift) & 0xff; i != 0; --i) shiftright_ogl_words_10063530(&scaled);
    }
    char* cursor = output->digits;
    const auto generated = ogl_float_add(count, 1);
    if (generated > 0) {
        for (auto remaining = generated; remaining != 0; --remaining) {
            OglWord96 saved{{scaled.words[0], scaled.words[1], scaled.words[2]}};
            shiftleft_ogl_words_10063502(&scaled);
            shiftleft_ogl_words_10063502(&scaled);
            add_ogl_words_100634a4(&scaled, &saved);
            shiftleft_ogl_words_10063502(&scaled);
            const auto digit = bytes[11];
            bytes[11] &= 0;
            ogl_float_byte(cursor++) = static_cast<char>(digit + '0');
        }
    }
    const auto rounding_digit = static_cast<std::int8_t>(ogl_float_read(ogl_float_offset(cursor, -1)));
    auto* last = ogl_float_offset(cursor, -2);
    const auto at_or_after_start = [&] {
        return reinterpret_cast<std::uintptr_t>(last) >= reinterpret_cast<std::uintptr_t>(output->digits);
    };
    if (rounding_digit >= '5') {
        while (at_or_after_start() && ogl_float_read(last) == '9') {
            ogl_float_byte(last) = '0';
            last = ogl_float_offset(last, -1);
        }
        if (!at_or_after_start()) {
            last = ogl_float_offset(last, 1);
            ++stored->decimal_point;
        }
        ++ogl_float_byte(last);
    } else {
        while (at_or_after_start() && ogl_float_read(last) == '0') last = ogl_float_offset(last, -1);
        if (!at_or_after_start()) return zero();
    }
    const auto digit_count = static_cast<std::uint8_t>(
        reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(output) - 3);
    stored->digit_count = digit_count;
    ogl_float_byte(ogl_float_offset(reinterpret_cast<char*>(output),
                                  static_cast<std::int8_t>(digit_count) + 4)) &= 0;
    return 1;
}

}
