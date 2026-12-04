#pragma once
#include "track_model_descriptor_startup.h"
#include "graphics/renderer_vertices.h"

namespace nr::physics {
extern void* const spanning_embedded_table_006f87f8[1];
extern void* const spanning_table_006f87fc[9];
extern void* const spanning_visitor_table_006f8820[1];
extern char spanning_registration_name_007547d0[29];
extern char spanning_class_name_007550a4[29];
extern char spanning_vertex_format_00754b08[21];
extern char spanning_frame_format_00754b20[23];
extern ModelDescriptorRegistration spanning_registration_00f5e8f8;
void* __cdecl create_spanning_005d8440();
void** __cdecl start_spanning_registration_005d8480();
void** __cdecl initialize_spanning_registration_005d8490();
void* __fastcall construct_spanning_005dd690(void*);
void __fastcall dispose_spanning_005dd6f0(void*);
void __fastcall visit_spanning_005dd990(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall spanning_coordinates_005dda60(void*, void*, std::uint32_t, float*);
void* __fastcall build_spanning_005ddaa0(void*, void*, void*);
std::uint32_t __fastcall spanning_count_005ddbd0(void*);
std::uint32_t __fastcall copy_spanning_005ddbe0(void*, void*, void*, void*);
void __fastcall describe_spanning_005de0e0(void*, void*, void*);
void* __fastcall query_spanning_005de130(void*, void*, void*);
void* __fastcall clone_spanning_005de170(void*, void*, void*);
std::uint32_t __fastcall archive_spanning_005e2250(void*, void*, Archive*);
const char* __fastcall spanning_class_005e4190(void*);
void* __fastcall delete_spanning_005e41a0(void*, void*, std::uint32_t);
void* __fastcall delete_spanning_embedded_005e4a30(void*, void*, std::uint32_t);
}
