#pragma once
#include "ogl_named_resource_destroy.h"
#include "ogl_renderer_module.h"

namespace nr::graphics {
extern void* const ogl_convex_reference_table_10065f18[3];
extern void* const ogl_convex_table_10065f24[6];
extern char ogl_convex_source_10070ea8[66];
extern char ogl_convex_name_10070eec[13];
std::uint32_t __fastcall create_ogl_convex_region_100143d0(void*, void*, void**);
void* __fastcall construct_ogl_convex_region_100159e0(void*);
std::uint32_t __fastcall set_ogl_convex_flags_10015a30(void*, void*, std::uint32_t);
const std::uint32_t* __fastcall set_ogl_convex_color_10015a40(void*, void*, const std::uint32_t*);
void __fastcall set_ogl_convex_bounds_10015a50(void*, void*, std::uint32_t, float, float, float, float);
std::uint32_t __fastcall set_ogl_convex_descriptor_10015a80(void*, void*, std::uint32_t, std::uint32_t, volatile std::uint32_t);
void* __fastcall delete_ogl_convex_region_10015ab0(void*, void*, std::uint32_t);
}

namespace nr2003::menus {
std::uint32_t __cdecl create_renderer_convex_region_005d4460(void**);
}
