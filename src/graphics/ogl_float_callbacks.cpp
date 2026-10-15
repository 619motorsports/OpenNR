#include "ogl_float_conversion.h"

namespace nr::graphics {

// rend_ogl.dll 0x1005aa16, 81 bytes. The caller uses only the output buffer.
void __cdecl format_ogl_float_1005aa16(const double* value, char* buffer, std::int32_t format,
                                 std::int32_t precision, std::int32_t capitals) {
    if (format == 'e' || format == 'E') format_ogl_exponential_1005a764(value, buffer, precision, capitals);
    else if (format == 'f') format_ogl_fixed_1005a887(value, buffer, precision);
    else format_ogl_general_1005a983(value, buffer, precision, capitals);
}

// rend_ogl.dll 0x1005a726, 62 bytes.
void __cdecl assign_ogl_float_1005a726(std::int32_t is_double, void* destination, const char* text) {
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    if (is_double != 0) {
        std::uint32_t converted[2];
        parse_ogl_double_1005fce6(converted, text);
        output[0] = converted[0];
        output[1] = converted[1];
    } else {
        parse_ogl_single_1005fd13(&text, text);
        output[0] = *reinterpret_cast<volatile std::uint32_t*>(&text);
    }
}

// rend_ogl.dll 0x1005a666, 90 bytes.
void __cdecl insert_ogl_decimal_1005a666(char* text) {
    if (lower_ogl_float_character_1005f81a(static_cast<signed char>(ogl_float_read(text))) != 'e') {
        for (;;) {
            ++text;
            const bool multibyte = ogl_multibyte_width_10072bac > 1;
            const auto character = static_cast<signed char>(ogl_float_read(text));
            const auto digit = multibyte
                ? classify_ogl_character_1005d34b(character, 4)
                : *reinterpret_cast<const volatile std::uint8_t*>(
                    reinterpret_cast<const char*>(ogl_character_types_100729a0) + character * 2) & 4;
            if (digit == 0) break;
        }
    }
    const auto decimal = *reinterpret_cast<volatile char*>(&ogl_decimal_point_10072bb0);
    char previous = ogl_float_read(text);
    ogl_float_byte(text) = decimal;
    ++text;
    char written;
    do {
        const auto next = ogl_float_read(text);
        ogl_float_byte(text) = previous;
        previous = next;
        written = ogl_float_read(text++);
    } while (written != 0);
}

// rend_ogl.dll 0x1005a70e, 24 bytes. Ordered comparison includes both signed zeros.
std::int32_t __cdecl sign_ogl_float_1005a70e(const double* value) {
    std::uint16_t status;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fcomp qword ptr [ogl_float_zero_10067440]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x100) == 0;
}

}
