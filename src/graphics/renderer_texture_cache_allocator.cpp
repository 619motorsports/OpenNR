#include "renderer_texture_cache.h"
#include "core/crt_startup.h"

using nr2003::core::register_exit_006c4f40;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 005E4990..005E49B8. Registration failure does not change the returned anchor.
__declspec(noinline) void* __cdecl texture_node_allocator_005e4990() {
    auto& guard = static_cast<volatile std::uint8_t&>(texture_node_allocator_guard_00fae605);
    const auto value = guard;
    if ((value & 1u) == 0) {
        guard = static_cast<std::uint8_t>(value | 1u);
        register_exit_006c4f40(cleanup_texture_node_allocator_005e49c0);
    }
    return &texture_node_allocator_anchor_00fae620;
}

#pragma runtime_checks("", off)
#pragma optimize("gs", on)
// Main 005E49C0 is the complete one-byte empty cleanup callback.
__declspec(noinline) void __cdecl cleanup_texture_node_allocator_005e49c0() {}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
