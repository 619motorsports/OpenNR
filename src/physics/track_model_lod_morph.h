#pragma once
#include "track_model_morph_vertices.h"

namespace nr::physics {
extern void* const lod_morph_table_006f87b0[9];
extern char lod_morph_registration_name_00754790[29];
extern char lod_morph_class_name_00755064[29];
extern ModelDescriptorRegistration lod_morph_registration_00f5e898;
void* __cdecl create_lod_morph_005d8340();
void** __cdecl start_lod_morph_registration_005d8380();
void** __cdecl initialize_lod_morph_registration_005d8390();
void* __fastcall construct_lod_morph_005dd450(void*);
void __fastcall dispose_lod_morph_005dd470(void*);
std::uint32_t __fastcall copy_lod_morph_005dd4a0(void*, void*, void*, void*);
void* __fastcall clone_lod_morph_005dd520(void*, void*, void*);
std::uint32_t __fastcall archive_lod_morph_005e2170(void*, void*, Archive*);
const char* __fastcall lod_morph_class_005e4110(void*);
void* __fastcall delete_lod_morph_005e4120(void*, void*, std::uint32_t);
}
