#pragma once
#include "ogl_material_orchestrator.h"
#include "ogl_texture_budget.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_crt_error.h"
#include "ogl_point_light.h"
namespace nr::graphics {
extern const std::uint64_t ogl_material_scale_10066728[];
extern const char ogl_material_create_path_10071c48[];
extern std::uint8_t ogl_material_cache_100dc384[];
extern std::uint8_t ogl_material_allocator_1018ef80[];
extern std::uint8_t ogl_material_allocator_guard_1018ef99[];
extern std::uint8_t ogl_shader_registry_1007a660[];
extern void* ogl_material_aux_table_10066730[];
extern void* ogl_material_property_table_1006673c[];
extern void* ogl_material_shader_table_10066754[];
extern void* ogl_material_link_table_10066758[];
extern void* ogl_material_table_10066760[];
extern void* ogl_material_property_base_table_100667a4[];
void* __cdecl create_ogl_material_100282e0(void*, std::uint32_t, std::uint32_t);
void* __fastcall construct_ogl_material_1002dca0(void*, void*);
void** __fastcall find_ogl_material_cache_1002e460(void*, void*, void**, const void*);
void** __fastcall insert_ogl_material_cache_1002e4c0(void*, void*, void**, const void*);
std::uint32_t __fastcall equal_ogl_materials_10028b70(const void*, void*, const void*);
std::uint32_t __fastcall less_ogl_materials_10028c70(const void*, void*, const void*);
void* __cdecl get_ogl_material_allocator_1002e7a0();
std::uint32_t __stdcall find_ogl_shader_100213e0(const char*, void*);
std::uint32_t __fastcall build_ogl_single_unit_material_100290b0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall build_ogl_multi_unit_material_10029280(void*, void*, std::uint32_t, std::uint32_t);
// Shader cache and material pass entries.
void** __fastcall insert_ogl_shader_cache_100231c0(void*, void*, void**, const void*);
std::uint32_t __fastcall build_ogl_primary_pass_10029e30(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall build_ogl_secondary_pass_1002a230(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall build_ogl_untextured_pass_1002a240(void*, void*);
std::uint32_t __fastcall build_ogl_modulated_pass_1002a3e0(void*, void*);
std::uint32_t __fastcall build_ogl_alpha_pass_1002a570(void*, void*);
std::uint32_t __fastcall build_ogl_detail_pass_1002a6f0(void*, void*);
std::uint32_t __fastcall build_ogl_masked_detail_pass_1002ac50(void*, void*);
std::uint32_t __fastcall build_ogl_multi_texture_pass_1002add0(void*, void*);
std::uint32_t __fastcall build_ogl_multi_detail_pass_1002b060(void*, void*);
}
