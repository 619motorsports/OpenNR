#include "rts_native_float_conversion.h"

namespace nr::physics {

// rts.dll 0x1001a31a, 37 bytes. Keep the original unsafe native move target.
void __cdecl rts_float_insert_1001a31a(char* text, std::int32_t count) {
    if (count != 0) {
        const auto size = rts_strlen(text) + 1u;
        rts_profile_move_bytes_1001f3a0(rts_float_offset(text, count), text, size);
    }
}

// rts.dll 0x1001f210, 119 bytes.
void __cdecl rts_fptostr_1001f210(char* output, std::int32_t count, RtsStrflt* record) {
    const char* digits = record->digits;
    rts_float_byte(output) = '0';
    char* cursor = output + 1;
    auto rounding_count = count;
    if (count > 0) {
        rounding_count = 0;
        do {
            char digit = rts_float_read(digits);
            if (digit != 0) ++digits;
            else digit = '0';
            rts_float_byte(cursor++) = digit;
        } while (--count != 0);
    }
    rts_float_byte(cursor) &= 0;
    if (rounding_count >= 0 && static_cast<signed char>(rts_float_read(digits)) >= '5') {
        while (rts_float_read(--cursor) == '9') rts_float_byte(cursor) = '0';
        ++rts_float_byte(cursor);
    }
    if (rts_float_read(output) == '1') {
        auto* point = reinterpret_cast<volatile std::uint32_t*>(&record->decimal_point);
        ++*point;
    } else {
        const auto size = rts_strlen(output + 1) + 1u;
        rts_profile_move_bytes_1001f3a0(output, output + 1, size);
    }
}

// rts.dll 0x1001f287, 92 bytes. The outgoing packed argument contains ten initialized bytes.
RtsStrflt* __cdecl rts_fltout_1001f287(double value, RtsStrflt* output, char* scratch) {
    RtsExtendedSlot extended;
    RtsDecimalDigits result;
    rts_dtold_1001f2e3(&extended.value, &value);
    const auto status = rts_ldtoa_10022750(extended.value, 17, 0, &result);
    volatile RtsStrflt* stored = output;
    const volatile RtsDecimalDigits* converted = &result;
    stored->status = status;
    stored->sign = converted->sign;
    stored->decimal_point = converted->decimal_point;
    rts_strcpy(scratch, result.digits);
    stored->digits = scratch;
    return output;
}

}
