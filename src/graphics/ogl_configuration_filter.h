#pragma once
#include <cstdint>

namespace nr::graphics {
// Genuine native views; no enclosing storage extent is inferred.
extern std::uint8_t ogl_configuration_masks_1016d960[];
extern std::uint8_t ogl_configuration_masks_1016d964[];
std::uint32_t __fastcall apply_ogl_draw_settings_1001a380(void*, void*, const void*);
const std::uint32_t* __fastcall get_ogl_draw_settings_1001a410(void*);
std::uint32_t __cdecl refresh_ogl_texture_filters_10036ad0();
}
namespace nr2003::menus {
std::uint32_t __cdecl apply_renderer_draw_settings_005d44a0(const void*);
const std::uint32_t* __cdecl get_renderer_draw_settings_005d44c0();
}
