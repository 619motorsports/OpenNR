#include "ogl_shader_cache.h"
#include <intrin.h>
namespace nr::graphics {
// rend_ogl.dll 100231C0..100233F7, 568 bytes. Reload the public key before each comparison.
#pragma runtime_checks("", off)
#pragma optimize("", off)
__declspec(noinline) void** __fastcall insert_ogl_shader_cache_100231c0(void* tree, void*, void**, const void*) {
    using Node = volatile OglTextureNode;
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* allocator = static_cast<std::uint8_t*>(get_ogl_shader_allocator_100234c0());
    auto* inserted = static_cast<Node*>(allocate_ogl_texture_node_100063e0(
        allocator + 0x34, nullptr, 0x34, 1, ogl_node_label_1006a434));
    auto* sentinel = reinterpret_cast<OglTextureNode*>(base + 4);
    if (!inserted) {
        auto* output = reinterpret_cast<void*>(homes[0]);
        *reinterpret_cast<OglTextureNode* volatile*>(output) = sentinel;
        return reinterpret_cast<void**>(output);
    }
    initialize_ogl_texture_node_10006410(const_cast<OglTextureNode*>(inserted));
    copy_ogl_shader_key_10023490(reinterpret_cast<void*>(reinterpret_cast<Word>(inserted) + 0x10u),
        nullptr, reinterpret_cast<const void*>(homes[1]));
    auto* root_field = reinterpret_cast<OglTextureNode* volatile*>(base + 0xc);
    Node* cursor = *root_field;
    Node* parent = sentinel;
    bool left = true;
    while (cursor) {
        parent = cursor;
        left = static_cast<std::uint8_t>(less_ogl_shader_key_100234f0(
            reinterpret_cast<const void*>(homes[1]), nullptr,
            reinterpret_cast<const void*>(reinterpret_cast<Word>(cursor) + 0x10u))) != 0;
        cursor = left ? cursor->left : cursor->right;
    }
    inserted->parent = const_cast<OglTextureNode*>(parent);
    if (left) parent->left = const_cast<OglTextureNode*>(inserted);
    else parent->right = const_cast<OglTextureNode*>(inserted);
    inserted->color = 1;

    auto* parent_link = &inserted->parent;
    Node* active = inserted;
    parent = *parent_link;
    if (parent != sentinel) {
        for (;;) {
            parent = *parent_link;
            if (parent->color != 1) break;
            Node* grandparent = parent->parent;
            const bool parent_is_left = parent == grandparent->left;
            Node* uncle = parent_is_left ? grandparent->right : grandparent->left;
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
                    active->right = const_cast<OglTextureNode*>(next);
                    next = child->left;
                    if (next) next->parent = const_cast<OglTextureNode*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<OglTextureNode*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                    else grandparent->right = const_cast<OglTextureNode*>(child);
                    child->left = const_cast<OglTextureNode*>(active);
                    *parent_link = const_cast<OglTextureNode*>(child);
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
                rotated->left = const_cast<OglTextureNode*>(next);
                next = child->right;
                if (next) next->parent = const_cast<OglTextureNode*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<OglTextureNode*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                else grandparent->right = const_cast<OglTextureNode*>(child);
                child->right = const_cast<OglTextureNode*>(rotated);
                rotated->parent = const_cast<OglTextureNode*>(child);
            } else {
                if (active == parent->left) {
                    active = parent;
                    Node* child = active->left;
                    Node* next = child->right;
                    active->left = const_cast<OglTextureNode*>(next);
                    next = child->right;
                    if (next) next->parent = const_cast<OglTextureNode*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<OglTextureNode*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                    else grandparent->right = const_cast<OglTextureNode*>(child);
                    child->right = const_cast<OglTextureNode*>(active);
                    *parent_link = const_cast<OglTextureNode*>(child);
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
                rotated->right = const_cast<OglTextureNode*>(next);
                next = child->left;
                if (next) next->parent = const_cast<OglTextureNode*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<OglTextureNode*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                else grandparent->right = const_cast<OglTextureNode*>(child);
                child->left = const_cast<OglTextureNode*>(rotated);
                rotated->parent = const_cast<OglTextureNode*>(child);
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
    auto* output = reinterpret_cast<void*>(homes[0]);
    *reinterpret_cast<OglTextureNode* volatile*>(output) = const_cast<OglTextureNode*>(inserted);
    return reinterpret_cast<void**>(output);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// rend_ogl.dll 100234F0..10023516, 39 bytes. Keep upper return bits and the same-pointer result.
std::uint32_t __fastcall less_ogl_shader_key_100234f0(const void* left, void*, const void* right) {
    const void* const captured_right = right;
    if (left == captured_right)
        return (reinterpret_cast<std::uint32_t>(captured_right) & 0xffffff00u) | 1u;
    const auto compared = compare_ogl_selector_prefix_10059db0(
        static_cast<const char*>(left), static_cast<const char*>(captured_right), 32);
    return (static_cast<std::uint32_t>(compared) & 0xffffff00u) |
        static_cast<std::uint32_t>(compared < 0);
}
// rend_ogl.dll 10023490..100234B0, 33 bytes. Read the payload after the text copy.
void* __fastcall copy_ogl_shader_key_10023490(void* destination, void*, const void* source) {
    const void* const captured_source = source;
    ogl_strncpy_10059c00(static_cast<char*>(destination), static_cast<const char*>(captured_source), 32);
    const auto payload = *reinterpret_cast<const volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(captured_source) + 0x20u);
    *reinterpret_cast<volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(destination) + 0x20u) = payload;
    return destination;
}
}
