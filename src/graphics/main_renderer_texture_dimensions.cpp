#include "ogl_texture_dimensions.h"
#include "../menus/bff_input.h"
#include <intrin.h>

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 005D5160..005D5178. Height precedes the receiver and width reads.
std::uint32_t __cdecl set_renderer_texture_dimensions_005d5160(std::uint32_t, std::uint32_t) {
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto height = homes[1];
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto width = homes[0];
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(renderer);
    using Set = std::uint32_t (__fastcall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    const auto method = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x1c8u);
    return reinterpret_cast<Set>(method)(renderer, width, width, height);
}

// Main 005D5180..005D5193. Retain the complete virtual result.
std::uint32_t __cdecl set_renderer_texture_quantum_005d5180(std::uint32_t) {
    auto* const renderer = *reinterpret_cast<void* volatile*>(&renderer_00f5e874);
    const auto* const homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto requested = homes[0];
    const auto table = *reinterpret_cast<const volatile std::uint32_t*>(renderer);
    using Set = std::uint32_t (__fastcall*)(void*, std::uint32_t, std::uint32_t);
    const auto method = *reinterpret_cast<const volatile std::uint32_t*>(table + 0x1ccu);
    return reinterpret_cast<Set>(method)(renderer, requested, requested);
}
#pragma runtime_checks("", restore)
}
