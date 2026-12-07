#include "renderer_texture_cache_startup.h"

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using menus::ResourceTree;
namespace { constexpr auto& cache_state = texture_cache_state_00f6d4d8; }
#else
namespace nr2003::menus {
namespace { constexpr auto& cache_state = texture_cache_state_00f6e468; }
#endif

#pragma runtime_checks("", off)
#pragma optimize("gs", on)
// Main 005E90D0 / Server 005E8BE0. Publish the sentinel link first.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __cdecl initialize_texture_cache_005e8be0() {
#else
__declspec(noinline) void __cdecl initialize_texture_cache_005e90d0() {
#endif
    auto& state = static_cast<volatile ResourceTree&>(cache_state);
    state.sentinel.parent = &cache_state.sentinel;
    state.count = 0;
    state.sentinel.color = 0;
    state.sentinel.left = nullptr;
    state.sentinel.right = nullptr;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
