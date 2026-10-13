#include "bff_input.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_bff_input() {
    BffGlyph glyph;
    std::memset(&glyph, 0xA5, sizeof(glyph));
    const auto before = glyph;
    assert(initialize_bff_glyph_005f9b80(&glyph) == &glyph);
    assert(glyph.metric_02 == 0 && glyph.metric_06 == 0);
    assert(glyph.pair_count == 0 && glyph.pairs == nullptr);
    assert(glyph.character == before.character && glyph.metric_0a == before.metric_0a);
    assert(glyph.metric_0c == before.metric_0c && glyph.metric_0e == before.metric_0e);
    assert(glyph.index == before.index);
    BffKeyGlyph value;
    std::memset(&value, 0x5A, sizeof(value));
    BffInputNode node;
    std::memset(&node, 0xA5, sizeof(node));
    assert(initialize_bff_node_005fac60(&node, nullptr, &value) == &node);
    assert(node.base.color == 0 && node.base.parent == nullptr);
    assert(node.base.left == nullptr && node.base.right == nullptr);
    assert(std::memcmp(&node.value, &value, sizeof(value)) == 0);
    const std::uint16_t low = 0;
    const std::uint16_t high = 0xFFFF;
    assert(bff_key_less_005fac90(nullptr, nullptr, &low, &high));
    assert(!bff_key_less_005fac90(nullptr, nullptr, &high, &low));
    assert(!bff_key_less_005fac90(nullptr, nullptr, &high, &high));
}

}
