#include "renderer_texture_cache_startup.h"
#include "core/crt_startup.h"

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 005E9110..005E919B. Capture the sentinel before publishing the guard.
__declspec(noinline) void __cdecl dispose_texture_cache_005e9110() {
    auto& dispose_guard = static_cast<volatile std::uint8_t&>(texture_cache_dispose_guard_00f6e47c);
    const auto guard = dispose_guard;
    if ((guard & 1u) != 0) return;
    auto& state = static_cast<volatile ResourceTree&>(texture_cache_state_00f6e468);
    auto* const captured_head = state.sentinel.left;
    dispose_guard = static_cast<std::uint8_t>(guard | 1u);
    if (captured_head) {
        auto* fields = static_cast<volatile ResourceNodeBase*>(captured_head);
        auto* left = fields->left;
        if (left) dispose_texture_cache_nodes_005ea980(&texture_cache_state_00f6e468, nullptr, left);
        auto* right = fields->right;
        fields->left = nullptr;
        if (right) dispose_texture_cache_nodes_005ea980(&texture_cache_state_00f6e468, nullptr, right);
        fields->right = nullptr;
        texture_node_allocator_005e4990();
        auto& image_guard = static_cast<volatile std::uint8_t&>(texture_image_cache_guard_00fae600);
        const auto image_value = image_guard;
        if ((image_value & 1u) == 0) {
            image_guard = static_cast<std::uint8_t>(image_value | 1u);
            register_exit_006c4f40(cleanup_texture_node_allocator_005e49c0);
        }
        _memFree(captured_head);
    }
    state.sentinel.left = nullptr;
    state.count = 0;
}

}
