#include "ogl_float_conversion.h"

namespace nr::graphics {
// rend_ogl.dll 0x1005a764, 97 bytes. The original scratch extent is 24 + 16 bytes.
char* __cdecl format_ogl_exponential_1005a764(const double* value, char* buffer, std::int32_t precision,
                               std::int32_t capitals) {
    char digits[24];
    OglStrflt record;
    double argument;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fstp qword ptr [argument]
    }
    convert_ogl_float_digits_1005fdb7(argument, &record, digits);
    round_ogl_float_digits_1005fd40(buffer + (precision > 0) + (record.sign == '-'),
                       ogl_float_add(precision, 1), &record);
    return render_ogl_exponential_1005a7c5(buffer, precision, capitals, &record, 0);
}

// rend_ogl.dll 0x1005a887, 85 bytes.
char* __cdecl format_ogl_fixed_1005a887(const double* value, char* buffer, std::int32_t precision) {
    char digits[24];
    OglStrflt record;
    double argument;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fstp qword ptr [argument]
    }
    convert_ogl_float_digits_1005fdb7(argument, &record, digits);
    round_ogl_float_digits_1005fd40(buffer + (record.sign == '-'),
                       ogl_float_add(record.decimal_point, precision), &record);
    return render_ogl_fixed_1005a8dc(buffer, precision, &record, 0);
}

// rend_ogl.dll 0x1005a983, 147 bytes.
void __cdecl format_ogl_general_1005a983(const double* value, char* buffer, std::int32_t precision,
                              std::int32_t capitals) {
    char digits[24];
    OglStrflt record;
    double argument;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fstp qword ptr [argument]
    }
    convert_ogl_float_digits_1005fdb7(argument, &record, digits);
    const auto before = ogl_float_add(record.decimal_point, -1);
    char* rounded = buffer + (record.sign == '-');
    round_ogl_float_digits_1005fd40(rounded, precision, &record);
    const auto after = ogl_float_add(record.decimal_point, -1);
    if (after < -4 || after >= precision) {
        render_ogl_exponential_1005a7c5(buffer, precision, capitals, &record, 1);
    } else {
        if (before < after) {
            char character;
            do { character = ogl_float_read(rounded++); } while (character != 0);
            ogl_float_byte(rounded - 2) &= character;
        }
        render_ogl_fixed_1005a8dc(buffer, precision, &record, 1);
    }
}

// rend_ogl.dll 0x1005a7c5, 194 bytes.
char* __cdecl render_ogl_exponential_1005a7c5(char* buffer, std::int32_t precision, std::int32_t capitals,
                                 OglStrflt* record, char mode) {
    if (mode != 0) insert_ogl_float_bytes_1005aa67(buffer + (record->sign == '-'), precision > 0);
    char* cursor = buffer;
    if (record->sign == '-') {
        ogl_float_byte(cursor++) = '-';
    }
    if (precision > 0) {
        ogl_float_byte(cursor) = ogl_float_read(cursor + 1);
        ++cursor;
        ogl_float_byte(cursor) = *reinterpret_cast<volatile char*>(&ogl_decimal_point_10072bb0);
    }
    char* tail = ogl_strcpy_1005fed0(ogl_float_offset(cursor, ogl_float_add(precision, mode == 0)),
                            ogl_exponent_template_10067448);
    if (capitals != 0) ogl_float_byte(tail) = 'E';
    if (ogl_float_read(record->digits) != '0') {
        auto exponent = ogl_float_add(record->decimal_point, -1);
        if (exponent < 0) {
            exponent = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(exponent));
            ogl_float_byte(tail + 1) = '-';
        }
        if (exponent >= 100) {
            ogl_float_byte(tail + 2) += static_cast<char>(exponent / 100);
            exponent %= 100;
        }
        if (exponent >= 10) {
            ogl_float_byte(tail + 3) += static_cast<char>(exponent / 10);
            exponent %= 10;
        }
        ogl_float_byte(tail + 4) += static_cast<char>(exponent);
    }
    return buffer;
}

// rend_ogl.dll 0x1005a8dc, 167 bytes.
char* __cdecl render_ogl_fixed_1005a8dc(char* buffer, std::int32_t precision, OglStrflt* record, char mode) {
    const auto decimal = record->decimal_point;
    if (mode != 0 && ogl_float_add(decimal, -1) == precision) {
        char* end = ogl_float_offset(buffer + (record->sign == '-'), ogl_float_add(decimal, -1));
        ogl_float_byte(end) = '0';
        ogl_float_byte(end + 1) &= 0;
    }
    char* cursor = buffer;
    if (record->sign == '-') ogl_float_byte(cursor++) = '-';
    if (record->decimal_point <= 0) {
        insert_ogl_float_bytes_1005aa67(cursor, 1);
        ogl_float_byte(cursor++) = '0';
    } else cursor = ogl_float_offset(cursor, record->decimal_point);
    if (precision > 0) {
        insert_ogl_float_bytes_1005aa67(cursor, 1);
        ogl_float_byte(cursor) = *reinterpret_cast<volatile char*>(&ogl_decimal_point_10072bb0);
        const auto point = record->decimal_point;
        ++cursor;
        if (point < 0) {
            const auto count = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(point));
            if (mode != 0 || precision >= count) precision = count;
            insert_ogl_float_bytes_1005aa67(cursor, precision);
            zero_ogl_memory_1005ffc0(cursor, '0', static_cast<std::uint32_t>(precision));
        }
    }
    return buffer;
}

}
