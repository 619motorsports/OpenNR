#pragma once
#include "../platform/msvc_alias.h"

#include "bff_tree.h"
#include "runtime/rts.h"

namespace nr2003::menus {

#pragma pack(push, 1)
struct BffGlyph {
    std::uint16_t character;
    float metric_02;
    float metric_06;
    std::int16_t metric_0a;
    std::int16_t metric_0c;
    std::int16_t metric_0e;
    std::uint16_t pair_count;
    void* pairs;
    std::uint32_t index;
};

struct BffKeyGlyph {
    std::uint16_t key;
    BffGlyph glyph;
};

struct BffInputNode {
    ResourceNodeBase base;
    BffKeyGlyph value;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(BffGlyph) == 0x1A), "");
NR_ASSERT_LAYOUT_32((offsetof(BffGlyph, pairs) == 0x12), "");
NR_ASSERT_LAYOUT_32((sizeof(BffKeyGlyph) == 0x1C), "");
NR_ASSERT_LAYOUT_32((sizeof(BffInputNode) == 0x2C), "");
NR_ASSERT_LAYOUT_32((offsetof(BffInputNode, value) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(BffInputNode, value) + offsetof(BffKeyGlyph, glyph) + offsetof(BffGlyph, pairs) == 0x24), "");

extern void* renderer_00f5e874;
void* __cdecl bff_allocator_005facb0();
std::int32_t __cdecl load_stp_005d3ad0(PapyFile*, void**);
bool __cdecl bind_bff_bitmap_005d3980(void*, void**);
BffGlyph* __fastcall initialize_bff_glyph_005f9b80(BffGlyph*);
std::int32_t __fastcall read_bff_glyph_005f9bb0(BffGlyph*, void*, PapyFile*);
BffInputNode* __fastcall initialize_bff_node_005fac60(BffInputNode*, void*, const BffKeyGlyph*);
bool __fastcall bff_key_less_005fac90(void*, void*, const std::uint16_t*, const std::uint16_t*);
std::int32_t __fastcall read_bff_header_005f9eb0(BffResource*, void*, PapyFile*);
std::int32_t __fastcall read_bff_glyphs_005f9c50(BffResource*, void*, PapyFile*);
std::int32_t __fastcall read_bff_bitmap_005f9f30(BffResource*, void*, PapyFile*);
void check_bff_input();

}
