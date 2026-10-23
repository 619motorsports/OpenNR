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
void* __cdecl create_ogl_material_reader_1002da00(void*, std::uint32_t, std::uint32_t);
void* __cdecl register_ogl_material_reader_10025ed0();
}
