#pragma once
#include "../platform/msvc_alias.h"

#include "renderer_clone_methods.h"

namespace nr2003::menus {

extern void* triangle_strip_table_006f8840[7];
extern void* triangle_fan_table_006f885c[7];

// These descriptors retain the original RendererCloneNode layout.
NR_ASSERT_LAYOUT_32((sizeof(RendererCloneNode) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererCloneNode, count) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererCloneNode, coordinates) == 20), "");

void* __fastcall initialize_triangle_strip_005de290(void*);
void __fastcall dispose_triangle_strip_005de2b0(void*);
void* __fastcall initialize_triangle_fan_005de460(void*);
void __fastcall dispose_triangle_fan_005de480(void*);
void* __fastcall destroy_triangle_strip_005e4230(void*, void*, std::uint32_t);
void* __fastcall destroy_triangle_fan_005e4270(void*, void*, std::uint32_t);
void* __cdecl create_triangle_strip_005d84c0();
void* __cdecl create_triangle_fan_005d8530();
const char* __fastcall triangle_strip_name_005e4220(void*);
const char* __fastcall triangle_fan_name_005e4260(void*);
void __fastcall visit_triangle_strip_005de2e0(void*, void*, void*);
void __fastcall visit_triangle_fan_005de4b0(void*, void*, void*);
std::uint32_t __fastcall archive_triangle_strip_005e2660(void*, void*, Archive*);
std::uint32_t __fastcall archive_triangle_fan_005e2700(void*, void*, Archive*);
bool __fastcall copy_triangle_strip_data_005de360(void*, void*, void*, void*);
bool __fastcall copy_triangle_fan_data_005de500(void*, void*, void*, void*);
void __fastcall describe_triangle_strip_005de3d0(void*, void*, void*);
void __fastcall describe_triangle_fan_005de570(void*, void*, void*);
void* __fastcall copy_triangle_strip_graph_005de410(void*, void*, void*);
void* __fastcall copy_triangle_fan_graph_005de5b0(void*, void*, void*);

void check_renderer_triangle_branches();

}
