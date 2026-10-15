#include "ogl_codepage.h"
#include "ogl_text_wrappers.h"
#include <windows.h>

namespace nr::graphics {

// rend_ogl.dll 0x10062d48, 74 bytes.
std::uint32_t __cdecl resolve_ogl_codepage_10062d48(std::int32_t codepage) {
    ogl_codepage_default_1017ab64 = 0;
    if (codepage == -2) {
        ogl_codepage_default_1017ab64 = 1;
        return GetOEMCP();
    }
    if (codepage == -3) {
        ogl_codepage_default_1017ab64 = 1;
        return GetACP();
    }
    if (codepage == -4) {
        const auto result = ogl_locale_codepage_1017abac;
        ogl_codepage_default_1017ab64 = 1;
        return result;
    }
    return static_cast<std::uint32_t>(codepage);
}

// rend_ogl.dll 0x10062d92, 51 bytes.
std::uint32_t __cdecl ogl_codepage_locale_10062d92(std::uint32_t codepage) {
    if (codepage == 932) return 0x411;
    if (codepage == 936) return 0x804;
    if (codepage == 949) return 0x412;
    if (codepage == 950) return 0x404;
    return 0;
}

// rend_ogl.dll 0x10062dc5, 41 bytes. The case map is not part of this reset.
void __cdecl reset_ogl_multibyte_10062dc5() {
    auto words = reinterpret_cast<volatile std::uint32_t*>(ogl_multibyte_types_101942c0);
    for (unsigned i = 0; i != 64; ++i) words[i] = 0;
    ogl_multibyte_types_101942c0[256] = 0;
    ogl_multibyte_codepage_101941a0 = 0;
    ogl_multibyte_active_101941bc = 0;
    ogl_multibyte_locale_101943c4 = 0;
    for (unsigned i = 0; i != 3; ++i) ogl_multibyte_fullwidth_101941b0[i] = 0;
}

}
