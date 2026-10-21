#include "window_services.h"
#include "view_manager_pump.h"
#include <windows.h>

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
using pump_detail::field;

// Main 005D1170..005D1172 is the native constant-one byte predicate.
std::uint8_t __cdecl input_preflight_005d1170() { return 1; }

// Main 005D1180..005D1188.
std::uint8_t __fastcall input_object_ready_005d1180(void* input, void*) {
    return field<std::uint8_t>(input, 0x24) != 0;
}

// Main 005D0FC0..005D0FC8 retains both ordered byte stores.
void __fastcall clear_input_flags_005d0fc0(void* input, void*) {
    field<std::uint8_t>(input, 0x24) = 0;
    field<std::uint8_t>(input, 0x25) = 0;
}

// Main 005D0F20..005D0FA9 captures dimensions before the virtual setup call.
std::uint32_t __fastcall begin_input_object_005d0f20(void* input, void*,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    if (!input_preflight_005d1170()) return 0;
    const auto saved_width = width;
    const auto saved_height = height;
    using Setup = void (__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    auto* table = field<const std::uintptr_t*>(input, 0);
    reinterpret_cast<Setup>(table[0x1C / 4])(input, x, y, saved_width, saved_height);
    field<std::uint8_t>(input, 0x24) = 1;
    field<std::uint8_t>(input, 0x25) = 1;
    if (GetSystemMetrics(0x17) != 0) field<std::uint8_t>(input, 0x26) = 1;
    field<std::int32_t>(input, 4) = saved_width / 2;
    field<std::int32_t>(input, 8) = saved_height / 2;
    field<std::uint32_t>(input, 0xC) = 0;
    field<std::uint32_t>(input, 0x10) = 0;
    if (input_object_ready_005d1180(input, nullptr)) return 1;
    using Cleanup = void (__thiscall*)(void*);
    table = field<const std::uintptr_t*>(input, 0);
    reinterpret_cast<Cleanup>(table[0x10 / 4])(input);
    return 0;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
