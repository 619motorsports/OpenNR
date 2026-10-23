#pragma once
#include "track_model_descriptor_startup.h"
#include "graphics/renderer_vertices.h"

namespace nr::physics {
extern void* const region_morph_embedded_table_006f8784[1];
extern void* const region_morph_table_006f8788[9];
extern void* const region_morph_visitor_table_006f87ac[1];
extern char region_morph_registration_name_00754754[32];
extern char region_morph_class_name_00755044[32];
extern ModelDescriptorRegistration region_morph_registration_00f6e344;
void* __cdecl create_region_morph_005d8240();
void** __cdecl start_region_morph_registration_005d8280();
void** __cdecl initialize_region_morph_registration_005d8290();
void* __fastcall construct_region_morph_005dc830(void*);
void __fastcall dispose_region_morph_005dc890(void*);
void __fastcall visit_region_morph_005dc9c0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __fastcall build_region_morph_005dca20(void*, void*, void*);
std::uint32_t __fastcall region_morph_count_005dcbb0(void*);
void __fastcall region_morph_coordinates_005dcbc0(void*, void*, std::uint32_t, float*);
std::uint32_t __fastcall remap_region_morph_record_005dcbf0(void*, void*, void*, void*);
std::uint32_t __fastcall copy_region_morph_record_005dce10(void*, void*, void*);
void __fastcall describe_region_morph_005dd080(void*, void*, void*);
std::uint8_t __fastcall copy_region_morph_005dd0a0(void*, void*, void*, void*);
void* __fastcall clone_region_morph_005dd400(void*, void*, void*);
std::uint32_t __fastcall archive_region_morph_005e1350(void*, void*, Archive*);
const char* __fastcall region_morph_class_005e3ed0(void*);
void* __fastcall delete_region_morph_005e3ee0(void*, void*, std::uint32_t);
void __fastcall dispose_region_morph_record_005e3f10(void*);
void* __fastcall delete_region_morph_embedded_005e4a20(void*, void*, std::uint32_t);
}
