#pragma once
#include "../platform/msvc_alias.h"
#include <cstdint>

namespace nr::graphics {

struct OglCodepageRecord {
    std::uint32_t codepage;
    std::uint32_t fullwidth[3];
    std::uint8_t ranges[4][8];
};
NR_ASSERT_LAYOUT_32((sizeof(OglCodepageRecord) == 48), "");

extern std::uint8_t ogl_multibyte_masks_10075138[4];
extern OglCodepageRecord ogl_codepages_10075140[5];
extern volatile std::uint32_t ogl_codepage_default_1017ab64;
extern volatile std::uint32_t ogl_multibyte_codepage_101941a0;
extern volatile std::uint32_t ogl_multibyte_fullwidth_101941b0[3];
extern volatile std::uint32_t ogl_multibyte_active_101941bc;
extern volatile std::uint8_t ogl_multibyte_case_101941c0[256];
extern volatile std::uint8_t ogl_multibyte_types_101942c0[257];
extern volatile std::uint32_t ogl_multibyte_locale_101943c4;

int __cdecl set_ogl_multibyte_codepage_10062b9b(std::int32_t);
std::uint32_t __cdecl resolve_ogl_codepage_10062d48(std::int32_t);
std::uint32_t __cdecl ogl_codepage_locale_10062d92(std::uint32_t);
void __cdecl reset_ogl_multibyte_10062dc5();
void __cdecl initialize_ogl_multibyte_case_10062dee();
void check_ogl_codepage();

}
