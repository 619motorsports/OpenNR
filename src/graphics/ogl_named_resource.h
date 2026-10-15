#pragma once

#include "ogl_named_cache.h"

namespace nr::graphics {

extern std::uint8_t ogl_named_resource_cache_1016d990[];
extern std::int8_t ogl_named_resource_exponents_1006ed18[];
extern char ogl_named_resource_probe_path_10071f90[];
extern char ogl_named_resource_probe_path_10071fd8[];
extern void* ogl_named_resource_table_10065550[];
extern void* ogl_named_resource_table_100656d8[];
extern void* ogl_named_resource_table_10066db0[];
extern void* ogl_named_resource_table_10066e30[];
extern void* ogl_named_resource_table_10066e24[];
extern void* ogl_named_resource_table_10066d90[];
extern void* ogl_named_resource_table_10066d84[];
extern void* ogl_named_resource_table_10066dd8[];
extern void* ogl_named_resource_table_10066dcc[];
extern void* ogl_named_resource_table_10066e04[];
extern void* ogl_named_resource_table_10066df8[];

void* __cdecl acquire_ogl_named_resource_1002eb90(void*, std::uint8_t);
std::uint32_t __cdecl probe_ogl_named_resource_shape_1002ef00(std::int32_t, std::int32_t, GLint, GLenum, std::uint32_t*, std::uint32_t*);
std::uint32_t __cdecl map_ogl_named_resource_format_1002efe0(std::int32_t, std::uint8_t, std::uint32_t*, std::uint32_t*);
void* __fastcall construct_ogl_named_resource_10031290(void*, void*, std::uint8_t, const char*);
std::int32_t __cdecl lookup_ogl_named_resource_exponent_10010410(std::int32_t);

}
