#pragma once
#include "ogl_frame_timing.h"
#include "ogl_renderer_module.h"
namespace nr::graphics {
extern const float ogl_projection_radians_100653f0;
extern const float ogl_projection_pixels_1006556c;
extern const float ogl_projection_reference_angle_10065570;
std::uint32_t __fastcall set_ogl_perspective_fov_10004d80(void*, void*, volatile std::uint32_t);
double __fastcall get_ogl_perspective_zoom_10004da0(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_perspective_aspect_10004e30(void*, void*, volatile std::uint32_t);
std::uint32_t __fastcall set_ogl_perspective_range_10004e50(void*, void*, volatile std::uint32_t, volatile std::uint32_t);
std::uint32_t __fastcall set_ogl_explicit_frustum_10004e70(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall set_ogl_perspective_offsets_10005a10(void*, void*, volatile std::uint32_t, volatile std::uint32_t);
}
