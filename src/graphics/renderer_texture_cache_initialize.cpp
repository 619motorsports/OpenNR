#include "renderer_texture_cache_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

#pragma runtime_checks("", off)
#pragma optimize("gs", on)
// Main 005E90D0..005E90F0. Keep the sentinel link before the four zero stores.
__declspec(noinline) void __cdecl initialize_texture_cache_005e90d0() {
    auto& state = static_cast<volatile ResourceTree&>(texture_cache_state_00f6e468);
    state.sentinel.parent = &texture_cache_state_00f6e468.sentinel;
    state.count = 0;
    state.sentinel.color = 0;
    state.sentinel.left = nullptr;
    state.sentinel.right = nullptr;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
