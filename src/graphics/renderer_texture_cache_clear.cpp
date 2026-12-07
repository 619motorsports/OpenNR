#include "renderer_texture_cache_startup.h"

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using menus::ResourceTree;
using menus::ResourceNodeBase;
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
namespace {
constexpr auto& cache_state = texture_cache_state_00f6d4d8;
auto& cache_guard = server_zero_state_00760000[0x00f6d4ec - 0x00760000];
constexpr auto dispose_nodes = dispose_texture_cache_nodes_005ea490;
constexpr auto get_allocator = texture_node_allocator_005e44a0;
constexpr auto register_exit = register_exit_006c4a50;
constexpr auto cleanup_allocator = cleanup_texture_node_allocator_005e44d0;
auto& allocator_guard = texture_image_cache_guard_00fad660;
}
#else
#include "core/crt_startup.h"
namespace nr2003::menus {
namespace {
constexpr auto& cache_state = texture_cache_state_00f6e468;
constexpr auto& cache_guard = texture_cache_dispose_guard_00f6e47c;
constexpr auto dispose_nodes = dispose_texture_cache_nodes_005ea980;
constexpr auto get_allocator = texture_node_allocator_005e4990;
constexpr auto register_exit = nr2003::core::register_exit_006c4f40;
constexpr auto cleanup_allocator = cleanup_texture_node_allocator_005e49c0;
constexpr auto& allocator_guard = texture_image_cache_guard_00fae600;
}
#endif

// Main 005E9110 / Server 005E8C20. Capture the root before publishing the guard.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __cdecl dispose_texture_cache_005e8c20() {
#else
__declspec(noinline) void __cdecl dispose_texture_cache_005e9110() {
#endif
    auto& dispose_guard = static_cast<volatile std::uint8_t&>(cache_guard);
    const auto guard = dispose_guard;
    if ((guard & 1u) != 0) return;
    auto& state = static_cast<volatile ResourceTree&>(cache_state);
    auto* const captured_head = state.sentinel.left;
    dispose_guard = static_cast<std::uint8_t>(guard | 1u);
    if (captured_head) {
        auto* fields = static_cast<volatile ResourceNodeBase*>(captured_head);
        auto* left = fields->left;
        if (left) dispose_nodes(&cache_state, nullptr, left);
        auto* right = fields->right;
        fields->left = nullptr;
        if (right) dispose_nodes(&cache_state, nullptr, right);
        fields->right = nullptr;
        get_allocator();
        auto& image_guard = static_cast<volatile std::uint8_t&>(allocator_guard);
        const auto image_value = image_guard;
        if ((image_value & 1u) == 0) {
            image_guard = static_cast<std::uint8_t>(image_value | 1u);
            register_exit(cleanup_allocator);
        }
        _memFree(captured_head);
    }
    state.sentinel.left = nullptr;
    state.count = 0;
}

}
