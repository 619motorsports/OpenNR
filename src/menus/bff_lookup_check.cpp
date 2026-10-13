#include "bff_lookup.h"

#include <cassert>
#include <cstring>
#include <initializer_list>

namespace nr2003::menus {

void check_bff_lookup() {
    BffResource object{};
    BffInputNode nodes[3]{};
    object.tree.count = 3;
    object.tree.sentinel.left = &nodes[1].base;
    nodes[1].base.left = &nodes[0].base;
    nodes[1].base.right = &nodes[2].base;
    for (unsigned i = 0; i < 3; ++i) {
        nodes[i].value.key = static_cast<std::uint16_t>(20 + i * 10);
        std::memset(&nodes[i].value.glyph, 0x20 + i, sizeof(BffGlyph));
        nodes[i].value.glyph.index = 100 + i;
    }
    const std::uint16_t fallback = 30;
    std::memcpy(object.unknown_0c + 8, &fallback, sizeof(fallback));
    ResourceNodeBase* found;
    BffKeyGlyph key{};
    for (unsigned i = 0; i < 3; ++i) {
        key.key = nodes[i].value.key;
        assert(find_bff_glyph_005fab80(&object.tree, nullptr, &found, &key) == &found);
        assert(found == &nodes[i].base);
        BffGlyph output;
        assert(copy_bff_glyph_005fa1a0(&object, nullptr, &output, key.key) == &output);
        assert(std::memcmp(&output, &nodes[i].value.glyph, sizeof(output)) == 0);
        assert(bff_glyph_index_005fa180(&object, nullptr, 0x10000 + key.key) == 100 + i);
    }
    for (const auto character : {0u, 21u, 31u, 0xFFFFu}) {
        key.key = static_cast<std::uint16_t>(character);
        find_bff_glyph_005fab80(&object.tree, nullptr, &found, &key);
        assert(found == &object.tree.sentinel);
        assert(bff_glyph_index_005fa180(&object, nullptr, character) == 101);
    }
    alignas(4) std::uint8_t padded[sizeof(BffResource) + sizeof(BffGlyph)]{};
    auto* empty = reinterpret_cast<BffResource*>(padded);
    const auto* sentinel_bytes = padded + offsetof(BffResource, tree) + offsetof(ResourceTree, sentinel) + 0x12;
    BffGlyph output;
    copy_bff_glyph_005fa1a0(empty, nullptr, &output, 0);
    assert(std::memcmp(&output, sentinel_bytes, sizeof(output)) == 0);
}

}
