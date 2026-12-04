#include "bff_input.h"

#include <cstring>

namespace nr2003::menus {

BffGlyph* __fastcall initialize_bff_glyph_005f9b80(BffGlyph* glyph) {
    glyph->metric_02 = 0;
    glyph->metric_06 = 0;
    glyph->pair_count = 0;
    glyph->pairs = nullptr;
    return glyph;
}

BffInputNode* __fastcall initialize_bff_node_005fac60(BffInputNode* node, void*, const BffKeyGlyph* value) {
    node->base.color = 0;
    node->base.parent = nullptr;
    node->base.left = nullptr;
    node->base.right = nullptr;
    std::memcpy(&node->value, value, 0x1C);
    return node;
}

bool __fastcall bff_key_less_005fac90(void*, void*, const std::uint16_t* left, const std::uint16_t* right) {
    return *left < *right;
}

}
