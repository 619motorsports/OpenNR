#include "crt_multibyte.h"

namespace nr2003::core {

// NR2003.exe 006D6224..006D63A8.
void __cdecl crt_build_multibyte_case_006d6224() {
    constexpr int byte_count = 256;
    CPINFO info;
    if (GetCPInfo(crt_multibyte_codepage_00fae910, &info) != 1) {
        for (int byte = 0; byte < byte_count; ++byte) {
            if (byte >= 'A' && byte <= 'Z') {
                crt_multibyte_type_00faea40[byte + 1] |= 0x10;
                crt_multibyte_case_00fae940[byte] = static_cast<std::uint8_t>(byte + ('a' - 'A'));
            } else if (byte >= 'a' && byte <= 'z') {
                crt_multibyte_type_00faea40[byte + 1] |= 0x20;
                crt_multibyte_case_00fae940[byte] = static_cast<std::uint8_t>(byte - ('a' - 'A'));
            } else {
                crt_multibyte_case_00fae940[byte] = 0;
            }
        }
        return;
    }

    char characters[byte_count];
    for (int byte = 1; byte < byte_count; ++byte) {
        characters[byte] = static_cast<char>(byte);
    }
    characters[0] = ' ';
    for (const BYTE* range = info.LeadByte; range < info.LeadByte + MAX_LEADBYTES && range[0]; range += 2) {
        for (int byte = range[0]; byte <= range[1]; ++byte) {
            characters[byte] = ' ';
        }
    }

    std::uint16_t types[byte_count];
    std::uint8_t lowercase[byte_count];
    std::uint8_t uppercase[byte_count];
    locale_character_type_006d67bf(CT_CTYPE1, characters, byte_count, types,
        crt_multibyte_codepage_00fae910, crt_multibyte_lcid_00faeb44, 0);
    locale_map_006d02c4(crt_multibyte_lcid_00faeb44, LCMAP_LOWERCASE, characters, byte_count,
        lowercase, byte_count, crt_multibyte_codepage_00fae910, 0);
    locale_map_006d02c4(crt_multibyte_lcid_00faeb44, LCMAP_UPPERCASE, characters, byte_count,
        uppercase, byte_count, crt_multibyte_codepage_00fae910, 0);

    for (int byte = 0; byte < byte_count; ++byte) {
        if (types[byte] & C1_UPPER) {
            crt_multibyte_type_00faea40[byte + 1] |= 0x10;
            crt_multibyte_case_00fae940[byte] = lowercase[byte];
        } else if (types[byte] & C1_LOWER) {
            crt_multibyte_type_00faea40[byte + 1] |= 0x20;
            crt_multibyte_case_00fae940[byte] = uppercase[byte];
        } else {
            crt_multibyte_case_00fae940[byte] = 0;
        }
    }
}

}

