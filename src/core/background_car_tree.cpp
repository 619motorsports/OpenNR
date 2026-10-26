#include "svcar_descriptor.h"
#include "background_state_tree_lifecycle.h"
#include "menus/resource_manager.h"

namespace nr2003::core {
// Main 0059CF40..0059D155, 534 bytes. Keep public argument reads after the genuine allocation calls.
__declspec(noinline) std::uint32_t* __fastcall insert_background_car_tree_0059cf40(
    void* tree, void*, std::uint32_t* volatile output_home, const std::uint32_t* volatile key_home) {
    using Node = volatile menus::ResourceNodeBase;
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* allocator = static_cast<std::uint8_t*>(background_tree_pool_0059d450());
    auto* inserted = static_cast<Node*>(reinterpret_cast<menus::ResourceNodeAllocator*>(allocator + 0x14)->allocate_0045baa0(
        0x14, 1, menus::node_allocation_name_0073473c));
    auto* sentinel = reinterpret_cast<menus::ResourceNodeBase*>(base + 4);
    if (!inserted) {
        auto* output = output_home;
        *reinterpret_cast<menus::ResourceNodeBase* volatile*>(output) = sentinel;
        return output;
    }
    menus::initialize_node_base_0045b1f0(const_cast<menus::ResourceNodeBase*>(inserted));
    const auto* key = key_home;
    const auto first_key = *reinterpret_cast<const volatile std::uint32_t*>(key);
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uint8_t*>(const_cast<menus::ResourceNodeBase*>(inserted)) + 16) = first_key;

    auto* root_field = reinterpret_cast<menus::ResourceNodeBase* volatile*>(base + 0xC);
    Node* cursor = *root_field;
    Node* parent = sentinel;
    bool left = true;
    if (cursor) {
        const auto search_key = *reinterpret_cast<const volatile std::uint32_t*>(key);
        do {
            const auto current_key = *reinterpret_cast<const volatile std::uint32_t*>(
                reinterpret_cast<const volatile std::uint8_t*>(cursor) + 16);
            parent = cursor;
            left = search_key < current_key;
            cursor = left ? cursor->left : cursor->right;
        } while (cursor);
    }
    inserted->parent = const_cast<menus::ResourceNodeBase*>(parent);
    if (left) parent->left = const_cast<menus::ResourceNodeBase*>(inserted);
    else parent->right = const_cast<menus::ResourceNodeBase*>(inserted);
    inserted->color = 1;

    auto* parent_link = &inserted->parent;
    Node* active = inserted;
    parent = *parent_link;
    if (parent != sentinel) {
        for (;;) {
            parent = *parent_link;
            if (parent->color != 1) break;
            Node* grandparent = parent->parent;
            Node* uncle = grandparent->left;
            const bool parent_is_left = parent == uncle;
            if (parent_is_left) uncle = grandparent->right;
            if (uncle && uncle->color == 1) {
                parent->color = 0;
                uncle->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                active = parent->parent;
            } else if (parent_is_left) {
                if (active == parent->right) {
                    active = parent;
                    Node* child = active->right;
                    Node* next = child->left;
                    active->right = const_cast<menus::ResourceNodeBase*>(next);
                    next = child->left;
                    if (next) next->parent = const_cast<menus::ResourceNodeBase*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<menus::ResourceNodeBase*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<menus::ResourceNodeBase*>(child);
                    else grandparent->right = const_cast<menus::ResourceNodeBase*>(child);
                    child->left = const_cast<menus::ResourceNodeBase*>(active);
                    *parent_link = const_cast<menus::ResourceNodeBase*>(child);
                }
                parent = *parent_link;
                parent->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                Node* rotated = parent->parent;
                Node* child = rotated->left;
                Node* next = child->right;
                rotated->left = const_cast<menus::ResourceNodeBase*>(next);
                next = child->right;
                if (next) next->parent = const_cast<menus::ResourceNodeBase*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<menus::ResourceNodeBase*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<menus::ResourceNodeBase*>(child);
                else grandparent->right = const_cast<menus::ResourceNodeBase*>(child);
                child->right = const_cast<menus::ResourceNodeBase*>(rotated);
                rotated->parent = const_cast<menus::ResourceNodeBase*>(child);
            } else {
                if (active == parent->left) {
                    active = parent;
                    Node* child = active->left;
                    Node* next = child->right;
                    active->left = const_cast<menus::ResourceNodeBase*>(next);
                    next = child->right;
                    if (next) next->parent = const_cast<menus::ResourceNodeBase*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<menus::ResourceNodeBase*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<menus::ResourceNodeBase*>(child);
                    else grandparent->right = const_cast<menus::ResourceNodeBase*>(child);
                    child->right = const_cast<menus::ResourceNodeBase*>(active);
                    *parent_link = const_cast<menus::ResourceNodeBase*>(child);
                }
                parent = *parent_link;
                parent->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                Node* rotated = parent->parent;
                Node* child = rotated->right;
                Node* next = child->left;
                rotated->right = const_cast<menus::ResourceNodeBase*>(next);
                next = child->left;
                if (next) next->parent = const_cast<menus::ResourceNodeBase*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<menus::ResourceNodeBase*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<menus::ResourceNodeBase*>(child);
                else grandparent->right = const_cast<menus::ResourceNodeBase*>(child);
                child->left = const_cast<menus::ResourceNodeBase*>(rotated);
                rotated->parent = const_cast<menus::ResourceNodeBase*>(child);
            }
            parent = active->parent;
            parent_link = &active->parent;
            if (parent == sentinel) break;
        }
    }
    Node* root = *root_field;
    root->color = 0;
    auto* count = reinterpret_cast<volatile std::uint32_t*>(base);
    const auto next_count = *count + 1u;
    *count = next_count;
    auto* output = output_home;
    *reinterpret_cast<menus::ResourceNodeBase* volatile*>(output) = const_cast<menus::ResourceNodeBase*>(inserted);
    return output;
}

}
