#pragma once
#include "track_model_descriptor_startup.h"
#include "graphics/renderer_vertices.h"

namespace nr::physics {
extern void* const morph_vertices_table_006f875c[9];
extern void* const morph_vertex_visitor_table_006f8780[1];
extern char morph_vertices_count_format_00754ad8[21];
extern char morph_keyframes_count_format_00754af0[22];
extern char morph_array_dimension_00754ff0[12];
extern char morph_row_dimension_00754ffc[12];
extern char morph_array_file_00755008[60];
extern char morph_vertices_class_00754fd4[26];
extern char morph_vertices_registration_name_00754774[26];
extern ModelDescriptorRegistration morph_vertices_registration_00f5e8bc;
void* __cdecl create_model_morph_vertices_005d82c0();
void** __cdecl start_morph_vertices_registration_005d8300();
void** __cdecl initialize_morph_vertices_registration_005d8310();
void* __fastcall construct_model_morph_vertices_005db120(void*);
void __fastcall dispose_model_morph_vertices_005db1b0(void*);
std::uint32_t __fastcall archive_model_morph_vertices_005e1730(void*, void*, Archive*);
const char* __fastcall model_morph_vertices_class_005e3e90(void*);
void* __fastcall delete_model_morph_vertices_005e3ea0(void*, void*, std::uint32_t);
void __fastcall describe_model_morph_vertices_005dc790(void*, void*, void*);
void* __fastcall clone_model_morph_vertices_005dc7e0(void*, void*, void*);
void* __fastcall build_model_morph_vertices_005dba00(void*, void*, void*);
void __fastcall morph_vertices_coordinates_005dbae0(void*, void*, std::uint32_t, float*);
std::uint32_t __fastcall morph_vertices_count_005dbad0(void*);
std::uint32_t __fastcall copy_model_morph_vertices_005dbb10(void*, void*, void*, void*);
std::uint32_t __cdecl copy_morph_rows_005e48e0(void**, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl allocate_morph_array_00470ca0(std::uint32_t, std::uint32_t, const char*, const char*, std::uint32_t);
void __fastcall visit_morph_vertices_005db950(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
}
