#pragma once
#include "ogl_framebuffer.h"

namespace nr::graphics {
extern void* const ogl_display_mode_table_10065798[3];
extern void* const ogl_display_mode_base_table_100657a4[3];
extern const float ogl_display_aspect_100657b0;
extern const float ogl_display_aspect_100657b4;
extern const float ogl_display_aspect_100657b8;
extern const float ogl_display_aspect_100657bc;
extern const char ogl_display_name_1006e598[7];
std::uint32_t __fastcall insert_ogl_display_mode_1000a350(void*, void*, void**, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t*);
std::uint32_t __fastcall enumerate_ogl_display_modes_1000a4c0(void*);
}
