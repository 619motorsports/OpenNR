#include "application_view_session.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FB6A0..005FB6DA.
__declspec(noinline) void __cdecl run_application_views_005fb6a0() {
    set_view_resource_hook_0060e850(0);
    set_view_event_hook_0060e890(reinterpret_cast<std::uint32_t>(&route_application_event_005fb6e0));
    auto* current = *application_view_00f727b0;
    while (current) {
        auto* table = field<const volatile std::uintptr_t*>(current, 0);
        if (reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[0x60 / 4])(current) != 1) break;
        current = *application_view_00f727b0;
    }
    set_view_resource_hook_0060e850(0);
}

// NR2003.exe 005FB6E0..005FB6F4.
__declspec(noinline) void __cdecl route_application_event_005fb6e0(std::uint32_t* event) {
    auto* receiver = *active_view_profile_00f7279c;
    if (!receiver) return;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov event, eax
    }
    auto* table = field<const volatile std::uintptr_t*>(receiver, 0);
    reinterpret_cast<void(__thiscall*)(void*, std::uint32_t*)>(table[0x40 / 4])(receiver, event);
}

// NR2003.exe 0060E850..0060E865.
__declspec(noinline) void __cdecl set_view_resource_hook_0060e850(std::uint32_t hook) {
    if (!get_view_manager_0060ebc0()) return;
    auto* receiver = get_view_manager_0060ebc0();
    __asm {
        mov eax, dword ptr [ebp+8]
        mov hook, eax
    }
    field<std::uint32_t>(receiver, 8) = hook;
}

// NR2003.exe 0060E890..0060E8A5.
__declspec(noinline) void __cdecl set_view_event_hook_0060e890(std::uint32_t hook) {
    if (!get_view_manager_0060ebc0()) return;
    auto* receiver = get_view_manager_0060ebc0();
    __asm {
        mov eax, dword ptr [ebp+8]
        mov hook, eax
    }
    field<std::uint32_t>(receiver, 0xC) = hook;
}

// NR2003.exe 005FBA00..005FBA15.
__declspec(noinline) void __cdecl clear_application_registry_flag_005fba00() {
    if (get_view_registry_00610890()) clear_registry_flag_00611080(get_view_registry_00610890(), nullptr);
}

// NR2003.exe 0060E2A0..0060E2A5.
__declspec(noinline) std::uint8_t __cdecl application_fullscreen_0060e2a0() {
    return *reinterpret_cast<volatile std::uint8_t*>(application_fullscreen_00f72871);
}
}
