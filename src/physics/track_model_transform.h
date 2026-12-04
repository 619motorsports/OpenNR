#pragma once
#include "track_model_descriptor_startup.h"
#include "runtime/rts.h"

namespace nr::physics {
extern void* const transform_descriptor_table_006f8684[7];
extern char transform_descriptor_class_00754f2c[20];
extern char transform_registration_name_007546e0[20];
extern char transform_position_format_00754980[24];
extern char transform_angles_format_00754998[33];
extern ModelDescriptorRegistration transform_registration_00f6e3c8;
void* __cdecl create_model_transform_005d7ff0();
void** __cdecl start_transform_registration_005d8020();
void** __cdecl initialize_transform_registration_005d8030();
void* __fastcall construct_model_transform_005d95c0(void*);
void __fastcall dispose_model_transform_005d9600(void*);
void* __fastcall share_model_transform_005d9630(void*);
std::uint32_t __fastcall copy_model_transform_005d96a0(void*, void*, void*, void*);
void __fastcall describe_model_transform_005d9730(void*, void*, void*);
std::uint32_t __fastcall query_model_transform_005d97c0(void*, void*, void*);
void* __fastcall clone_model_transform_005d97f0(void*, void*, void*);
std::uint32_t __fastcall archive_transform_descriptor_005e07f0(void*, void*, Archive*);
const char* __fastcall model_transform_class_005e3c70(void*);
void* __fastcall delete_model_transform_005e3c80(void*, void*, std::uint32_t);
}
