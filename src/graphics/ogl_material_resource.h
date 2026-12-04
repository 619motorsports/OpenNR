#pragma once
#include "ogl_material_light.h"
#include "ogl_named_resource_runtime.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_texture_interface.h"
namespace nr::graphics {
extern void* const ogl_material_reference_table_100667c0[5];
extern void* const ogl_material_nv_reference_table_100667d4[5];
extern void* const ogl_material_combiner_reference_table_100667e8[5];
std::uint32_t __fastcall begin_ogl_material_list_100296e0(void*, void*);
std::uint32_t __fastcall begin_ogl_effect_material_list_10029760(void*, void*);
std::uint32_t __fastcall apply_ogl_nv_material_1002a9c0(void*, void*, std::uint32_t);
std::uint32_t __fastcall apply_ogl_combiner_material_1002aaf0(void*, void*, std::uint32_t);
std::uint32_t __fastcall end_ogl_effect_material_1002ac30(void*, void*, std::uint32_t);
std::uint32_t __fastcall end_ogl_material_1002ac40(void*, void*, std::uint32_t);
void* __fastcall delete_ogl_material_reference_1002de60(void*, void*, std::uint32_t);
}
