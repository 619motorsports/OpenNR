#include "track_graphics_profile.h"
#include "menus/bff_input.h"

namespace {
template<unsigned Slot, class Result, class... Args>
Result call_renderer_method(void* volatile& instance, Args... args) {
    auto* const renderer = instance;
    auto* const table = *static_cast<void* const* const volatile*>(renderer);
    using Method = Result (__thiscall*)(void*, Args...);
    return reinterpret_cast<Method>(table[Slot / sizeof(void*)])(renderer, args...);
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void* renderer_00f5d8e4;

std::uint8_t __cdecl renderer_uses_pace_shadow_005d4d80() {
    return call_renderer_method<0x1e8, std::uint8_t>(renderer_00f5d8e4);
}

void __cdecl set_renderer_pace_lights_005d4de0(std::uint32_t value) {
    call_renderer_method<0x1fc, void>(renderer_00f5d8e4, value);
}

// Server 005D4E10 and 005D4E40.
std::uint32_t __cdecl set_renderer_shadow_distance_005d4e10(std::uint32_t bits) {
    return call_renderer_method<0x200, std::uint32_t>(renderer_00f5d8e4, bits);
}

std::uint32_t __cdecl set_renderer_light_distance_005d4e40(std::uint32_t bits) {
    return call_renderer_method<0x208, std::uint32_t>(renderer_00f5d8e4, bits);
}
}
#else
namespace nr2003::core {
using nr2003::menus::renderer_00f5e874;

std::uint8_t __cdecl renderer_uses_pace_shadow_005d5270() {
    return call_renderer_method<0x1e8, std::uint8_t>(renderer_00f5e874);
}

void __cdecl set_renderer_pace_lights_005d52d0(std::uint32_t value) {
    call_renderer_method<0x1fc, void>(renderer_00f5e874, value);
}

// Main 005D5300 and 005D5330.
std::uint32_t __cdecl set_renderer_shadow_distance_005d5300(std::uint32_t bits) {
    return call_renderer_method<0x200, std::uint32_t>(renderer_00f5e874, bits);
}

std::uint32_t __cdecl set_renderer_light_distance_005d5330(std::uint32_t bits) {
    return call_renderer_method<0x208, std::uint32_t>(renderer_00f5e874, bits);
}
}
#endif
