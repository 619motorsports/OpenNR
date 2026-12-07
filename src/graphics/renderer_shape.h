#pragma once
#include "../platform/msvc_alias.h"

#include "renderer_clone_methods.h"

namespace nr2003::menus {

struct RendererShapeDescriptor {
    RendererCloneHeader base;
    void* first_object;
    void* second_object;
};

NR_ASSERT_LAYOUT_32((sizeof(RendererCloneHeader) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(RendererShapeDescriptor) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererShapeDescriptor, first_object) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererShapeDescriptor, second_object) == 16), "");

extern void* child_node_table_006f860c[6];
extern void* shape_descriptor_table_006f8900[6];

void* __fastcall initialize_child_node_005d8d80(void*);
void __fastcall dispose_child_node_005d8d90(void*);
void* __fastcall destroy_child_node_005e3b40(void*, void*, std::uint32_t);
void* __fastcall initialize_shape_descriptor_005df580(void*);
void __fastcall dispose_shape_descriptor_005df5a0(void*);
void* __fastcall destroy_shape_descriptor_005e43f0(void*, void*, std::uint32_t);
void* __cdecl create_shape_descriptor_005d87f0();
const char* __fastcall child_node_name_005e3b30(void*);
const char* __fastcall shape_descriptor_name_005e43e0(void*);
std::uint32_t __fastcall archive_child_node_005e0360(void*, void*, Archive*);
std::uint32_t __fastcall archive_shape_descriptor_005e2fb0(void*, void*, Archive*);
void __fastcall describe_shape_descriptor_005df630(void*, void*, void*);
std::uint32_t __fastcall query_shape_descriptor_005df670(void*, void*, void*);
void* __fastcall copy_shape_descriptor_graph_005df6b0(void*, void*, void*);
bool __fastcall copy_shape_descriptor_data_005df5d0(void*, void*, void*, void*);

void check_renderer_shape_names();

}
