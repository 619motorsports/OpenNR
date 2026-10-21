#include "rts_persistent_transfer.h"
#include "rts_persistent_fields.h"
#include "rts_profile.h"

namespace nr::physics {
using namespace persistent_detail;
namespace {
void rotate(void* node, std::uint32_t child_offset, std::uint32_t opposite_offset) {
    auto* pivot = pointer(word(node, child_offset));
    const auto moved = word(pivot, opposite_offset);
    word(node, child_offset) = moved;
    if (word(pivot, opposite_offset) != 0) {
        auto* child = pointer(word(pivot, opposite_offset));
        word(child, 4) = address(node);
    }
    const auto old_parent = word(node, 4);
    word(pivot, 4) = old_parent;
    auto* parent = pointer(word(node, 4));
    if (node == pointer(word(parent, 8))) word(parent, 8) = address(pivot);
    else word(parent, 12) = address(pivot);
    word(pivot, opposite_offset) = address(node);
    word(node, 4) = address(pivot);
}
void balance(void* node, void* sentinel) {
    auto* current = node;
    auto* parent_word = add(current, 4);
    auto* parent = pointer(word(parent_word));
    while (parent != sentinel) {
        parent = pointer(word(parent_word));
        if (word(parent) != 1) break;
        auto* grandparent = pointer(word(parent, 4));
        if (parent == pointer(word(grandparent, 8))) {
            auto* uncle = pointer(word(grandparent, 12));
            if (uncle != nullptr && word(uncle) == 1) {
                word(parent) = 0;
                word(uncle) = 0;
                auto* fresh_parent = pointer(word(parent_word));
                word(pointer(word(fresh_parent, 4))) = 1;
                fresh_parent = pointer(word(parent_word));
                current = pointer(word(fresh_parent, 4));
            } else {
                if (current == pointer(word(parent, 12))) {
                    rotate(parent, 12, 8);
                    current = parent;
                    parent_word = add(current, 4);
                }
                word(pointer(word(parent_word))) = 0;
                auto* fresh_parent = pointer(word(parent_word));
                word(pointer(word(fresh_parent, 4))) = 1;
                fresh_parent = pointer(word(parent_word));
                rotate(pointer(word(fresh_parent, 4)), 8, 12);
            }
        } else {
            auto* uncle = pointer(word(grandparent, 8));
            if (uncle != nullptr && word(uncle) == 1) {
                word(parent) = 0;
                word(uncle) = 0;
                auto* fresh_parent = pointer(word(parent_word));
                word(pointer(word(fresh_parent, 4))) = 1;
                fresh_parent = pointer(word(parent_word));
                current = pointer(word(fresh_parent, 4));
            } else {
                if (current == pointer(word(parent, 8))) {
                    rotate(parent, 8, 12);
                    current = parent;
                    parent_word = add(current, 4);
                }
                word(pointer(word(parent_word))) = 0;
                auto* fresh_parent = pointer(word(parent_word));
                word(pointer(word(fresh_parent, 4))) = 1;
                fresh_parent = pointer(word(parent_word));
                rotate(pointer(word(fresh_parent, 4)), 12, 8);
            }
        }
        parent_word = add(current, 4);
        parent = pointer(word(parent_word));
    }
}
}

std::uint32_t* __thiscall RtsPersistentNameTree::insert_10002580(
    std::uint32_t* volatile output, const void* volatile query) {
    auto* pool = persistent_name_pool_10002bf0();
    auto* allocator = reinterpret_cast<RtsProfileOpaque*>(add(pool, 0x34));
    auto* node = allocator->allocate_node_100027c0(0x34, 1, rts_profile_node_name_1002b190);
    if (node == nullptr) {
        auto* destination = output;
        word(destination) = address(this) + 4u;
        return destination;
    }
    reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
    reinterpret_cast<RtsPersistentNamePair*>(add(node, 16))->copy_10002bc0(query);
    auto child = word(this, 12);
    auto* parent = add(this, 4);
    bool left = true;
    while (child != 0) {
        parent = pointer(child);
        left = reinterpret_cast<RtsPersistentNamePair*>(const_cast<void*>(query))->less_10002c90(add(parent, 16));
        child = word(parent, left ? 8u : 12u);
    }
    word(node, 4) = address(parent);
    word(parent, left ? 8u : 12u) = address(node);
    word(node) = 1;
    balance(node, add(this, 4));
    auto* root = pointer(word(this, 12));
    word(root) = 0;
    const auto count = word(this);
    word(this) = count + 1u;
    auto* destination = output;
    word(destination) = address(node);
    return destination;
}

std::uint32_t* __thiscall RtsPersistentIdTree::insert_100028f0(
    std::uint32_t* volatile output, const void* volatile query) {
    auto* pool = persistent_id_pool_10002c20();
    auto* allocator = reinterpret_cast<RtsProfileOpaque*>(add(pool, 0x18));
    auto* node = allocator->allocate_node_100027c0(0x18, 1, rts_profile_node_name_1002b190);
    if (node == nullptr) {
        auto* destination = output;
        word(destination) = address(this) + 4u;
        return destination;
    }
    reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
    auto* pair = query;
    const auto key = word(pair);
    const auto value = word(pair, 4);
    word(node, 16) = key;
    auto child = word(this, 12);
    word(node, 20) = value;
    auto* parent = add(this, 4);
    bool left = true;
    if (child != 0) {
        const auto current_key = static_cast<std::int32_t>(word(pair));
        do {
            const auto node_key = static_cast<std::int32_t>(word(pointer(child), 16));
            parent = pointer(child);
            left = current_key < node_key;
            child = word(parent, left ? 8u : 12u);
        } while (child != 0);
    }
    word(node, 4) = address(parent);
    word(parent, left ? 8u : 12u) = address(node);
    word(node) = 1;
    balance(node, add(this, 4));
    const auto count = word(this);
    auto* root = pointer(word(this, 12));
    word(this) = count + 1u;
    auto* destination = output;
    word(destination) = address(node);
    word(root) = 0;
    return destination;
}
}
