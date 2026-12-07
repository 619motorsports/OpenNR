#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::menus {

struct RendererCloneHeader {
    void** table;
    std::uint32_t references;
    char* name;
};

struct RendererCloneNode {
    RendererCloneHeader base;
    RendererCloneNode* next;
    std::uint32_t count;
    std::uint32_t* coordinates;
};

struct RendererCloneObject {
    RendererCloneHeader base;
    void* attribute;
    RendererCloneNode* nodes;
};

NR_ASSERT_LAYOUT_32((sizeof(RendererCloneHeader) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(RendererCloneNode) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererCloneNode, next) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererCloneNode, count) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererCloneNode, coordinates) == 20), "");
NR_ASSERT_LAYOUT_32((sizeof(RendererCloneObject) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererCloneObject, attribute) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererCloneObject, nodes) == 16), "");

extern void* renderer_object_table_006f85f4[6];
extern void* renderer_node_base_table_006f8824[7];
extern void* renderer_node_table_006f8878[7];
extern void* renderer_clone_table_006f88b0[6];
// This symbol names the original buffer address. Its full extent remains unknown.
extern std::uint32_t renderer_clone_scratch_00f5e908;
extern std::uint8_t renderer_clone_reverse_00f6e3e4;
extern std::uint32_t renderer_clone_count_00f6e3e8;

void __fastcall initialize_renderer_object_005d8c00(void*);
void* __fastcall initialize_renderer_node_base_005de1c0(void*);
void* __fastcall initialize_renderer_node_005de600(void*);
void* __fastcall initialize_renderer_clone_005de920(void*);
void* __cdecl create_renderer_clone_node_005d85a0();
void __fastcall set_renderer_clone_coordinates_005de6b0(void*, void*, const void*, std::uint32_t);
void __fastcall collect_renderer_clone_coordinates_005e38c0(void*, void*, const void*);
void __fastcall copy_renderer_clone_005e39a0(void*, void*, void*, std::uint32_t);

}
