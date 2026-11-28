#pragma once
#include "ogl_point_light.h"
#include "ogl_framebuffer.h"
namespace nr::graphics {
extern std::uint8_t ogl_lighting_inputs_10072430[0x40];
extern std::uint32_t ogl_fog_color_1017a81c[4];
extern std::uint8_t ogl_stored_diffuse_1017a804[];
extern std::uint8_t ogl_stored_ambient_1017a82c[];
std::uint32_t __fastcall apply_ogl_material_lighting_1002a8e0(void*, void*, std::uint32_t);
void* __cdecl publish_ogl_fog_color_1004c610();
std::uint32_t __cdecl disable_ogl_lighting_1004c7d0();
std::uint32_t __cdecl apply_ogl_ambient_lighting_1004c810();
std::uint32_t __cdecl apply_ogl_stored_lighting_1004c900();
}
