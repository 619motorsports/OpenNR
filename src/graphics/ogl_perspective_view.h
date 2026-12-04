#pragma once
#include "ogl_resource_constructor.h"
#include "ogl_first_context.h"
#include "ogl_frame_timing.h"
#include "ogl_texture_upload.h"
namespace nr::graphics {
extern const void* const ogl_perspective_table_10065510[16];
extern const void* const ogl_perspective_table_10065468[16];
extern const void* const ogl_perspective_table_10065400[25];
extern const float ogl_perspective_angle_scale_100653f4;
std::uint32_t __fastcall create_ogl_perspective_view_10004200(void*, void*, void**);
void __fastcall set_ogl_perspective_frustum_100043c0(void*, void*, float, float, float, float, float, float);
void* __fastcall set_ogl_perspective_orientation_100049f0(void*, void*, float, float, float);
std::uint32_t __fastcall set_ogl_perspective_rectangle_10004ad0(void*, void*, volatile std::uint32_t, volatile std::uint32_t, volatile std::uint32_t, volatile std::uint32_t);
void* __fastcall initialize_ogl_perspective_matrix_10058a70(void*);
}
namespace nr2003::menus {
std::uint32_t __cdecl create_renderer_perspective_view_005d4010(void**);
}
