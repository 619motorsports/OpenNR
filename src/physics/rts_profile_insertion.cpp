#include "rts_tree_lifecycle.h"
#include "rts_archive_file.h"

namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* parent_slot(void* node) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node) + 4);
}

// The three native insertions use the same color and rotation rules.
void balance_rts_inserted_node(void* tree, void* inserted) {
    auto* working = inserted;
    auto* slot = parent_slot(inserted);
    auto* end = parent_slot(tree);
    auto* parent = field<void*>(slot, 0);
    while (parent != end) {
        parent = field<void*>(slot, 0);
        if (field<std::uint32_t>(parent, 0) != 1)
            break;
        auto* grandparent = field<void*>(parent, 4);
        if (parent == field<void*>(grandparent, 8)) {
            auto* uncle = field<void*>(grandparent, 12);
            if (uncle != nullptr && field<std::uint32_t>(uncle, 0) == 1) {
                field<std::uint32_t>(parent, 0) = 0;
                field<std::uint32_t>(uncle, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                working = field<void*>(parent, 4);
            } else {
                if (working == field<void*>(parent, 12)) {
                    working = parent;
                    reinterpret_cast<RtsProfileOpaque*>(working)->rotate_left_10011f20();
                    slot = parent_slot(working);
                }
                parent = field<void*>(slot, 0);
                field<std::uint32_t>(parent, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                reinterpret_cast<RtsProfileOpaque*>(grandparent)->rotate_right_10011f60();
            }
        } else {
            auto* uncle = field<void*>(grandparent, 8);
            if (uncle != nullptr && field<std::uint32_t>(uncle, 0) == 1) {
                field<std::uint32_t>(parent, 0) = 0;
                field<std::uint32_t>(uncle, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                working = field<void*>(parent, 4);
            } else {
                if (working == field<void*>(parent, 8)) {
                    working = parent;
                    reinterpret_cast<RtsProfileOpaque*>(working)->rotate_right_10011f60();
                    slot = parent_slot(working);
                }
                parent = field<void*>(slot, 0);
                field<std::uint32_t>(parent, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                reinterpret_cast<RtsProfileOpaque*>(grandparent)->rotate_left_10011f20();
            }
        }
        parent = field<void*>(working, 4);
        slot = parent_slot(working);
    }
}

template<bool nullable>
void** insert_profile_node(void* tree, void** output, void** query, void* pool) {
    auto* const sentinel = parent_slot(tree);
    auto* const allocator = reinterpret_cast<RtsProfileOpaque*>(static_cast<std::uint8_t*>(pool) + 0x14);
    auto* const inserted = allocator->allocate_node_100027c0(0x14, 1, rts_profile_node_name_1002b190);
    if (inserted == nullptr) {
        field<void*>(output, 0) = sentinel;
        return output;
    }
    reinterpret_cast<RtsProfileOpaque*>(inserted)->construct_tree_100027f0();
    auto* cursor = field<void*>(tree, 0xc);
    auto* const value = field<void*>(query, 0);
    field<void*>(inserted, 0x10) = value;
    auto* parent = sentinel;
    bool left = true;
    if (cursor != nullptr) {
        const auto* name = field<const char*>(value, 4);
        do {
            parent = cursor;
            auto* const resident = field<void*>(cursor, 0x10);
            if constexpr (nullable) {
                if (name == nullptr && field<const char*>(resident, 4) != nullptr)
                    left = true;
                else if (const auto* present_name = field<const char*>(resident, 4))
                    left = rts_compare_profile_names_100180e0(name, present_name) < 0;
                else
                    left = false;
            } else {
                left = rts_compare_profile_names_100180e0(name, field<const char*>(resident, 4)) < 0;
            }
            cursor = field<void*>(cursor, left ? 8 : 12);
        } while (cursor != nullptr);
    }
    field<void*>(inserted, 4) = parent;
    field<void*>(parent, left ? 8 : 12) = inserted;
    field<std::uint32_t>(inserted, 0) = 1;
    balance_rts_inserted_node(tree, inserted);
    field<std::uint32_t>(field<void*>(tree, 0xc), 0) = 0;
    field<std::uint32_t>(tree, 0) += 1u;
    field<void*>(output, 0) = inserted;
    return output;
}
}

// RTS 10012010. Equal names follow the right branch.
void** __thiscall RtsProfileOpaque::insert_value_10012010(void** output, void** query) {
    return insert_profile_node<false>(this, output, query, rts_profile_section_pool_100126a0());
}

// RTS 10012260. A null name sorts before named sections.
void** __thiscall RtsProfileOpaque::insert_section_10012260(void** output, void** query) {
    return insert_profile_node<true>(this, output, query, rts_profile_file_pool_100126d0());
}

// RTS 10003F70. Equal keys follow the right branch.
void** __thiscall RtsArchiveCacheTreeOpaque::insert_10003f70(void** output, void** query) {
    auto* const end = parent_slot(this);
    auto* pool = rts_archive_cache_allocator_10004250();
    auto* const allocator = reinterpret_cast<RtsProfileOpaque*>(static_cast<std::uint8_t*>(pool) + 0x14);
    auto* const node = allocator->allocate_node_100027c0(0x14, 1, rts_profile_node_name_1002b190);
    if (node == nullptr) {
        field<void*>(output, 0) = end;
        return output;
    }
    reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
    auto* const value = field<void*>(query, 0);
    auto* cursor = field<void*>(this, 0xc);
    field<void*>(node, 0x10) = value;
    auto* parent = end;
    bool left = true;
    if (cursor != nullptr) {
        const auto key = field<std::uint32_t>(value, 0);
        do {
            parent = cursor;
            left = key < field<std::uint32_t>(field<void*>(cursor, 0x10), 0);
            cursor = field<void*>(cursor, left ? 8 : 12);
        } while (cursor != nullptr);
    }
    field<void*>(node, 4) = parent;
    field<void*>(parent, left ? 8 : 12) = node;
    field<std::uint32_t>(node, 0) = 1;
    balance_rts_inserted_node(this, node);
    const auto count = field<std::uint32_t>(this, 0);
    auto* const root = field<void*>(this, 0xc);
    field<std::uint32_t>(this, 0) = count + 1u;
    field<void*>(output, 0) = node;
    field<std::uint32_t>(root, 0) = 0;
    return output;
}

} // namespace nr::physics
