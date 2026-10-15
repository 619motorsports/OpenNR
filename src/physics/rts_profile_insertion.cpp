#include "rts_tree_lifecycle.h"

namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* parent_slot(void* node) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node) + 4);
}

// Both native insertion bodies contain this same fixup, with the rotations inlined.
void balance(void* tree, void* inserted) {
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
    auto* root = field<void*>(tree, 12);
    field<std::uint32_t>(root, 0) = 0;
    const auto count = field<std::uint32_t>(tree, 0);
    field<std::uint32_t>(tree, 0) = count + 1;
}
}

// rts.dll 10012010, 573 bytes. Duplicate names still follow the right branch.
void** __thiscall RtsProfileOpaque::insert_value_10012010(void** output, void** value) {
    auto* pool = rts_profile_section_pool_100126a0();
    auto* allocator = reinterpret_cast<RtsProfileOpaque*>(reinterpret_cast<std::uintptr_t>(pool) + 0x14);
    auto* node = allocator->allocate_node_100027c0(0x14, 1, rts_profile_node_name_1002b190);
    if (node == nullptr) {
        *reinterpret_cast<void* volatile*>(output) = parent_slot(this);
        return output;
    }
    reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
    auto* cursor = field<void*>(this, 12);
    auto* parent = parent_slot(this);
    const auto entry = *reinterpret_cast<void* volatile*>(value);
    bool less = true;
    field<void*>(node, 16) = entry;
    if (cursor != nullptr) {
        const auto* wanted = field<const char*>(entry, 4);
        do {
            auto* candidate = field<void*>(cursor, 16);
            parent = cursor;
            const auto* name = field<const char*>(candidate, 4);
            less = rts_compare_profile_names_100180e0(wanted, name) < 0;
            cursor = field<void*>(cursor, less ? 8 : 12);
        } while (cursor != nullptr);
    }
    field<void*>(node, 4) = parent;
    field<void*>(parent, less ? 8 : 12) = node;
    field<std::uint32_t>(node, 0) = 1;
    balance(this, node);
    *reinterpret_cast<void* volatile*>(output) = node;
    return output;
}

// rts.dll 10012260, 593 bytes. Nullable names retain the native repeated name read.
void** __thiscall RtsProfileOpaque::insert_section_10012260(void** output, void** value) {
    auto* pool = rts_profile_file_pool_100126d0();
    auto* allocator = reinterpret_cast<RtsProfileOpaque*>(reinterpret_cast<std::uintptr_t>(pool) + 0x14);
    auto* node = allocator->allocate_node_100027c0(0x14, 1, rts_profile_node_name_1002b190);
    if (node == nullptr) {
        *reinterpret_cast<void* volatile*>(output) = parent_slot(this);
        return output;
    }
    reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
    auto* cursor = field<void*>(this, 12);
    auto* parent = parent_slot(this);
    const auto entry = *reinterpret_cast<void* volatile*>(value);
    bool less = true;
    field<void*>(node, 16) = entry;
    if (cursor != nullptr) {
        const auto* wanted = field<const char*>(entry, 4);
        do {
            auto* candidate = field<void*>(cursor, 16);
            parent = cursor;
            less = wanted == nullptr && field<const char*>(candidate, 4) != nullptr;
            if (!less) {
                const auto* name = field<const char*>(candidate, 4);
                less = name != nullptr && rts_compare_profile_names_100180e0(wanted, name) < 0;
            }
            cursor = field<void*>(cursor, less ? 8 : 12);
        } while (cursor != nullptr);
    }
    field<void*>(node, 4) = parent;
    field<void*>(parent, less ? 8 : 12) = node;
    field<std::uint32_t>(node, 0) = 1;
    balance(this, node);
    *reinterpret_cast<void* volatile*>(output) = node;
    return output;
}

}
