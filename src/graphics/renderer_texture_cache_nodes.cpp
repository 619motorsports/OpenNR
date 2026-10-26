#include "renderer_texture_cache_startup.h"
#include "core/crt_startup.h"

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 005EA980..005EAA0A. Keep the guard reload after the first registration.
__declspec(noinline) void __fastcall dispose_texture_cache_nodes_005ea980(
    void* cache, void*, ResourceNodeBase* node) {
    auto* const captured_node = node;
    if (!captured_node) return;
    auto* fields = static_cast<volatile ResourceNodeBase*>(captured_node);
    auto* left = fields->left;
    if (left) dispose_texture_cache_nodes_005ea980(cache, nullptr, left);
    auto* right = fields->right;
    fields->left = nullptr;
    if (right) dispose_texture_cache_nodes_005ea980(cache, nullptr, right);
    fields->right = nullptr;
    auto& guard = static_cast<volatile std::uint8_t&>(texture_image_cache_guard_00fae600);
    auto value = guard;
    if ((value & 1u) == 0) {
        guard = static_cast<std::uint8_t>(value | 1u);
        register_exit_006c4f40(cleanup_texture_node_allocator_005e49c0);
        value = guard;
        if ((value & 1u) == 0) {
            guard = static_cast<std::uint8_t>(value | 1u);
            register_exit_006c4f40(cleanup_texture_node_allocator_005e49c0);
        }
    }
    _memFree(captured_node);
    auto* count = static_cast<volatile std::uint32_t*>(cache);
    const auto current = *count;
    *count = current - 1u;
}

}
