#include "bff_lookup.h"

#include <cstring>

namespace nr2003::menus {

ResourceNodeBase** __fastcall find_bff_glyph_005fab80(ResourceTree* tree, void*,
    ResourceNodeBase** result, const BffKeyGlyph* key) {
    auto* node = tree->sentinel.left;
    ResourceNodeBase* candidate = nullptr;
    while (node != nullptr) {
        if (reinterpret_cast<BffInputNode*>(node)->value.key < key->key) node = node->right;
        else {
            candidate = node;
            node = node->left;
        }
    }
    if (candidate == nullptr || key->key < reinterpret_cast<BffInputNode*>(candidate)->value.key) {
        *result = &tree->sentinel;
    } else *result = candidate;
    return result;
}

BffGlyph* __fastcall copy_bff_glyph_005fa1a0(BffResource* object, void*,
    BffGlyph* output, std::uint32_t character) {
    auto& tree = object->tree;
    ResourceNodeBase* node;
    BffKeyGlyph key;
    if (tree.count == 0) bff_end_005fab70(&tree, nullptr, &node);
    else {
        key.key = static_cast<std::uint16_t>(character);
        std::memcpy(&key.glyph, &reinterpret_cast<BffInputNode*>(tree.sentinel.left)->value.glyph, sizeof(key.glyph));
        find_bff_glyph_005fab80(&tree, nullptr, &node, &key);
    }
    if (node == &tree.sentinel) {
        if (tree.count == 0) bff_end_005fab70(&tree, nullptr, &node);
        else {
            std::memcpy(&key.key, object->unknown_0c + 8, sizeof(key.key));
            std::memcpy(&key.glyph, &reinterpret_cast<BffInputNode*>(tree.sentinel.left)->value.glyph, sizeof(key.glyph));
            auto* current = tree.sentinel.left;
            ResourceNodeBase* candidate = nullptr;
            while (current != nullptr) {
                if (bff_key_less_005fac90(nullptr, nullptr, &reinterpret_cast<BffInputNode*>(current)->value.key, &key.key)) {
                    current = current->right;
                } else {
                    candidate = current;
                    current = current->left;
                }
            }
            if (candidate != nullptr && !bff_key_less_005fac90(nullptr, nullptr, &key.key,
                &reinterpret_cast<BffInputNode*>(candidate)->value.key)) node = candidate;
            else bff_end_005fab70(&tree, nullptr, &node);
        }
    }
    // The original also copies from the sentinel when neither key exists.
    std::memcpy(output, reinterpret_cast<std::uint8_t*>(node) + 0x12, sizeof(*output));
    return output;
}

std::uint32_t __fastcall bff_glyph_index_005fa180(BffResource* object, void*, std::uint32_t character) {
    BffGlyph glyph;
    copy_bff_glyph_005fa1a0(object, nullptr, &glyph, character);
    return glyph.index;
}

}
