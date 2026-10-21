#pragma once
#include "ogl_framebuffer.h"
#include <GL/gl.h>

namespace nr::graphics {
extern char ogl_benchmark_texture_text_10071584[18];
extern char ogl_benchmark_texture_text_10071598[18];
extern char ogl_benchmark_texture_text_100715b0[66];
extern char ogl_benchmark_texture_text_100715f8[66];
extern volatile std::uint32_t ogl_benchmark_texture_refresh_1007a50c;
extern volatile std::uint32_t ogl_benchmark_texture_width_1007a510;
extern volatile std::uint32_t ogl_benchmark_texture_height_1007a514;
extern void* volatile ogl_benchmark_texture_pixels_1007a518;
extern const float ogl_benchmark_texture_scale_100661a8;

std::uint32_t __stdcall create_ogl_benchmark_texture_1001c620(std::uint32_t volatile, std::uint32_t volatile, GLuint* volatile);
std::uint32_t __fastcall adjust_ogl_benchmark_textures_1001c4c0(void*, void*, std::uint32_t* volatile, std::int32_t* volatile, GLuint* volatile, std::uint32_t* volatile, std::int32_t volatile, std::uint32_t volatile);

void __fastcall draw_ogl_benchmark_progress_1001c850(void*, void*, const char* volatile);
}
