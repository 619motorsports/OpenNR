#include "ogl_material_factory.h"
#include <cstring>
#include <intrin.h>
namespace nr::graphics {
// rend_ogl.dll 1002E460..1002E4BC. Reload original homes after each comparison.
#pragma runtime_checks("", off)
#pragma optimize("", off)
void** __fastcall find_ogl_material_cache_1002e460(void* tree, void*, void**, const void*) {
    using Word = std::uint32_t;
    const auto* const homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto base = reinterpret_cast<Word>(tree);
    auto node = *reinterpret_cast<const volatile Word*>(base + 12u);
    Word candidate = 0;
    while (node != 0) {
        const auto key = homes[1];
        const auto compared = less_ogl_materials_10028c70(reinterpret_cast<const void*>(node + 16u),
            nullptr, reinterpret_cast<const void*>(key));
        if (static_cast<std::uint8_t>(compared) != 0) {
            node = *reinterpret_cast<const volatile Word*>(node + 12u);
        } else {
            candidate = node;
            node = *reinterpret_cast<const volatile Word*>(node + 8u);
        }
    }
    Word selected = base + 4u;
    if (candidate != 0) {
        const auto key = homes[1];
        const auto compared = less_ogl_materials_10028c70(reinterpret_cast<const void*>(key),
            nullptr, reinterpret_cast<const void*>(candidate + 16u));
        if (static_cast<std::uint8_t>(compared) == 0)
            selected = candidate;
    }
    auto* const output = reinterpret_cast<Word*>(homes[0]);
    *reinterpret_cast<volatile Word*>(output) = selected;
    return reinterpret_cast<void**>(output);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// rend_ogl.dll 1002E4C0..1002E703.
__declspec(noinline) void** __fastcall insert_ogl_material_cache_1002e4c0(void* tree, void*, void**, const void*) {
    using Node = volatile OglTextureNode;
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* allocator = static_cast<std::uint8_t*>(get_ogl_material_allocator_1002e7a0());
    auto* inserted = static_cast<Node*>(allocate_ogl_texture_node_100063e0(
        allocator + 0x18, nullptr, 0x18, 1, ogl_node_label_1006a434));
    auto* sentinel = reinterpret_cast<OglTextureNode*>(base + 4);
    if (!inserted) {
        auto* output = reinterpret_cast<void*>(homes[0]);
        *reinterpret_cast<OglTextureNode* volatile*>(output) = sentinel;
        return reinterpret_cast<void**>(output);
    }
    initialize_ogl_texture_node_10006410(const_cast<OglTextureNode*>(inserted));
    const auto key_address = homes[1];
    auto* root_field = reinterpret_cast<OglTextureNode* volatile*>(base + 0xc);
    Node* cursor = *root_field;
    const bool had_root = cursor != nullptr;
    const auto* key = reinterpret_cast<const volatile Word*>(key_address);
    const auto first = key[0];
    const auto second = key[1];
    auto* copied_key = reinterpret_cast<volatile Word*>(reinterpret_cast<Word>(inserted) + 0x10);
    copied_key[0] = first;
    copied_key[1] = second;
    Node* parent = sentinel;
    bool left = true;
    while (cursor) {
        parent = cursor;
        const_cast<volatile Word*>(homes)[1] = reinterpret_cast<Word>(cursor);
        left = static_cast<std::uint8_t>(less_ogl_materials_10028c70(
            reinterpret_cast<const void*>(key_address), nullptr,
            const_cast<OglTextureKey*>(&cursor->record.key))) != 0;
        cursor = left ? cursor->left : cursor->right;
    }
    if (had_root) parent = reinterpret_cast<Node*>(homes[1]);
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
#pragma runtime_checks("", restore)
// rend_ogl.dll 10028B70..10028C6D.
std::uint32_t __fastcall equal_ogl_materials_10028b70(const void* lhs_ptr, void*, const void* rhs_ptr) {
    const auto* lhs = *static_cast<const std::uint8_t* const*>(lhs_ptr);
    const auto* rhs = *static_cast<const std::uint8_t* const*>(rhs_ptr);
    if (((*reinterpret_cast<const std::uint32_t*>(lhs + 0x20) ^
          *reinterpret_cast<const std::uint32_t*>(rhs + 0x20)) & 0xffffffdfu) != 0) {
        return 0;
    }
    if (*reinterpret_cast<const std::uint32_t*>(lhs + 0xe8) !=
        *reinterpret_cast<const std::uint32_t*>(rhs + 0xe8)) {
        return 0;
    }
    if (*reinterpret_cast<const float*>(lhs + 0xe0) !=
        *reinterpret_cast<const float*>(rhs + 0xe0)) {
        return 0;
    }
    if (*reinterpret_cast<const float*>(lhs + 0xe4) !=
        *reinterpret_cast<const float*>(rhs + 0xe4)) {
        return 0;
    }
    if (*reinterpret_cast<const std::uint32_t*>(lhs + 0xec) !=
        *reinterpret_cast<const std::uint32_t*>(rhs + 0xec)) {
        return 0;
    }
    if (std::memcmp(lhs + 0xb0, rhs + 0xb0, 16) != 0) return 0;
    if (std::memcmp(lhs + 0xc0, rhs + 0xc0, 16) != 0) return 0;
    if (std::memcmp(lhs + 0xd0, rhs + 0xd0, 16) != 0) return 0;
    if (*reinterpret_cast<const std::uint32_t*>(lhs + 0xf0) !=
        *reinterpret_cast<const std::uint32_t*>(rhs + 0xf0)) {
        return 0;
    }
    if (*reinterpret_cast<const float*>(lhs + 0xf4) !=
        *reinterpret_cast<const float*>(rhs + 0xf4)) {
        return 0;
    }
    if (*reinterpret_cast<const float*>(lhs + 0xf8) !=
        *reinterpret_cast<const float*>(rhs + 0xf8)) {
        return 0;
    }
    return 1;
}

// rend_ogl.dll 10028C70..10028E67.
std::uint32_t __fastcall less_ogl_materials_10028c70(const void* lhs_ptr, void*, const void* rhs_ptr) {
    const auto* lhs = *static_cast<const std::uint8_t* const*>(lhs_ptr);
    const auto* rhs = *static_cast<const std::uint8_t* const*>(rhs_ptr);
    const auto cmp_i32 = [&](std::size_t off) -> int {
        const auto a = *reinterpret_cast<const std::int32_t*>(lhs + off);
        const auto b = *reinterpret_cast<const std::int32_t*>(rhs + off);
        return (a < b) ? -1 : (a > b ? 1 : 0);
    };
    const auto cmp_f32 = [&](std::size_t off) -> int {
        const auto a = *reinterpret_cast<const float*>(lhs + off);
        const auto b = *reinterpret_cast<const float*>(rhs + off);
        return (a < b) ? -1 : (a > b ? 1 : 0);
    };
    int c;
    if ((c = cmp_i32(0x20)) != 0) return c < 0 ? 1u : 0u;
    if ((c = cmp_f32(0xe0)) != 0) return c < 0 ? 1u : 0u;
    if ((c = cmp_f32(0xe4)) != 0) return c < 0 ? 1u : 0u;
    if ((c = cmp_i32(0xec)) != 0) return c < 0 ? 1u : 0u;
    if ((c = cmp_i32(0xe8)) != 0) return c < 0 ? 1u : 0u;
    if ((c = cmp_i32(0xf0)) != 0) return c < 0 ? 1u : 0u;
    if ((c = cmp_f32(0xf4)) != 0) return c < 0 ? 1u : 0u;
    if ((c = cmp_f32(0xf8)) != 0) return c < 0 ? 1u : 0u;
    if ((c = std::memcmp(lhs + 0xb0, rhs + 0xb0, 16)) != 0) return c < 0 ? 1u : 0u;
    if ((c = std::memcmp(lhs + 0xc0, rhs + 0xc0, 16)) != 0) return c < 0 ? 1u : 0u;
    return std::memcmp(lhs + 0xd0, rhs + 0xd0, 16) < 0 ? 1u : 0u;
}
}
