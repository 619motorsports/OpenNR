#include "view_manager_pump.h"
#include "view_registry_finalizers.h"
#include "view_object_initialize.h"
#include "../core/application.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00610550..0061059A.
__declspec(noinline) void __cdecl select_view_overlay_00610550(std::uint32_t index) {
    auto guard = *reinterpret_cast<volatile std::uint8_t*>(registry_overlay_ready_007564d0);
    *reinterpret_cast<volatile std::uint32_t*>(registry_overlay_index_00f7287c) = index;
    if (!guard) {
        auto message = *reinterpret_cast<volatile std::uint32_t*>(view_overlay_message_00f72888);
        if (index) message = *reinterpret_cast<volatile std::uint32_t*>(view_overlay_active_message_00f7288c);
        SendMessageA(core::main_window_005f50b0(), 0xD82, 0, static_cast<LPARAM>(message));
    }
    if (*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_guard_007564d1)) {
        get_view_registry_00610890();
        invalidate_primary_registry_00611930();
    }
}

// NR2003.exe 006105A0..006105A9.
__declspec(noinline) void __cdecl defer_view_overlay_006105a0(std::uint32_t index) {
    *reinterpret_cast<volatile std::uint32_t*>(pending_view_overlay_007564d4) = index;
}

// NR2003.exe 006199A0..006199D2.
__declspec(noinline) std::uint32_t __fastcall enter_foreground_view_006199a0(void* view, void*) {
    struct Capture { void* view; std::uint32_t depth; };
    volatile Capture saved;
    saved.view = view;
    saved.depth = field<std::uint32_t>(saved.view, 0x2D) + 1u;
    field<std::uint32_t>(saved.view, 0x2D) = saved.depth;
    select_view_overlay_00610550(1);
    saved.depth = saved.depth - 1u;
    field<std::uint8_t>(saved.view, 0x2B) = 1;
    field<std::uint32_t>(saved.view, 0x2D) = saved.depth;
    get_view_manager_0060ebc0();
    advance_view_draw_0060f6c0();
    return 1;
}

// NR2003.exe 006199E0..00619A06.
__declspec(noinline) std::uint32_t __fastcall leave_foreground_view_006199e0(void* view, void*) {
    struct Capture { void* view; std::uint32_t depth; };
    volatile Capture saved;
    saved.view = view;
    saved.depth = field<std::uint32_t>(saved.view, 0x2D) + 1u;
    field<std::uint32_t>(saved.view, 0x2D) = saved.depth;
    defer_view_overlay_006105a0(0);
    saved.depth = saved.depth - 1u;
    field<std::uint32_t>(saved.view, 0x2D) = saved.depth;
    field<std::uint8_t>(saved.view, 0x2B) = 0;
    return 1;
}
}
