#include "bff_input.h"
#include "resource_balance.h"

#include <cstring>

namespace nr2003::menus {

void* renderer_00f5e874{};

std::int32_t __fastcall read_bff_glyph_005f9bb0(BffGlyph* glyph, void*, PapyFile* file) {
    auto* native_file = reinterpret_cast<::PapyFile*>(file);
    ::fileReadUint16(native_file, &glyph->character);
    ::fileReadFloat(native_file, &glyph->metric_02);
    ::fileReadFloat(native_file, &glyph->metric_06);
    ::fileReadInt16(native_file, &glyph->metric_0a);
    ::fileReadInt16(native_file, &glyph->metric_0c);
    ::fileReadInt16(native_file, &glyph->metric_0e);
    ::fileReadUint16(native_file, &glyph->pair_count);
    if (glyph->pair_count != 0) {
        const auto bytes = static_cast<unsigned long>(glyph->pair_count) * 6;
        void* allocation;
        glyph->pairs = static_cast<int>(::_memAlloc(&allocation, bytes)) == 0 ? nullptr : allocation;
        if (glyph->pairs == nullptr) return 0;
        ::_fileReadExact(native_file, glyph->pairs, bytes);
    }
    return 1;
}

std::int32_t __fastcall read_bff_header_005f9eb0(BffResource* object, void*, PapyFile* file) {
    auto* native_file = reinterpret_cast<::PapyFile*>(file);
    std::uint16_t value;
    if (static_cast<int>(::fileReadUint16(native_file, &value)) != 1) return 0;
    const auto first = static_cast<std::uint32_t>(value);
    std::memcpy(object->unknown_0c, &first, 4);
    if (static_cast<int>(::fileReadUint16(native_file, &value)) != 1) return 0;
    const auto second = static_cast<std::uint32_t>(value);
    std::memcpy(object->unknown_0c + 4, &second, 4);
    if (static_cast<int>(::fileReadUint16(native_file, &value)) != 1) return 0;
    const auto third = static_cast<std::uint32_t>(value);
    std::memcpy(object->unknown_0c + 8, &third, 4);
    return 1;
}

std::int32_t __fastcall read_bff_glyphs_005f9c50(BffResource* object, void*, PapyFile* file) {
    std::uint16_t count;
    ::fileReadUint16(reinterpret_cast<::PapyFile*>(file), &count);
    auto glyph_count = static_cast<std::uint32_t>(count);
    std::memcpy(object->unknown_0c + 0xC, &glyph_count, 4);
    BffGlyph glyph;
    initialize_bff_glyph_005f9b80(&glyph);
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(glyph_count); ++index) {
        if (read_bff_glyph_005f9bb0(&glyph, nullptr, file) == 0) return 0;
        glyph.index = index;
        BffKeyGlyph value;
        value.key = glyph.character;
        std::memcpy(&value.glyph, &glyph, sizeof(glyph));
        auto* allocator_state = static_cast<std::uint8_t*>(bff_allocator_005facb0());
        auto* allocator = reinterpret_cast<ResourceNodeAllocator*>(allocator_state + 0x2C);
        auto* node = static_cast<BffInputNode*>(allocator->allocate_0045baa0(0x2C, 1, node_allocation_name_0073473c));
        if (node != nullptr) node = initialize_bff_node_005fac60(node, nullptr, &value);
        auto& tree = object->tree;
        if (node == nullptr) {
            ResourceNodeBase* end;
            bff_end_005fab70(&tree, nullptr, &end);
        } else {
            auto* current = tree.sentinel.left;
            auto* parent = &tree.sentinel;
            bool left = true;
            while (current != nullptr) {
                parent = current;
                const auto* key = &reinterpret_cast<BffInputNode*>(current)->value.key;
                left = bff_key_less_005fac90(allocator_state + 0x2E, nullptr, &value.key, key);
                current = left ? current->left : current->right;
            }
            node->base.parent = parent;
            if (left) parent->left = &node->base;
            else parent->right = &node->base;
            node->base.color = 1;
            rebalance_resource_node(tree, &node->base);
        }
        glyph.pairs = nullptr;
        std::memcpy(&glyph_count, object->unknown_0c + 0xC, 4);
    }
    return 1;
}

bool __cdecl bind_bff_bitmap_005d3980(void* image, void** output) {
    if (renderer_00f5e874 == nullptr) return false;
    using Bind = std::int32_t (__thiscall*)(void*, void**, void*);
    auto** table = *static_cast<void***>(renderer_00f5e874);
    const auto result = reinterpret_cast<Bind>(table[0x114 / 4])(renderer_00f5e874, output, image);
    auto* references = reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(image) + 4);
    --*references;
    if (static_cast<std::int32_t>(*references) < 1) {
        using Destroy = void* (__thiscall*)(void*, std::uint32_t);
        auto** image_table = *static_cast<void***>(image);
        reinterpret_cast<Destroy>(image_table[0])(image, 1);
    }
    return result == 1;
}

std::int32_t __fastcall read_bff_bitmap_005f9f30(BffResource* object, void*, PapyFile* file) {
    void* image;
    return load_stp_005d3ad0(file, &image) == 1 && bind_bff_bitmap_005d3980(image, &object->bitmap) ? 1 : 0;
}

}
