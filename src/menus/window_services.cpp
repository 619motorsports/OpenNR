#include "window_services.h"
#include "resource_manager.h"
#include "view_manager_pump.h"
#include "view_registry_finalizers.h"
#include "view_registry_dispose.h"
#include "view_object_initialize.h"
#include "core/application.h"
#include "network/session_queues.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
using pump_detail::field;

// Main 00612AC0..00612ACB returns a fully normalized word.
std::uint32_t __cdecl begin_resource_manager_00612ac0() {
    return resource_manager_00611db0() != nullptr;
}

// Main 006197D0..0061982C. The fifth incoming word is unused but callee-cleaned.
std::uint32_t __fastcall begin_foreground_input_006197d0(void* input, void*,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, std::uint32_t) {
    if (begin_input_object_005d0f20(input, nullptr, x, y, width, height) != 1) return 0;
    network::ring_init_005cff00(foreground_input_ring_00f75154, 0x200, 0x14, foreground_input_storage_00f72940);
    select_view_overlay_00610550(0);
    field<std::uint8_t>(input, 0x2B) = 0;
    activate_input_object_00619940(input, nullptr);
    return 1;
}

// Main 00619940..00619960 restores the captured depth after callbacks.
std::uint32_t __fastcall activate_input_object_00619940(void* input, void*) {
    const auto depth = field<std::uint32_t>(input, 0x2D);
    field<std::uint32_t>(input, 0x2D) = depth + 1u;
    clear_view_overlay_00610490();
    field<std::uint32_t>(input, 0x2D) = depth;
    field<std::uint8_t>(input, 0x2C) = 1;
    return 1;
}

// Main 00610490..006104C9 clears the guard after the window callback.
void __cdecl clear_view_overlay_00610490() {
    if (*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_guard_007564d1)) {
        if (!*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_ready_007564d0)) {
            SendMessageA(core::main_window_005f50b0(), 0xD81, 0, 0);
        }
        *reinterpret_cast<volatile std::uint8_t*>(registry_overlay_guard_007564d1) = 0;
    }
    get_view_registry_00610890();
    invalidate_primary_registry_00611930();
}

// Main 0061A5D0..0061A601 ignores both ring initializer results.
std::uint32_t __cdecl begin_view_event_rings_0061a5d0() {
    network::ring_init_005cff00(view_input_ring_00f77c20, 0x220, 0x14, view_input_storage_00f751a0);
    network::ring_init_005cff00(view_tick_ring_00f77c34, 0x40, 0x14, view_tick_storage_00f77c48);
    return 1;
}

// Main 0061A610 is a genuine one-byte RET.
void __cdecl end_view_event_rings_0061a610() {}

// Main 00619830..00619834 is a real forwarding entry.
void __fastcall end_foreground_input_00619830(void* input, void* reserved) {
    clear_input_flags_005d0fc0(input, reserved);
}

// Main 00611980..00611984 is a real forwarding entry.
void __cdecl end_primary_registry_00611980() {
    cleanup_primary_registry_00610a40();
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
