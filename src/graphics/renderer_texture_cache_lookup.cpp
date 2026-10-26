#include "renderer_texture_cache.h"
#include "core/crt_strings.h"
#include <intrin.h>

using nr2003::core::compare_n_006c4fe0;

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// NR2003.exe 005E45A0..005E45AB. See docs/graphics.md.
__declspec(noinline) void* __fastcall texture_cache_end_005e45a0(void* tree, void*, void*) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* output = *homes;
    *static_cast<void* volatile*>(output) = static_cast<std::uint8_t*>(tree) + 4;
    return output;
}

// NR2003.exe 005E45B0..005E4625. Keep the late output home.
__declspec(noinline) void* __fastcall texture_cache_find_005e45b0(void* tree, void*, void*, const char*) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<std::uint8_t*>(tree);
    std::uint8_t* candidate = nullptr;
    auto* node = *reinterpret_cast<std::uint8_t* volatile*>(base + 0x0c);
    if (node) {
        const auto* query = static_cast<const char*>(homes[1]);
        do {
            auto* name = reinterpret_cast<const char*>(node + 0x10);
            if (name == query || compare_n_006c4fe0(name, query, 0x100) < 0) {
                node = *reinterpret_cast<std::uint8_t* volatile*>(node + 0x0c);
            } else {
                candidate = node;
                node = *reinterpret_cast<std::uint8_t* volatile*>(node + 8);
            }
        } while (node);
        if (candidate) {
            auto* name = reinterpret_cast<const char*>(candidate + 0x10);
            if (query != name && compare_n_006c4fe0(query, name, 0x100) >= 0) {
                auto* output = homes[0];
                *static_cast<void* volatile*>(output) = candidate;
                return output;
            }
        }
    }
    auto* output = homes[0];
    *static_cast<void* volatile*>(output) = base + 4;
    return output;
}

}
