#include "ogl_convex_region.h"
#include "../menus/bff_input.h"
#include <intrin.h>

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 005D4460..005D4473. Retain the receiver capture and complete result.
std::uint32_t __cdecl create_renderer_convex_region_005d4460(void**) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto output = homes[0];
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(renderer);
    using Create = std::uint32_t (__fastcall*)(void*, std::uint32_t, std::uint32_t);
    const auto method = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x90u);
    return reinterpret_cast<Create>(method)(renderer, output, output);
}
#pragma runtime_checks("", restore)
}
