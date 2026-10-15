#include "ogl_codepage.h"
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"
#include <windows.h>

namespace nr::graphics {

// rend_ogl.dll 0x10062dee, 389 bytes. Failed native output buffers remain untouched.
void __cdecl initialize_ogl_multibyte_case_10062dee() {
    CPINFO info;
    if (GetCPInfo(ogl_multibyte_codepage_101941a0, &info) == 1) {
        WORD types[256];
        char lower[256], upper[256], input[256];
        for (unsigned c = 0; c != 256; ++c) input[c] = static_cast<char>(c);
        input[0] = ' ';
        auto range = info.LeadByte;
        while (range[0] != 0) {
            for (unsigned c = range[0]; c <= range[1]; ++c) input[c] = ' ';
            range += 2;
        }
        const auto classify_locale = ogl_multibyte_locale_101943c4;
        const auto classify_codepage = ogl_multibyte_codepage_101941a0;
        classify_ogl_text_100624f9(1, input, 256, types, classify_codepage, classify_locale, 0);
        const auto lower_codepage = ogl_multibyte_codepage_101941a0;
        const auto lower_locale = ogl_multibyte_locale_101943c4;
        map_ogl_characters_10063234(lower_locale, 0x100, input, 256, lower, 256, lower_codepage, 0);
        const auto upper_codepage = ogl_multibyte_codepage_101941a0;
        const auto upper_locale = ogl_multibyte_locale_101943c4;
        map_ogl_characters_10063234(upper_locale, 0x200, input, 256, upper, 256, upper_codepage, 0);
        for (unsigned c = 0; c != 256; ++c) {
            if ((types[c] & 1) != 0) {
                ogl_multibyte_types_101942c0[c + 1] |= 0x10;
                ogl_multibyte_case_101941c0[c] = static_cast<std::uint8_t>(lower[c]);
            } else if ((types[c] & 2) != 0) {
                ogl_multibyte_types_101942c0[c + 1] |= 0x20;
                ogl_multibyte_case_101941c0[c] = static_cast<std::uint8_t>(upper[c]);
            } else {
                ogl_multibyte_case_101941c0[c] = 0;
            }
        }
    } else {
        for (unsigned c = 0; c != 256; ++c) {
            if (c >= 0x41 && c <= 0x5a) {
                ogl_multibyte_types_101942c0[c + 1] |= 0x10;
                ogl_multibyte_case_101941c0[c] = static_cast<std::uint8_t>(c + 0x20);
            } else if (c >= 0x61 && c <= 0x7a) {
                ogl_multibyte_types_101942c0[c + 1] |= 0x20;
                ogl_multibyte_case_101941c0[c] = static_cast<std::uint8_t>(c - 0x20);
            } else {
                ogl_multibyte_case_101941c0[c] = 0;
            }
        }
    }
}

}
