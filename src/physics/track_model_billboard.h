#pragma once
#include "track_model_transform.h"

namespace nr::physics {
extern void* const billboard_descriptor_table_006f86bc[6];
extern char billboard_descriptor_class_00754f5c[20];
extern char billboard_registration_name_007546f4[20];
extern char billboard_translation_format_007549bc[34];
extern char billboard_axis_format_007549e0[29];
extern ModelDescriptorRegistration billboard_registration_00f5e880;
void* __cdecl create_model_billboard_005d8060();
void** __cdecl start_billboard_registration_005d8090();
void** __cdecl initialize_billboard_registration_005d80a0();
void* __fastcall construct_model_billboard_005d9b10(void*);
void __fastcall dispose_model_billboard_005d9b50(void*);
std::uint32_t __fastcall copy_model_billboard_005d9b80(void*, void*, void*, void*);
void __fastcall describe_model_billboard_005d9c10(void*, void*, void*);
std::uint32_t __fastcall query_model_billboard_005d9ca0(void*, void*, void*);
void* __fastcall clone_model_billboard_005d9cd0(void*, void*, void*);
std::uint32_t __fastcall archive_model_billboard_005e0980(void*, void*, Archive*);
const char* __fastcall model_billboard_class_005e3cf0(void*);
void* __fastcall delete_model_billboard_005e3d00(void*, void*, std::uint32_t);
}
