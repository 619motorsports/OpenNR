#pragma once
#include "ogl_material_factory.h"
#include "ogl_named_resource_destroy.h"
namespace nr::graphics {
extern std::uint8_t ogl_material_reader_entry_100dc318[];
extern const char ogl_material_reader_label_10071aa4[];
void __fastcall destroy_ogl_material_10028910(void*, void*);
void __fastcall destroy_ogl_material_aux_10028a20(void*, void*);
void* __fastcall delete_ogl_material_aux_1002dd60(void*, void*, std::uint32_t);
void* __fastcall delete_ogl_material_1002dd90(void*, void*, std::uint32_t);
void* __fastcall delete_ogl_material_shader_1002e7d0(void*, void*, std::uint32_t);
void* __fastcall ogl_material_identity_10016c10(void*);
std::uint32_t __fastcall set_ogl_material_texture_10028e70(void*, void*, void*);
std::uint32_t __fastcall get_ogl_material_texture_10028ec0(void*, void*, void**);
std::uint32_t __fastcall set_ogl_material_filtered_texture_10028ef0(void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall get_ogl_material_filtered_texture_10028f60(void*, void*, void**);
std::uint32_t __fastcall set_ogl_material_secondary_texture_10028f90(void*, void*, void*);
std::uint32_t __fastcall get_ogl_material_secondary_texture_10028fe0(void*, void*, void**);
void __fastcall update_ogl_material_texture_or_passes_1002b250(void*, void*, void*, std::uint32_t, std::uint32_t);
void __fastcall notify_ogl_material_textures_1002dd20(void*);
void __fastcall notify_ogl_material_textures_1002dd40(void*);
void* __cdecl create_ogl_material_reader_1002da00(void*, std::uint32_t, std::uint32_t);
void* __cdecl register_ogl_material_reader_10025ed0();
}
