#pragma once
#include "ogl_material_light.h"
#include "ogl_resource_partition_rebuild.h"
#include "ogl_texture_upload.h"
#include "ogl_frame_timing.h"
#include "ogl_noise_overlay.h"
#include "ogl_configuration_filter.h"
namespace nr::graphics {
// Genuine address views only. No native storage extent is claimed.
extern const std::uint8_t ogl_material_draw_view_10066678[];
extern const std::uint8_t ogl_material_draw_view_1006667c[];
extern const std::uint8_t ogl_material_draw_view_100670f0[];
extern const std::uint8_t ogl_material_draw_view_100670fc[];
extern const std::uint8_t ogl_material_draw_view_100673d0[];
extern std::uint8_t ogl_material_draw_view_10071aa0[];
extern std::uint8_t ogl_material_draw_view_10072400[];
extern std::uint8_t ogl_material_draw_view_10072408[];
extern std::uint8_t ogl_material_draw_view_10072414[];
extern std::uint8_t ogl_material_draw_view_10072418[];
extern std::uint8_t ogl_material_draw_view_1007241c[];
extern std::uint8_t ogl_material_draw_view_1016d9d0[];
extern std::uint8_t ogl_material_draw_view_1016fa80[];
extern std::uint8_t ogl_material_draw_view_1016fac0[];
extern std::uint8_t ogl_material_draw_view_1016fcc0[];
extern std::uint8_t ogl_material_draw_view_101726d0[];
extern std::uint8_t ogl_material_draw_view_10172cd0[];
extern std::uint8_t ogl_material_draw_view_10172cd4[];
extern std::uint8_t ogl_material_draw_view_101738e0[];
extern std::uint8_t ogl_material_draw_view_101738e4[];
extern std::uint8_t ogl_material_draw_view_101738e8[];
extern std::uint8_t ogl_material_draw_view_101738f8[];
extern std::uint8_t ogl_material_draw_view_101738fc[];
extern std::uint8_t ogl_material_draw_view_10173900[];
extern std::uint8_t ogl_material_draw_view_101741e0[];
extern std::uint8_t ogl_material_draw_view_101741e4[];
extern std::uint8_t ogl_material_draw_view_101749e0[];
extern std::uint8_t ogl_material_draw_view_101759e0[];
extern std::uint8_t ogl_material_draw_view_101765e0[];
extern std::uint8_t ogl_material_draw_view_101765e4[];
extern std::uint8_t ogl_material_draw_view_101775e0[];
extern std::uint8_t ogl_material_draw_view_10177de0[];
extern std::uint8_t ogl_material_draw_view_10177de4[];
extern std::uint8_t ogl_material_draw_view_101785e0[];
extern std::uint8_t ogl_material_draw_view_101785e4[];
extern std::uint8_t ogl_material_draw_view_101789e4[];
extern std::uint8_t ogl_material_draw_view_101791e4[];
extern std::uint8_t ogl_material_draw_view_101791e8[];
extern std::uint8_t ogl_material_draw_view_101791ec[];
extern std::uint8_t ogl_material_draw_view_101794e4[];
extern std::uint8_t ogl_material_draw_view_10179ae4[];
extern std::uint8_t ogl_material_draw_view_10179be4[];
extern std::uint8_t ogl_material_draw_view_10179de4[];
extern std::uint8_t ogl_material_draw_view_10179de8[];
extern std::uint8_t ogl_material_draw_view_10179dec[];
extern std::uint8_t ogl_material_draw_view_10179df0[];
extern std::uint8_t ogl_material_draw_view_10179df4[];
extern std::uint8_t ogl_material_draw_view_10179df8[];
extern std::uint8_t ogl_material_draw_view_10179dfc[];
extern std::uint8_t ogl_material_draw_view_10179e00[];
extern std::uint8_t ogl_material_draw_view_10179e04[];
extern std::uint8_t ogl_material_draw_view_10179e08[];
extern std::uint8_t ogl_material_draw_view_10179e0c[];
extern std::uint8_t ogl_material_draw_view_10179e10[];
extern std::uint8_t ogl_material_draw_view_10179e14[];
extern std::uint8_t ogl_material_draw_view_10179e18[];
extern std::uint8_t ogl_material_draw_view_10179e1c[];
extern std::uint8_t ogl_material_draw_view_10179e20[];
extern std::uint8_t ogl_material_draw_view_10179e24[];
extern std::uint8_t ogl_material_draw_view_10179e28[];
extern std::uint8_t ogl_material_draw_view_10179e2c[];
extern std::uint8_t ogl_material_draw_view_10179e30[];
extern std::uint8_t ogl_material_draw_view_10179e34[];
extern std::uint8_t ogl_material_draw_view_10179e38[];
extern std::uint8_t ogl_material_draw_view_10179e3c[];
extern std::uint8_t ogl_material_draw_view_10179e40[];
extern std::uint8_t ogl_material_draw_view_10179e48[];
extern std::uint8_t ogl_material_draw_view_10179e4c[];
extern std::uint8_t ogl_material_draw_view_10179e58[];
extern std::uint8_t ogl_material_draw_view_10179e5c[];
extern std::uint8_t ogl_material_draw_view_1017a448[];
extern std::uint8_t ogl_material_draw_view_1017a450[];
extern std::uint8_t ogl_material_draw_view_1017a4c8[];
extern std::uint8_t ogl_material_draw_view_1017a748[];
extern std::uint8_t ogl_material_draw_view_1017a74c[];
extern std::uint8_t ogl_material_draw_view_1017a750[];
extern std::uint8_t ogl_material_draw_view_1017a754[];
extern std::uint8_t ogl_material_draw_view_1017a75c[];
extern std::uint8_t ogl_material_draw_view_1017a760[];
extern std::uint8_t ogl_material_draw_view_1017a764[];
extern std::uint8_t ogl_material_draw_view_1017a768[];
extern std::uint8_t ogl_material_draw_view_1017a76c[];
extern std::uint8_t ogl_material_draw_view_1017a90c[];
void __fastcall prepare_ogl_material_coefficients_10043200(void*, void*, std::uint32_t, std::uint32_t);
void __cdecl build_ogl_material_reflection_uv_10045e40(void*, void*, void*, std::uint32_t);
void __cdecl build_ogl_material_indexed_reflection_uv_10045fe0(void*, void*, void*, std::uint32_t);
void __cdecl flush_ogl_material_queue_10046180(std::uint32_t);
void __cdecl submit_ogl_material_chain_10046390(void*, std::uint32_t);
void __fastcall expand_ogl_material_patch_10046980(void*, void*);
void __cdecl submit_ogl_expanded_material_patch_10048400(void*, std::uint32_t);
void __cdecl submit_ogl_effect_material_chain_10048a00(void*, std::uint32_t);
void __cdecl draw_ogl_material_polygon_100492c0(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl draw_ogl_effect_material_polygon_10049430(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl reset_ogl_material_arrays_1004a3f0();
void __cdecl begin_ogl_material_multitexture_1004a470(void*, void*, void*, void*);
void __cdecl end_ogl_material_multitexture_1004a7a0(std::uint32_t);
void __cdecl draw_ogl_material_strip_1004aca0(void*, std::uint32_t);
void* __fastcall normalize_ogl_material_vector_10058a20(void* receiver, void*);
}
