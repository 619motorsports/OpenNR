#include "rts_native_float_conversion.h"

namespace nr::physics {
// rts.dll 0x1001a017, 97 bytes. The original scratch extent is 24 + 16 bytes.
char* __cdecl rts_cftoe_1001a017(const double* value, char* buffer, std::int32_t precision,
                               std::int32_t capitals) {
    char digits[24];
    RtsStrflt record;
    double argument;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fstp qword ptr [argument]
    }
    rts_fltout_1001f287(argument, &record, digits);
    rts_fptostr_1001f210(buffer + (precision > 0) + (record.sign == '-'),
                       rts_float_add(precision, 1), &record);
    return rts_cftoe_l_1001a078(buffer, precision, capitals, &record, 0);
}

// rts.dll 0x1001a13a, 85 bytes.
char* __cdecl rts_cftof_1001a13a(const double* value, char* buffer, std::int32_t precision) {
    char digits[24];
    RtsStrflt record;
    double argument;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fstp qword ptr [argument]
    }
    rts_fltout_1001f287(argument, &record, digits);
    rts_fptostr_1001f210(buffer + (record.sign == '-'),
                       rts_float_add(record.decimal_point, precision), &record);
    return rts_cftof_l_1001a18f(buffer, precision, &record, 0);
}

// rts.dll 0x1001a236, 147 bytes.
void __cdecl rts_cftog_1001a236(const double* value, char* buffer, std::int32_t precision,
                              std::int32_t capitals) {
    char digits[24];
    RtsStrflt record;
    double argument;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fstp qword ptr [argument]
    }
    rts_fltout_1001f287(argument, &record, digits);
    const auto before = rts_float_add(record.decimal_point, -1);
    char* rounded = buffer + (record.sign == '-');
    rts_fptostr_1001f210(rounded, precision, &record);
    const auto after = rts_float_add(record.decimal_point, -1);
    if (after < -4 || after >= precision) {
        rts_cftoe_l_1001a078(buffer, precision, capitals, &record, 1);
    } else {
        if (before < after) {
            char character;
            do { character = rts_float_read(rounded++); } while (character != 0);
            rts_float_byte(rounded - 2) &= character;
        }
        rts_cftof_l_1001a18f(buffer, precision, &record, 1);
    }
}

// rts.dll 0x1001a078, 194 bytes.
char* __cdecl rts_cftoe_l_1001a078(char* buffer, std::int32_t precision, std::int32_t capitals,
                                 RtsStrflt* record, char mode) {
    if (mode != 0) rts_float_insert_1001a31a(buffer + (record->sign == '-'), precision > 0);
    char* cursor = buffer;
    if (record->sign == '-') {
        rts_float_byte(cursor++) = '-';
    }
    if (precision > 0) {
        rts_float_byte(cursor) = rts_float_read(cursor + 1);
        ++cursor;
        rts_float_byte(cursor) = *reinterpret_cast<volatile char*>(&rts_decimal_point_1002c840);
    }
    char* tail = rts_strcpy(rts_float_offset(cursor, rts_float_add(precision, mode == 0)),
                            rts_exponent_template_100255f8);
    if (capitals != 0) rts_float_byte(tail) = 'E';
    if (rts_float_read(record->digits) != '0') {
        auto exponent = rts_float_add(record->decimal_point, -1);
        if (exponent < 0) {
            exponent = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(exponent));
            rts_float_byte(tail + 1) = '-';
        }
        if (exponent >= 100) {
            rts_float_byte(tail + 2) += static_cast<char>(exponent / 100);
            exponent %= 100;
        }
        if (exponent >= 10) {
            rts_float_byte(tail + 3) += static_cast<char>(exponent / 10);
            exponent %= 10;
        }
        rts_float_byte(tail + 4) += static_cast<char>(exponent);
    }
    return buffer;
}

// rts.dll 0x1001a18f, 167 bytes.
char* __cdecl rts_cftof_l_1001a18f(char* buffer, std::int32_t precision, RtsStrflt* record, char mode) {
    const auto decimal = record->decimal_point;
    if (mode != 0 && rts_float_add(decimal, -1) == precision) {
        char* end = rts_float_offset(buffer + (record->sign == '-'), rts_float_add(decimal, -1));
        rts_float_byte(end) = '0';
        rts_float_byte(end + 1) &= 0;
    }
    char* cursor = buffer;
    if (record->sign == '-') rts_float_byte(cursor++) = '-';
    if (record->decimal_point <= 0) {
        rts_float_insert_1001a31a(cursor, 1);
        rts_float_byte(cursor++) = '0';
    } else cursor = rts_float_offset(cursor, record->decimal_point);
    if (precision > 0) {
        rts_float_insert_1001a31a(cursor, 1);
        rts_float_byte(cursor) = *reinterpret_cast<volatile char*>(&rts_decimal_point_1002c840);
        const auto point = record->decimal_point;
        ++cursor;
        if (point < 0) {
            const auto count = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(point));
            if (mode != 0 || precision >= count) precision = count;
            rts_float_insert_1001a31a(cursor, precision);
            rts_profile_fill_bytes_1001e930(cursor, '0', static_cast<std::uint32_t>(precision));
        }
    }
    return buffer;
}

}
