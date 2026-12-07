#include "../platform/msvc_alias.h"
#include "renderer_texture_descriptor.h"
#include "renderer_texture_cache_startup.h"
#include "renderer_texture_cache.h"
#include "core/crt_startup.h"
#include "renderer_texture_image_lifetime.h"

// === src/graphics/renderer_texture_access.cpp ===
namespace nr2003::menus {

const char texture_descriptor_name_text[] = "TextureDescriptor";

// NR2003.exe 0x005e4360. See docs/graphics.md.
const char* __fastcall texture_descriptor_name_005e4360(void*) {
    return texture_descriptor_name_text;
}

}

// === src/graphics/renderer_texture_cache_data.cpp ===
namespace nr2003::menus {

NR_ASSERT_LAYOUT_32((offsetof(ResourceTree, sentinel) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(ResourceNodeBase, parent) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(ResourceNodeBase, left) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(ResourceNodeBase, right) == 12), "");

}

// === src/graphics/renderer_texture_cache_allocator.cpp ===
using nr2003::core::register_exit_006c4f40;

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/graphics/renderer_texture_image_cache_end.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// NR2003.exe 005EA8B0..005EA8BB.
__declspec(noinline) void* __fastcall texture_image_cache_end_005ea8b0(void* tree, void*, void* output) {
    *static_cast<ResourceNodeBase**>(output) = &static_cast<ResourceTree*>(tree)->sentinel;
    return output;
}

}
