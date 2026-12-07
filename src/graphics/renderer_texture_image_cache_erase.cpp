#include "renderer_texture_image_lifetime.h"
#include <intrin.h>
#if !defined(NR2003_SERVER_FOREGROUND)
#include "core/crt_startup.h"
#endif
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
std::uint8_t& texture_image_cache_guard_00fad660 = server_zero_state_00760000[0x00fad660 - 0x00760000];

// server.exe 005E44D0 is a bare RET.
__declspec(noinline) void __cdecl cleanup_texture_node_allocator_005e44d0() {}

// server.exe 005EA3D0..005EA482.
__declspec(noinline) void* __fastcall texture_image_cache_erase_005ea3d0(
    void* tree, void*, void* output, menus::ResourceNodeBase* selected) {
    using menus::ResourceTree;
    auto& guard = static_cast<volatile std::uint8_t&>(texture_image_cache_guard_00fad660);
    constexpr auto register_exit = register_exit_006c4a50;
    constexpr auto cleanup = cleanup_texture_node_allocator_005e44d0;
#else
namespace nr2003::menus {

// NR2003.exe 005EA8C0..005EA972.
__declspec(noinline) void* __fastcall texture_image_cache_erase_005ea8c0(
    void* tree, void*, void* output, ResourceNodeBase* selected) {
    auto& guard = static_cast<volatile std::uint8_t&>(texture_image_cache_guard_00fae600);
    constexpr auto register_exit = core::register_exit_006c4f40;
    constexpr auto cleanup = cleanup_texture_node_allocator_005e49c0;
#endif
    auto* cache = static_cast<ResourceTree*>(tree);
    auto& count = static_cast<volatile ResourceTree*>(cache)->count;
    if (count == 0) {
        *static_cast<menus::ResourceNodeBase* volatile*>(output) = &cache->sentinel;
        return output;
    }

    auto* successor = selected->right;
    if (successor) {
        // Server 004712B0 and Main 004712E0 follow the same left links.
        while (auto* left = successor->left) successor = left;
    } else {
        auto* child = selected;
        auto* parent = child->parent;
        while (child == parent->right) {
            child = parent;
            parent = parent->parent;
        }
        successor = parent;
    }

    count = count - 1u;
    // Both images' import thunks resolve to the recovered RTS Remove provider.
    cache->sentinel.remove_10012af0(selected);
    auto* detached = static_cast<volatile menus::ResourceNodeBase*>(selected);
    detached->left = nullptr;
    detached->right = nullptr;
    detached->parent = nullptr;

    const auto first = guard;
    if ((first & 1u) == 0) {
        guard = first | 1u;
        register_exit(cleanup);
        const auto second = guard;
        if ((second & 1u) == 0) {
            guard = second | 1u;
            register_exit(cleanup);
        }
    }
    _memFree(selected);

    // _memFree can invoke hooks; native reloads the original stack argument afterward.
    auto* output_home = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* result = *output_home;
    *static_cast<menus::ResourceNodeBase* volatile*>(result) = successor;
    return result;
}
#pragma runtime_checks("", restore)

}
