#pragma once
#include "../platform/msvc_alias.h"

#include "renderer_clone_methods.h"
#include "physics/track_links.h"

namespace nr2003::menus {

struct RendererVertexChannels {
    void** table;
    double* channels[24];
};

struct RendererPlainVertices {
    RendererCloneHeader base;
    RendererVertexChannels attributes;
    std::uint32_t count;
    double* x;
    double* y;
    double* z;
    double* unknown_80;
    double* normal_x;
    double* normal_y;
    double* normal_z;
};

NR_ASSERT_LAYOUT_32((sizeof(RendererVertexChannels) == 0x64), "");
NR_ASSERT_LAYOUT_32((sizeof(RendererPlainVertices) == 0x90), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererPlainVertices, attributes) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererPlainVertices, count) == 0x70), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererPlainVertices, x) == 0x74), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererPlainVertices, normal_z) == 0x8c), "");

extern void* vertex_list_table_006f86ec[9];
extern void* vertex_channels_table_006f8710[1];
extern void* plain_channels_table_006f8714[1];
extern void* plain_vertices_table_006f8718[9];
extern void* plain_vertex_visitor_table_006f873c[1];

void* __fastcall initialize_vertex_list_005da000(void*);
void __fastcall dispose_vertex_list_005da070(void*);
void* __fastcall initialize_vertex_channels_005da080(void*);
void __fastcall dispose_vertex_channels_005da0e0(void*);
void* __fastcall initialize_plain_vertices_005daa20(void*);
void __fastcall dispose_plain_vertices_005daa70(void*);
void* __fastcall destroy_vertex_list_005e3db0(void*, void*, std::uint32_t);
void* __fastcall destroy_vertex_channels_005e3de0(void*, void*, std::uint32_t);
void* __fastcall destroy_plain_vertices_005e3e20(void*, void*, std::uint32_t);
void* __fastcall destroy_plain_channels_005e4a10(void*, void*, std::uint32_t);
void* __cdecl create_plain_vertices_005d81c0();
void* __cdecl allocate_vertex_channel_005da010(std::uint32_t);
const char* __fastcall vertex_list_name_005e3da0(void*);
const char* __fastcall plain_vertices_name_005e3e10(void*);
void* __fastcall copy_vertex_list_coordinates_005e3d70(void*, void*, void*);
void __fastcall vertex_list_coordinates_005e3d80(void*, void*, std::uint32_t, float*);
std::uint32_t __fastcall vertex_list_count_005e3d90(void*);
void __fastcall plain_vertices_coordinates_005dad30(void*, void*, std::uint32_t, float*);
std::uint32_t __fastcall plain_vertices_count_005dad20(void*);
using nr::physics::normalize_track_vector_005f6a70;
std::uint32_t __fastcall archive_vertex_list_005e0be0(void*, void*, Archive*);
std::uint32_t __fastcall archive_plain_vertices_005e11f0(void*, void*, Archive*);
std::uint32_t __fastcall archive_vertex_channels_005e0c40(void*, void*, Archive*, std::uint32_t);
bool __fastcall copy_vertex_channels_005da2c0(void*, void*, void*, void*, std::uint32_t);
bool __fastcall copy_plain_vertices_data_005dad60(void*, void*, void*, void*);
void* __fastcall copy_plain_vertices_graph_005dafe0(void*, void*, void*);
void* __fastcall build_plain_vertices_005dac80(void*, void*, void*);
void __fastcall collect_plain_vertices_005dab40(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall describe_plain_vertices_005dafa0(void*, void*, void*);

void check_renderer_vertices_access();

}
