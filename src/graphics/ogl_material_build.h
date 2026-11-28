#pragma once
#include "ogl_material_resource.h"
namespace nr::graphics {
extern volatile std::uint32_t ogl_material_state_100dc330[15];
void __cdecl reset_ogl_material_state();
extern const std::uint32_t ogl_material_alpha_100667bc[];
extern const std::uint32_t ogl_material_black_fog_10071a80[];
extern const char ogl_material_finish_path_10071c88[];
extern const char ogl_effect_finish_path_10071cc8[];
std::uint32_t __fastcall build_ogl_effect_material_10029490(void*, void*);
std::uint32_t __fastcall finish_ogl_material_10029840(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall finish_ogl_effect_material_10029980(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall build_ogl_base_material_10029ad0(void*, void*);
std::uint32_t __fastcall select_ogl_material_unit_1002ddf0(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_material_texture_1002de20(void*, void*, std::uint32_t);
}
