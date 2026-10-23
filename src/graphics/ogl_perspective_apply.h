#pragma once
#include "ogl_perspective_view.h"
#include "ogl_perspective_projection.h"
#include "ogl_framebuffer.h"
#include <GL/gl.h>
namespace nr::graphics {
std::uint32_t __fastcall set_ogl_perspective_clip_10004800(void*, void*, std::uint32_t, std::uint32_t);
extern char ogl_perspective_apply_path_1006a360[65];
std::uint32_t __fastcall apply_ogl_perspective_10004430(void*);
void* __cdecl multiply_ogl_perspective_matrices_100591c7(void*, const void*, const void*);
void* __fastcall transfer_ogl_float_matrix_10058b60(void*, void*, const void*);
void* __fastcall transfer_ogl_word_matrix_10058d50(void*, void*, const volatile std::uint32_t* volatile);
void* __fastcall transpose_ogl_float_matrix_10058dc0(void*);
}
