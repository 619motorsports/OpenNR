#pragma once
#include "ogl_benchmark_textures.h"

namespace nr::graphics {
extern char ogl_benchmark_draw_text_1007150c[15];
extern char ogl_benchmark_draw_text_10071520[66];
extern char ogl_benchmark_draw_text_10071564[15];
extern char ogl_benchmark_draw_text_10071574[15];
std::uint32_t __cdecl ogl_benchmark_attempts_1001b050(std::uint32_t);
std::uint32_t __cdecl ogl_benchmark_identity_1001b070(std::uint32_t);
std::uint32_t __fastcall benchmark_ogl_texture_draw_1001c110(void*, void*,
    std::int32_t volatile, GLuint* volatile, std::uint32_t volatile,
    std::uint32_t volatile, std::uint32_t volatile);
}
