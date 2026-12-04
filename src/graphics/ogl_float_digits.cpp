#include "ogl_float_conversion.h"

namespace nr::graphics {

// rend_ogl.dll 0x1005aa67, 37 bytes. Keep the original native move target.
void __cdecl insert_ogl_float_bytes_1005aa67(char* text, std::int32_t count) {
    if (count != 0) {
        const auto size = ogl_strlen_1005d2d0(text) + 1u;
        move_ogl_memory_10060020(ogl_float_offset(text, count), text, size);
    }
}

// rend_ogl.dll 0x1005fd40, 119 bytes.
void __cdecl round_ogl_float_digits_1005fd40(char* output, std::int32_t count, OglStrflt* record) {
    const char* digits = record->digits;
    ogl_float_byte(output) = '0';
    char* cursor = output + 1;
    auto rounding_count = count;
    if (count > 0) {
        rounding_count = 0;
        do {
            char digit = ogl_float_read(digits);
            if (digit != 0) ++digits;
            else digit = '0';
            ogl_float_byte(cursor++) = digit;
        } while (--count != 0);
    }
    ogl_float_byte(cursor) &= 0;
    if (rounding_count >= 0 && static_cast<signed char>(ogl_float_read(digits)) >= '5') {
        while (ogl_float_read(--cursor) == '9') ogl_float_byte(cursor) = '0';
        ++ogl_float_byte(cursor);
    }
    if (ogl_float_read(output) == '1') {
        auto* point = reinterpret_cast<volatile std::uint32_t*>(&record->decimal_point);
        ++*point;
    } else {
        const auto size = ogl_strlen_1005d2d0(output + 1) + 1u;
        move_ogl_memory_10060020(output, output + 1, size);
    }
}

// rend_ogl.dll 0x1005fdb7, 92 bytes. The outgoing packed argument contains ten initialized bytes.
OglStrflt* __cdecl convert_ogl_float_digits_1005fdb7(double value, OglStrflt* output, char* scratch) {
    OglExtendedSlot extended;
    OglDecimalDigits result;
    extend_ogl_double_1005fe13(&extended.value, &value);
    const auto status = convert_ogl_extended_digits_10063624(extended.value, 17, 0, &result);
    volatile OglStrflt* stored = output;
    const volatile OglDecimalDigits* converted = &result;
    stored->status = status;
    stored->sign = converted->sign;
    stored->decimal_point = converted->decimal_point;
    ogl_strcpy_1005fed0(scratch, result.digits);
    stored->digits = scratch;
    return output;
}

}
