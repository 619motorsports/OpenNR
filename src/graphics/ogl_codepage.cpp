#include "ogl_codepage.h"
#include "ogl_texture_interface.h"
#include <windows.h>

namespace nr::graphics {

// rend_ogl.dll 0x10062b9b, 429 bytes.
int __cdecl set_ogl_multibyte_codepage_10062b9b(std::int32_t requested) {
    lock_ogl_locale_1005b7e6(25);
    const auto codepage = resolve_ogl_codepage_10062d48(requested);
    int result = 0;
    if (codepage != ogl_multibyte_codepage_101941a0) {
        if (codepage == 0) {
            reset_ogl_multibyte_10062dc5();
        } else {
            unsigned record = 0;
            while (record != 5 && ogl_codepages_10075140[record].codepage != codepage) ++record;
            if (record != 5) {
                auto words = reinterpret_cast<volatile std::uint32_t*>(ogl_multibyte_types_101942c0);
                for (unsigned i = 0; i != 64; ++i) words[i] = 0;
                ogl_multibyte_types_101942c0[256] = 0;
                const auto& entry = ogl_codepages_10075140[record];
                for (unsigned group = 0; group != 4; ++group) {
                    const auto* range = entry.ranges[group];
                    while (range[0] != 0 && range[1] != 0) {
                        for (unsigned c = range[0]; c <= range[1]; ++c) {
                            ogl_multibyte_types_101942c0[c + 1] |= ogl_multibyte_masks_10075138[group];
                        }
                        range += 2;
                    }
                }
                ogl_multibyte_active_101941bc = 1;
                ogl_multibyte_codepage_101941a0 = codepage;
                const auto locale = ogl_codepage_locale_10062d92(codepage);
                ogl_multibyte_fullwidth_101941b0[0] = entry.fullwidth[0];
                ogl_multibyte_fullwidth_101941b0[1] = entry.fullwidth[1];
                ogl_multibyte_locale_101943c4 = locale;
                ogl_multibyte_fullwidth_101941b0[2] = entry.fullwidth[2];
            } else {
                CPINFO info;
                if (GetCPInfo(codepage, &info) == 1) {
                    ogl_multibyte_locale_101943c4 = 0;
                    auto words = reinterpret_cast<volatile std::uint32_t*>(ogl_multibyte_types_101942c0);
                    for (unsigned i = 0; i != 64; ++i) words[i] = 0;
                    ogl_multibyte_types_101942c0[256] = 0;
                    ogl_multibyte_codepage_101941a0 = codepage;
                    if (info.MaxCharSize > 1) {
                        auto range = info.LeadByte;
                        while (range[0] != 0 && range[1] != 0) {
                            for (unsigned c = range[0]; c <= range[1]; ++c) ogl_multibyte_types_101942c0[c + 1] |= 4;
                            range += 2;
                        }
                        for (unsigned c = 1; c != 255; ++c) ogl_multibyte_types_101942c0[c + 1] |= 8;
                        ogl_multibyte_locale_101943c4 = ogl_codepage_locale_10062d92(codepage);
                        ogl_multibyte_active_101941bc = 1;
                    } else {
                        ogl_multibyte_active_101941bc = 0;
                    }
                    for (unsigned i = 0; i != 3; ++i) ogl_multibyte_fullwidth_101941b0[i] = 0;
                } else if (ogl_codepage_default_1017ab64 == 0) {
                    result = -1;
                } else {
                    reset_ogl_multibyte_10062dc5();
                }
            }
        }
        if (result == 0) initialize_ogl_multibyte_case_10062dee();
    }
    unlock_ogl_locale_1005b847(25);
    return result;
}

}
