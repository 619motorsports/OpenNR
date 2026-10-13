#include "bff_vertical.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_bff_vertical() {
    BffResource font{};
    BffInputNode nodes[3]{};
    font.tree.count = 3;
    font.tree.sentinel.left = &nodes[1].base;
    nodes[1].base.left = &nodes[0].base;
    nodes[1].base.right = &nodes[2].base;
    nodes[0].value.key = 'A';
    nodes[1].value.key = 'B';
    nodes[2].value.key = 0x80;
    nodes[0].value.glyph.metric_0c = -300;
    nodes[1].value.glyph.metric_0c = 12000;
    nodes[2].value.glyph.metric_0c = 32767;
    nodes[0].value.glyph.metric_0e = -32000;
    nodes[1].value.glyph.metric_0e = -1;
    nodes[2].value.glyph.metric_0e = -32768;
    const std::int32_t defaults[] = {70000, -90000};
    std::memcpy(font.unknown_0c, defaults, sizeof(defaults));
    const std::uint16_t fallback = 'A';
    std::memcpy(font.unknown_0c + 8, &fallback, sizeof(fallback));
    const std::uint16_t empty[] = {0};
    const std::uint16_t text[] = {'A', 'B', 0};
    const std::uint16_t reverse[] = {'B', 'A', 0};
    const std::uint16_t missing[] = {'Z', 0};
    const std::uint16_t minimum[] = {0x80, 0};
    assert(text_metric_0c_005fa810(&font, nullptr, nullptr) == 70000);
    assert(text_metric_0c_005fa810(&font, nullptr, empty) == 70000);
    assert(text_metric_0e_005fa8c0(&font, nullptr, nullptr) == -90000);
    assert(text_metric_0e_005fa8c0(&font, nullptr, empty) == -90000);
    assert(text_metric_0c_005fa810(&font, nullptr, text) == 12000);
    assert(text_metric_0c_005fa810(&font, nullptr, reverse) == 12000);
    assert(text_metric_0e_005fa8c0(&font, nullptr, text) == -1);
    assert(text_metric_0e_005fa8c0(&font, nullptr, reverse) == -1);
    assert(text_metric_0c_005fa810(&font, nullptr, missing) == -300);
    assert(text_metric_0e_005fa8c0(&font, nullptr, missing) == -32000);
    assert(text_metric_0e_005fa8c0(&font, nullptr, minimum) == -32768);
    assert(byte_text_metric_0c_005fa870(&font, nullptr, nullptr) == 70000);
    assert(byte_text_metric_0e_005fa920(&font, nullptr, nullptr) == -90000);
    assert(byte_text_metric_0c_005fa870(&font, nullptr, "") == 70000);
    assert(byte_text_metric_0e_005fa920(&font, nullptr, "") == -90000);
    assert(byte_text_metric_0c_005fa870(&font, nullptr, "AB") == 12000);
    assert(byte_text_metric_0e_005fa920(&font, nullptr, "AB") == -1);
    const char high[] = {static_cast<char>(0x80), 0};
    assert(byte_text_metric_0c_005fa870(&font, nullptr, high) == 32767);
    assert(byte_text_metric_0e_005fa920(&font, nullptr, high) == -32768);
}

}
