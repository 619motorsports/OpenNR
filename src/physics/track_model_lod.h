#pragma once
#include <cstdint>

namespace nr::physics {
extern void* const lod_descriptor_table_006f8654[6];
extern char lod_descriptor_name_00754f00[20];
extern char lod_position_format_00754958[24];
extern char lod_distance_format_00754970[13];
void* __cdecl create_model_lod_005d7ea0();
void* __fastcall construct_model_lod_005d8fd0(void*);
std::uint32_t __fastcall allocate_model_lod_samples_005d9010(void*, void*, std::uint32_t);
void __fastcall dispose_model_lod_005d9040(void*);
std::uint8_t __fastcall copy_model_lod_005d90b0(void*, void*, void*, void*);
void __fastcall describe_model_lod_005d9190(void*, void*, void*);
std::uint32_t __fastcall query_model_lod_005d9220(void*, void*, void*);
void* __fastcall clone_model_lod_005d9260(void*, void*, void*);
const char* __fastcall model_lod_class_005e3bf0(void*);
void* __fastcall delete_model_lod_005e3c00(void*, void*, std::uint32_t);
}
