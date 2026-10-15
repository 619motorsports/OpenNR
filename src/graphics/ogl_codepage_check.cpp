#include "ogl_codepage.h"
#include <cassert>

namespace nr::graphics {

void check_ogl_codepage() {
    const auto codepage = ogl_multibyte_codepage_101941a0;
    const auto active = ogl_multibyte_active_101941bc;
    const auto locale = ogl_multibyte_locale_101943c4;
    const auto default_codepage = ogl_codepage_default_1017ab64;
    std::uint32_t fullwidth[3];
    std::uint8_t types[257], cases[256];
    for (unsigned i = 0; i != 3; ++i) {
        fullwidth[i] = ogl_multibyte_fullwidth_101941b0[i];
        ogl_multibyte_fullwidth_101941b0[i] = 0xabcdef00 + i;
    }
    for (unsigned i = 0; i != 257; ++i) {
        types[i] = ogl_multibyte_types_101942c0[i];
        ogl_multibyte_types_101942c0[i] = static_cast<std::uint8_t>(i ^ 0x5a);
    }
    for (unsigned i = 0; i != 256; ++i) {
        cases[i] = ogl_multibyte_case_101941c0[i];
        ogl_multibyte_case_101941c0[i] = static_cast<std::uint8_t>(i ^ 0xa5);
    }
    ogl_multibyte_codepage_101941a0 = 932;
    ogl_multibyte_active_101941bc = 1;
    ogl_multibyte_locale_101943c4 = 0x411;
    ogl_codepage_default_1017ab64 = 0x76543210;
    reset_ogl_multibyte_10062dc5();
    assert(ogl_multibyte_codepage_101941a0 == 0);
    assert(ogl_multibyte_active_101941bc == 0);
    assert(ogl_multibyte_locale_101943c4 == 0);
    assert(ogl_codepage_default_1017ab64 == 0x76543210);
    for (unsigned i = 0; i != 3; ++i) assert(ogl_multibyte_fullwidth_101941b0[i] == 0);
    for (unsigned i = 0; i != 257; ++i) assert(ogl_multibyte_types_101942c0[i] == 0);
    for (unsigned i = 0; i != 256; ++i) assert(ogl_multibyte_case_101941c0[i] == static_cast<std::uint8_t>(i ^ 0xa5));
    for (unsigned i = 0; i != 1400; ++i) {
        const auto expected = i == 932 ? 0x411u : i == 936 ? 0x804u : i == 949 ? 0x412u : i == 950 ? 0x404u : 0;
        assert(ogl_codepage_locale_10062d92(i) == expected);
    }
    assert(ogl_codepage_locale_10062d92(0xffffffff) == 0);
    assert(ogl_codepage_locale_10062d92(0x80000000) == 0);
    ogl_multibyte_codepage_101941a0 = codepage;
    ogl_multibyte_active_101941bc = active;
    ogl_multibyte_locale_101943c4 = locale;
    ogl_codepage_default_1017ab64 = default_codepage;
    for (unsigned i = 0; i != 3; ++i) ogl_multibyte_fullwidth_101941b0[i] = fullwidth[i];
    for (unsigned i = 0; i != 257; ++i) ogl_multibyte_types_101942c0[i] = types[i];
    for (unsigned i = 0; i != 256; ++i) ogl_multibyte_case_101941c0[i] = cases[i];
}

}
