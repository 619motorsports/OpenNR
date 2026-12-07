#include "renderer_texture_cache.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
#include "renderer_texture_image_lifetime.h"

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
extern const char node_allocation_name_0073373c[];
extern "C" std::int32_t __cdecl server_bgcar_alloc_005cf7f4(void**, std::uint32_t);

// server.exe 005E44A0..005E44C8. The allocator anchor is in Server's zero state.
__declspec(noinline) void* __cdecl texture_node_allocator_005e44a0() {
    auto& guard = static_cast<volatile std::uint8_t&>(
        server_zero_state_00760000[0x00fad665 - 0x00760000]);
    const auto value = guard;
    if ((value & 1u) == 0) {
        guard = static_cast<std::uint8_t>(value | 1u);
        register_exit_006c4a50(cleanup_texture_node_allocator_005e44d0);
    }
    return &server_zero_state_00760000[0x00fad680 - 0x00760000];
}

namespace {
using menus::ResourceNodeBase;
using menus::initialize_node_base_0045b1f0;
constexpr auto get_allocator = texture_node_allocator_005e44a0;
constexpr auto copy_key = copy_texture_cache_key_005e43c0;
constexpr auto key_less = texture_cache_less_005e44f0;
}

// Server 0045BAA0..0045BACA: allocates a texture cache node via server_bgcar_alloc_005cf7f4.
void* __fastcall allocate_texture_node_0045baa0(
    void*, void*, std::uint32_t size, std::int32_t, const char*) {
    void* result = nullptr;
    if (server_bgcar_alloc_005cf7f4(&result, size) == 0) {
        return nullptr;
    }
    return result;
}

// server.exe 005E4140..005E4380.
__declspec(noinline) void* __fastcall texture_cache_insert_005e4140(
#else
namespace nr2003::menus {

namespace {
constexpr auto get_allocator = texture_node_allocator_005e4990;
constexpr auto copy_key = copy_texture_cache_key_005e48b0;
constexpr auto key_less = texture_cache_less_005e49e0;
}

// NR2003.exe 005E4630..005E4870. Keep each native parent and child reload.
__declspec(noinline) void* __fastcall texture_cache_insert_005e4630(
#endif
    void* tree, void*, void*, void*) {
    using Node = volatile ResourceNodeBase;
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* allocator = static_cast<std::uint8_t*>(get_allocator());
#if defined(NR2003_SERVER_FOREGROUND)
    auto* inserted = static_cast<Node*>(allocate_texture_node_0045baa0(
        allocator + 0x114, nullptr, 0x114, 1, node_allocation_name_0073373c));
#else
    auto* pool = reinterpret_cast<ResourceNodeAllocator*>(allocator + 0x114);
    auto* inserted = static_cast<Node*>(pool->allocate_0045baa0(0x114, 1, node_allocation_name_0073473c));
#endif
    auto* sentinel = reinterpret_cast<ResourceNodeBase*>(base + 4);
    if (!inserted) {
        auto* output = homes[0];
        *reinterpret_cast<ResourceNodeBase* volatile*>(output) = sentinel;
        return output;
    }
    initialize_node_base_0045b1f0(const_cast<ResourceNodeBase*>(inserted));
    copy_key(
        reinterpret_cast<std::uint8_t*>(const_cast<ResourceNodeBase*>(inserted)) + 0x10, nullptr, homes[1]);

    auto* root_field = reinterpret_cast<ResourceNodeBase* volatile*>(base + 0xC);
    Node* cursor = *root_field;
    Node* parent = sentinel;
    bool left = true;
    while (cursor) {
        parent = cursor;
        left = static_cast<std::uint8_t>(key_less(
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
