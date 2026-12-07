#include "renderer_texture_cache_startup.h"

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using menus::ResourceNodeBase;
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
namespace {
constexpr auto dispose_nodes = dispose_texture_cache_nodes_005ea490;
constexpr auto register_exit = register_exit_006c4a50;
constexpr auto cleanup_allocator = cleanup_texture_node_allocator_005e44d0;
auto& allocator_guard = texture_image_cache_guard_00fad660;
}
#else
#include "core/crt_startup.h"
namespace nr2003::menus {
namespace {
constexpr auto dispose_nodes = dispose_texture_cache_nodes_005ea980;
constexpr auto register_exit = nr2003::core::register_exit_006c4f40;
constexpr auto cleanup_allocator = cleanup_texture_node_allocator_005e49c0;
constexpr auto& allocator_guard = texture_image_cache_guard_00fae600;
}
#endif

// Main 005EA980 / Server 005EA490. Reload the guard after registration.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __fastcall dispose_texture_cache_nodes_005ea490(
#else
__declspec(noinline) void __fastcall dispose_texture_cache_nodes_005ea980(
#endif
    void* cache, void*, ResourceNodeBase* node) {
    auto* const captured_node = node;
    if (!captured_node) return;
    auto* fields = static_cast<volatile ResourceNodeBase*>(captured_node);
    auto* left = fields->left;
    if (left) dispose_nodes(cache, nullptr, left);
    auto* right = fields->right;
    fields->left = nullptr;
    if (right) dispose_nodes(cache, nullptr, right);
    fields->right = nullptr;
    auto& guard = static_cast<volatile std::uint8_t&>(allocator_guard);
    auto value = guard;
    if ((value & 1u) == 0) {
        guard = static_cast<std::uint8_t>(value | 1u);
        register_exit(cleanup_allocator);
        value = guard;
        if ((value & 1u) == 0) {
            guard = static_cast<std::uint8_t>(value | 1u);
            register_exit(cleanup_allocator);
        }
    }
    _memFree(captured_node);
    auto* count = static_cast<volatile std::uint32_t*>(cache);
    const auto current = *count;
    *count = current - 1u;
}

}
