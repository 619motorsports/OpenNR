#include "rts_native_float_conversion.h"

namespace nr::physics {

// rts.dll 0x1001a2c9, 81 bytes. The caller uses only the output buffer.
void __cdecl rts_cfltcvt_1001a2c9(const double* value, char* buffer, std::int32_t format,
                                 std::int32_t precision, std::int32_t capitals) {
    if (format == 'e' || format == 'E') rts_cftoe_1001a017(value, buffer, precision, capitals);
    else if (format == 'f') rts_cftof_1001a13a(value, buffer, precision);
    else rts_cftog_1001a236(value, buffer, precision, capitals);
}

// rts.dll 0x10019fd9, 62 bytes.
void __cdecl rts_fassign_10019fd9(std::int32_t is_double, void* destination, const char* text) {
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    if (is_double != 0) {
        std::uint32_t converted[2];
        rts_atodbl_1001f188(converted, text);
        output[0] = converted[0];
        output[1] = converted[1];
    } else {
        rts_atoflt_1001f1e3(&text, text);
        output[0] = *reinterpret_cast<volatile std::uint32_t*>(&text);
    }
}

// rts.dll 0x10019f19, 90 bytes.
void __cdecl rts_forcdecpt_10019f19(char* text) {
    if (rts_tolower_10017968(static_cast<signed char>(rts_float_read(text))) != 'e') {
        for (;;) {
            ++text;
            const bool multibyte = rts_profile_multibyte_width_1002c83c > 1;
            const auto character = static_cast<signed char>(rts_float_read(text));
            const auto digit = multibyte
                ? rts_isctype(character, 4)
                : *reinterpret_cast<const volatile std::uint8_t*>(
                    reinterpret_cast<const char*>(rts_profile_character_pointer_1002c630) + character * 2) & 4;
            if (digit == 0) break;
        }
    }
    const auto decimal = *reinterpret_cast<volatile char*>(&rts_decimal_point_1002c840);
    char previous = rts_float_read(text);
    rts_float_byte(text) = decimal;
    ++text;
    char written;
    do {
        const auto next = rts_float_read(text);
        rts_float_byte(text) = previous;
        previous = next;
        written = rts_float_read(text++);
    } while (written != 0);
}

// rts.dll 0x10019fc1, 24 bytes. Ordered comparison includes both signed zeros.
std::int32_t __cdecl rts_positive_10019fc1(const double* value) {
    std::uint16_t status;
    __asm {
        mov eax, value
        fld qword ptr [eax]
        fcomp qword ptr [rts_float_zero_100255f0]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x100) == 0;
}

}
