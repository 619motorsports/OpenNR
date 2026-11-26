#include "track_graphics_profile.h"
#include "menus/bff_input.h"

namespace {
std::uint32_t set_distance(void* volatile& instance, unsigned method, std::uint32_t bits) {
    auto* const renderer = instance;
    auto* const table = *static_cast<void* const* const volatile*>(renderer);
    using Set = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Set>(table[method / sizeof(void*)])(renderer, bits);
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void* renderer_00f5d8e4;

// Server 005D4E10 and 005D4E40.
std::uint32_t __cdecl set_renderer_shadow_distance_005d4e10(std::uint32_t bits) {
    return set_distance(renderer_00f5d8e4, 0x200, bits);
}

std::uint32_t __cdecl set_renderer_light_distance_005d4e40(std::uint32_t bits) {
    return set_distance(renderer_00f5d8e4, 0x208, bits);
}
}
#else
namespace nr2003::core {
using nr2003::menus::renderer_00f5e874;

// Main 005D5300 and 005D5330.
std::uint32_t __cdecl set_renderer_shadow_distance_005d5300(std::uint32_t bits) {
    return set_distance(renderer_00f5e874, 0x200, bits);
}

std::uint32_t __cdecl set_renderer_light_distance_005d5330(std::uint32_t bits) {
    return set_distance(renderer_00f5e874, 0x208, bits);
}
}
#endif
