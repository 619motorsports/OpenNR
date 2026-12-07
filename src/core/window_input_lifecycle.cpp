#include "../platform/ptr32.h"
#include "window_input_startup.h"
#include <intrin.h>

namespace nr2003::core {
// Main 0060E2B0.
__declspec(noinline) void __cdecl begin_0060e2b0(std::uint8_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* incoming = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto option = static_cast<std::uint8_t>(incoming[0]);
    const auto icon = incoming[3];
    const auto active_cursor = incoming[2];
    window_input_byte(registry_overlay_ready_007564d0) = option;
    const auto idle_cursor = incoming[1];
    window_input_byte(input_start_flag_00f72870) = 0;
    window_input_word(pending_view_overlay_007564d4) = UINT32_MAX;
    configure_window_input_0060e300(idle_cursor, active_cursor, icon);
    window_input_word(input_outer_previous_00f72818) = static_cast<std::uint32_t>(
        SetWindowLongA(main_window_005f50b0(), GWL_WNDPROC, static_cast<LONG>(nr::platform::ptr_to_u32(input_outer_callback_0060fe10))));
    begin_keyboard_input_005cff90();
}

// Main 0060E300.
__declspec(noinline) void __cdecl configure_window_input_0060e300(std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* incoming = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    POINT point;
    auto& position = static_cast<volatile POINT&>(point);
    position.y = 240;
    window_input_word(registry_overlay_height_00f72878) = 240;
    position.x = 320;
    window_input_word(registry_overlay_width_00f72874) = 320;
    ClientToScreen(main_window_005f50b0(), &point);
    const auto y = position.y;
    const auto x = position.x;
    SetCursorPos(x, y);

    const auto idle = MAKEINTRESOURCEA(incoming[0]);
    const auto idle_cursor = LoadCursorA(application_instance_005f50c0(), idle);
    const auto active = MAKEINTRESOURCEA(incoming[1]);
    window_input_word(view_overlay_message_00f72888) = reinterpret_cast<std::uintptr_t>(idle_cursor);
    const auto active_cursor = LoadCursorA(application_instance_005f50c0(), active);
    const auto icon_id = MAKEINTRESOURCEA(incoming[2]);
    window_input_word(view_overlay_active_message_00f7288c) = reinterpret_cast<std::uintptr_t>(active_cursor);
    window_input_word(input_icon_00f72898) =
        reinterpret_cast<std::uintptr_t>(LoadIconA(application_instance_005f50c0(), icon_id));
    window_input_word(input_previous_class_cursor_00f72890) = GetClassLongA(main_window_005f50b0(), GCL_HCURSOR);
    window_input_word(input_previous_class_icon_00f72894) = GetClassLongA(main_window_005f50b0(), GCL_HICON);
    const auto icon = window_input_word(input_icon_00f72898);
    if (icon) SetClassLongA(main_window_005f50b0(), GCL_HICON, static_cast<LONG>(icon));
    if (window_input_byte(registry_overlay_ready_007564d0) == 0) {
        while (ShowCursor(TRUE) < 0) {}
    } else {
        while (ShowCursor(FALSE) >= 0) {}
    }
    window_input_byte(registry_overlay_guard_007564d1) = 1;
}

// Main 0060E3F0 and the class cleanup at 0060E430.
void __cdecl end_0060e3f0() {
    end_keyboard_input_005cffe0();
    const auto window = main_window_005f50b0();
    if (window && IsWindow(window)) {
        GetWindowLongA(window, GWL_WNDPROC);
        SetWindowLongA(window, GWL_WNDPROC, static_cast<LONG>(window_input_word(input_outer_previous_00f72818)));
    }
    const auto cursor = window_input_word(input_previous_class_cursor_00f72890);
    SetClassLongA(main_window_005f50b0(), GCL_HCURSOR, static_cast<LONG>(cursor));
    if (window_input_word(input_icon_00f72898)) {
        const auto icon = window_input_word(input_previous_class_icon_00f72894);
        if (icon) SetClassLongA(main_window_005f50b0(), GCL_HICON, static_cast<LONG>(icon));
    }
    auto handle = window_input_word(view_overlay_message_00f72888);
    if (handle) DestroyCursor(reinterpret_cast<HCURSOR>(handle));
    handle = window_input_word(view_overlay_active_message_00f7288c);
    if (handle) DestroyCursor(reinterpret_cast<HCURSOR>(handle));
    handle = window_input_word(input_icon_00f72898);
    if (handle) DestroyIcon(reinterpret_cast<HICON>(handle));
    window_input_word(view_overlay_message_00f72888) = 0;
    window_input_word(view_overlay_active_message_00f7288c) = 0;
    window_input_word(input_previous_class_cursor_00f72890) = 0;
}
}
