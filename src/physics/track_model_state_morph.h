#pragma once
#include "track_model_morph_vertices.h"

namespace nr::physics {
extern void* const state_morph_table_006f87d4[9];
extern char state_morph_registration_name_007547b0[31];
extern char state_morph_class_name_00755084[31];
extern ModelDescriptorRegistration state_morph_registration_00f6e398;
void* __cdecl create_state_morph_005d83c0();
void** __cdecl start_state_morph_registration_005d8400();
void** __cdecl initialize_state_morph_registration_005d8410();
void* __fastcall construct_state_morph_005dd570(void*);
void __fastcall dispose_state_morph_005dd590(void*);
std::uint32_t __fastcall copy_state_morph_005dd5c0(void*, void*, void*, void*);
void* __fastcall clone_state_morph_005dd640(void*, void*, void*);
std::uint32_t __fastcall archive_state_morph_005e21e0(void*, void*, Archive*);
const char* __fastcall state_morph_class_005e4150(void*);
void* __fastcall delete_state_morph_005e4160(void*, void*, std::uint32_t);
}
