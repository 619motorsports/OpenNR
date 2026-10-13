#include "bff_metrics.h"

#include <cassert>
#include <cstring>
#include <limits>

namespace nr2003::menus {

void check_bff_metrics() {
    BffResource font{};
    BffInputNode nodes[3]{};
    font.tree.count = 3;
    font.tree.sentinel.left = &nodes[1].base;
    nodes[1].base.left = &nodes[0].base;
    nodes[1].base.right = &nodes[2].base;
    nodes[0].value.key = 'A';
    nodes[1].value.key = 'B';
    nodes[2].value.key = 0xFF80;
    nodes[0].value.glyph.metric_02 = 2.0f;
    nodes[0].value.glyph.metric_06 = 5.25f;
    nodes[1].value.glyph.metric_02 = 1.0f;
    nodes[1].value.glyph.metric_06 = 4.0f;
    nodes[2].value.glyph.metric_02 = 2.0f;
    nodes[2].value.glyph.metric_06 = 1.0f;
    const std::uint16_t fallback = 'A';
    std::memcpy(font.unknown_0c + 8, &fallback, 2);
    unsigned char pairs[12];
    const std::uint16_t pair_key = 'B';
    const float adjustments[2] = {-1.0f, 0.5f};
    for (unsigned i = 0; i < 2; ++i) {
        std::memcpy(pairs + i * 6, &pair_key, 2);
        std::memcpy(pairs + i * 6 + 2, &adjustments[i], 4);
    }
    nodes[0].value.glyph.pair_count = 2;
    nodes[0].value.glyph.pairs = pairs;
    const std::uint16_t text[] = {'A', 'B', 0};
    assert(glyph_advance_005fa480(&font, nullptr, 'A') == 8);
    assert(byte_advance_005fa4c0(&font, nullptr, -128) == 3);
    assert(text_width_005fa4d0(&font, nullptr, text, 0, 0) == 10);
    assert(text_width_005fa4d0(&font, nullptr, text, 1, 0) == 6);
    assert(text_width_005fa4d0(&font, nullptr, text, -1, 0) == 0);
    assert(text_width_005fa4d0(&font, nullptr, text, 0, 1) == 10);
    assert(text_width_005fa4d0(nullptr, nullptr, nullptr, 0, 0) == 0);
    assert(text_position_005fa620(&font, nullptr, text, 0) == 0);
    assert(text_position_005fa620(&font, nullptr, text, 1) == 0);
    assert(text_position_005fa620(&font, nullptr, text, 4) == 1);
    assert(text_position_005fa620(&font, nullptr, text, 8) == 2);
    assert(text_position_005fa620(&font, nullptr, text, 100) == 2);
    assert(text_position_005fa620(nullptr, nullptr, nullptr, 10) == 0);
    assert(byte_text_width_005fa7b0(&font, nullptr, "AB", 0, 0) == 10);
    assert(byte_text_position_005fa760(&font, nullptr, "AB", 8) == 2);
    assert(byte_text_width_005fa7b0(nullptr, nullptr, nullptr, 0, 0) == 0);
    assert(byte_text_position_005fa760(nullptr, nullptr, nullptr, 8) == 0);
    const std::uint8_t bytes[] = {0x80, 0xFF, 0};
    std::uint16_t wide[3];
    widen_font_bytes_005faa60(wide, bytes);
    assert(wide[0] == 0x80 && wide[1] == 0xFF && wide[2] == 0);
    nodes[0].value.glyph.metric_02 = 0.0f;
    nodes[0].value.glyph.metric_06 = 0.2f;
    assert(glyph_advance_005fa480(&font, nullptr, 'A') == 0);
    nodes[0].value.glyph.metric_06 = -0.5f;
    assert(glyph_advance_005fa480(&font, nullptr, 'A') == 1);
    nodes[0].value.glyph.metric_06 = std::numeric_limits<float>::quiet_NaN();
    assert(glyph_advance_005fa480(&font, nullptr, 'A') == 0);
}

}
