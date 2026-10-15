#pragma once
#include "ogl_texture_create.h"
#include "surface_allocation.h"

namespace nr::graphics {
extern std::uint8_t ogl_texture_filter_state_10079ee0[];
extern const float ogl_upload_one_100653d0;
extern char ogl_upload_path_10072108[66];
extern char ogl_upload_path_10072150[66];
extern char ogl_upload_path_10072198[66];
extern char ogl_upload_path_100721e0[66];
extern char ogl_upload_path_10072228[66];
extern char ogl_upload_path_10072270[66];
extern char ogl_upload_path_100722b8[66];
extern char ogl_upload_path_10072300[66];

std::uint32_t __fastcall choose_ogl_texture_format_10034ef0(void*, void*, volatile std::uint32_t*, volatile std::uint32_t*, volatile std::uint32_t*);
std::uint32_t __stdcall probe_ogl_texture_shape_100350a0(GLint, GLenum, std::int32_t, std::int32_t, volatile std::uint32_t*, volatile std::uint32_t*);
std::int32_t __fastcall probe_ogl_texture_mip_10035180(void*, void*, GLint, GLenum);
void __fastcall create_ogl_texture_name_10034d90(void*, void*, std::uint8_t);
std::uint32_t __fastcall upload_ogl_texture_level_100352e0(void*, void*, GLint, std::int32_t, std::uint32_t, std::int32_t, GLint, void*);
std::int32_t __cdecl size_ogl_texture_level_10035cf0(GLuint, GLint);

// These actual conversion and tiling providers remain unresolved.
PixelSurface* __fastcall convert_ogl_upload_surface_10001420(PixelSurface*, void*, std::uint32_t);
void __stdcall tile_ogl_upload_rgba_10035610(PixelSurface*, void*, std::uint32_t, std::int32_t, std::uint32_t);
void __stdcall tile_ogl_upload_rgb_10035900(PixelSurface*, void*, std::uint32_t, std::int32_t, std::uint32_t);
void __stdcall tile_ogl_upload_alpha_10035bf0(PixelSurface*, void*, std::uint32_t, std::int32_t, std::uint32_t);
}
