#pragma once
#include "track_model_transform.h"

namespace nr::physics {
extern void* const self_lighting_descriptor_table_006f86d4[6];
extern char self_lighting_descriptor_class_00754f70[23];
extern char self_lighting_registration_name_00754708[23];
extern ModelDescriptorRegistration self_lighting_registration_00f6e35c;
extern char self_lighting_diffuse_true_00754a00[5];
extern char self_lighting_diffuse_false_00754a08[6];
extern char self_lighting_diffuse_format_00754a10[47];
extern char self_lighting_specular_true_00754a40[5];
extern char self_lighting_specular_false_00754a48[6];
extern char self_lighting_specular_format_00754a50[48];
extern char self_lighting_ambient_true_00754a80[5];
extern char self_lighting_ambient_false_00754a88[6];
extern char self_lighting_ambient_format_00754a90[47];
void* __cdecl create_model_self_lighting_005d80d0();
void** __cdecl start_self_lighting_registration_005d8110();
void** __cdecl initialize_self_lighting_registration_005d8120();
void* __fastcall construct_model_self_lighting_005d9d20(void*);
void __fastcall dispose_model_self_lighting_005d9d90(void*);
std::uint32_t __fastcall copy_model_self_lighting_005d9dc0(void*, void*, void*, void*);
void __fastcall describe_model_self_lighting_005d9e90(void*, void*, void*);
std::uint32_t __fastcall query_model_self_lighting_005d9f80(void*, void*, void*);
void* __fastcall clone_model_self_lighting_005d9fb0(void*, void*, void*);
std::uint32_t __fastcall archive_model_self_lighting_005e0a70(void*, void*, Archive*);
const char* __fastcall model_self_lighting_class_005e3d30(void*);
void* __fastcall delete_model_self_lighting_005e3d40(void*, void*, std::uint32_t);
}
