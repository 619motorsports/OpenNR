#include "renderer_texture_cache.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// NR2003.exe 005E4630..005E4870. Keep each native parent and child reload.
__declspec(noinline) void* __fastcall texture_cache_insert_005e4630(
    void* tree, void*, void*, void*) {
    using Node = volatile ResourceNodeBase;
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* allocator = static_cast<std::uint8_t*>(texture_node_allocator_005e4990());
    auto* pool = reinterpret_cast<ResourceNodeAllocator*>(allocator + 0x114);
    auto* inserted = static_cast<Node*>(pool->allocate_0045baa0(0x114, 1, node_allocation_name_0073473c));
    auto* sentinel = reinterpret_cast<ResourceNodeBase*>(base + 4);
    if (!inserted) {
        auto* output = homes[0];
        *reinterpret_cast<ResourceNodeBase* volatile*>(output) = sentinel;
        return output;
    }
    initialize_node_base_0045b1f0(const_cast<ResourceNodeBase*>(inserted));
    copy_texture_cache_key_005e48b0(
        reinterpret_cast<std::uint8_t*>(const_cast<ResourceNodeBase*>(inserted)) + 0x10, nullptr, homes[1]);

    auto* root_field = reinterpret_cast<ResourceNodeBase* volatile*>(base + 0xC);
    Node* cursor = *root_field;
    Node* parent = sentinel;
    bool left = true;
    while (cursor) {
        parent = cursor;
        left = static_cast<std::uint8_t>(texture_cache_less_005e49e0(
            homes[1], nullptr, reinterpret_cast<std::uint8_t*>(const_cast<ResourceNodeBase*>(cursor)) + 0x10)) != 0;
        cursor = left ? cursor->left : cursor->right;
    }
    inserted->parent = const_cast<ResourceNodeBase*>(parent);
    if (left) parent->left = const_cast<ResourceNodeBase*>(inserted);
    else parent->right = const_cast<ResourceNodeBase*>(inserted);
    inserted->color = 1;

    auto* parent_link = &inserted->parent;
    Node* active = inserted;
    parent = *parent_link;
    if (parent != sentinel) {
        for (;;) {
            parent = *parent_link;
            if (parent->color != 1) break;
            Node* grandparent = parent->parent;
            Node* left_child = grandparent->left;
            const bool parent_is_left = parent == left_child;
            Node* uncle = parent_is_left ? grandparent->right : left_child;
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
                    active->right = const_cast<ResourceNodeBase*>(next);
                    next = child->left;
                    if (next) next->parent = const_cast<ResourceNodeBase*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<ResourceNodeBase*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<ResourceNodeBase*>(child);
                    else grandparent->right = const_cast<ResourceNodeBase*>(child);
                    child->left = const_cast<ResourceNodeBase*>(active);
                    *parent_link = const_cast<ResourceNodeBase*>(child);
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
                rotated->left = const_cast<ResourceNodeBase*>(next);
                next = child->right;
                if (next) next->parent = const_cast<ResourceNodeBase*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<ResourceNodeBase*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<ResourceNodeBase*>(child);
                else grandparent->right = const_cast<ResourceNodeBase*>(child);
                child->right = const_cast<ResourceNodeBase*>(rotated);
                rotated->parent = const_cast<ResourceNodeBase*>(child);
            } else {
                if (active == parent->left) {
                    active = parent;
                    Node* child = active->left;
                    Node* next = child->right;
                    active->left = const_cast<ResourceNodeBase*>(next);
                    next = child->right;
                    if (next) next->parent = const_cast<ResourceNodeBase*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<ResourceNodeBase*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<ResourceNodeBase*>(child);
                    else grandparent->right = const_cast<ResourceNodeBase*>(child);
                    child->right = const_cast<ResourceNodeBase*>(active);
                    *parent_link = const_cast<ResourceNodeBase*>(child);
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
                rotated->right = const_cast<ResourceNodeBase*>(next);
                next = child->left;
                if (next) next->parent = const_cast<ResourceNodeBase*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<ResourceNodeBase*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<ResourceNodeBase*>(child);
                else grandparent->right = const_cast<ResourceNodeBase*>(child);
                child->left = const_cast<ResourceNodeBase*>(rotated);
                rotated->parent = const_cast<ResourceNodeBase*>(child);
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
    auto* output = homes[0];
    *reinterpret_cast<ResourceNodeBase* volatile*>(output) = const_cast<ResourceNodeBase*>(inserted);
    return output;
}

}
