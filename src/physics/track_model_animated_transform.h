#pragma once
#include "track_model_transform.h"

namespace nr::physics {
extern void* const animated_transform_table_006f86a0[7];
extern char animated_transform_class_00754f40[28];
extern char animated_transform_registration_name_007546c4[28];
extern ModelDescriptorRegistration animated_transform_registration_00f5e88c;
void* __cdecl create_animated_transform_005d7f80();
void** __cdecl start_animated_transform_registration_005d7fb0();
void** __cdecl initialize_animated_transform_registration_005d7fc0();
void* __fastcall construct_animated_transform_005d9840(void*);
void __fastcall dispose_animated_transform_005d9860(void*);
void* __fastcall share_animated_transform_005d98b0(void*);
std::uint32_t __fastcall copy_animated_transform_005d99b0(void*, void*, void*, void*);
void __fastcall describe_animated_transform_005d9a60(void*, void*, void*);
std::uint32_t __fastcall query_animated_transform_005d9a90(void*, void*, void*);
void* __fastcall clone_animated_transform_005d9ac0(void*, void*, void*);
std::uint32_t __fastcall archive_animated_transform_005e08e0(void*, void*, Archive*);
const char* __fastcall animated_transform_class_005e3cb0(void*);
void* __fastcall delete_animated_transform_005e3cc0(void*, void*, std::uint32_t);
}
