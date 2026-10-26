#pragma once
#include <cstdint>

namespace nr::graphics {
// Genuine native views; no enclosing storage extent is inferred.
extern std::uint8_t ogl_configuration_masks_1016d960[];
extern std::uint8_t ogl_configuration_masks_1016d964[];
std::uint32_t __fastcall apply_ogl_draw_settings_1001a380(void*, void*, const void*);
const std::uint32_t* __fastcall get_ogl_draw_settings_1001a410(void*);
std::uint32_t __fastcall read_ogl_capability_word_1001a520(void*);
std::uint32_t __fastcall read_ogl_capability_word_1001a530(void*);
std::int64_t __fastcall read_ogl_capability_integer_1001a540(void*);
std::uint8_t __fastcall read_ogl_capability_byte_1001a550(void*);
std::uint8_t __fastcall read_ogl_capability_byte_1001a560(void*);
std::uint32_t __fastcall read_ogl_capability_word_1001a570(void*);
double __fastcall read_ogl_capability_limit_10015b70(void*);
double __fastcall read_ogl_configuration_rate_10015b80(void*);
double __fastcall read_ogl_renderer_rate_10014b55(void*);
std::uint32_t __fastcall test_ogl_capability_limit_10014b1c(void*);
std::uint32_t __cdecl refresh_ogl_texture_filters_10036ad0();
}
namespace nr2003::menus {
std::uint32_t __cdecl apply_renderer_draw_settings_005d44a0(const void*);
const std::uint32_t* __cdecl get_renderer_draw_settings_005d44c0();
}
