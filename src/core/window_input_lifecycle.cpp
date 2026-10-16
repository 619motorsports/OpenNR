#include "window_input_startup.h"

namespace nr2003::core {
__declspec(noinline) void __cdecl begin_0060e2b0(std::uint8_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    const auto option = *reinterpret_cast<volatile std::uint8_t*>(incoming);
    const auto fourth = incoming[3];
    const auto third = incoming[2];
    window_input_byte(registry_overlay_ready_007564d0) = option;
    const auto second = incoming[1];
    __asm {
        push fourth
        push third
        push second
    }
    window_input_byte(input_start_flag_00f72870) = 0;
    window_input_word(pending_view_overlay_007564d4) = 0xFFFFFFFFu;
    __asm {
        call configure_window_input_0060e300
        add esp, 12
        push offset input_outer_callback_0060fe10
        push -4
        call main_window_005f50b0
        push eax
        call SetWindowLongA
        mov dword ptr [input_outer_previous_00f72818], eax
    }
    begin_keyboard_input_005cff90();
}

__declspec(noinline) void __cdecl configure_window_input_0060e300(std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile POINT point;
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    point.y = 240;
    window_input_word(registry_overlay_height_00f72878) = 240;
    __asm {
        lea eax, point
        push eax
    }
    point.x = 320;
    window_input_word(registry_overlay_width_00f72874) = 320;
    __asm {
        call main_window_005f50b0
        push eax
        call ClientToScreen
    }
    const auto y = point.y;
    const auto x = point.x;
    SetCursorPos(x, y);
    auto resource = incoming[0] & 0xFFFFu;
    std::uint32_t result;
    __asm {
        push resource
        call application_instance_005f50c0
        push eax
        call LoadCursorA
        mov result, eax
    }
    resource = incoming[1] & 0xFFFFu;
    window_input_word(view_overlay_message_00f72888) = result;
    __asm {
        push resource
        call application_instance_005f50c0
        push eax
        call LoadCursorA
        mov result, eax
    }
    resource = incoming[2] & 0xFFFFu;
    window_input_word(view_overlay_active_message_00f7288c) = result;
    __asm {
        push resource
        call application_instance_005f50c0
        push eax
        call LoadIconA
        mov result, eax
        push -12
    }
    window_input_word(input_icon_00f72898) = result;
    __asm {
        call main_window_005f50b0
        push eax
        call GetClassLongA
        mov result, eax
        push -14
    }
    window_input_word(input_previous_class_cursor_00f72890) = result;
    __asm {
        call main_window_005f50b0
        push eax
        call GetClassLongA
        mov result, eax
    }
    window_input_word(input_previous_class_icon_00f72894) = result;
    const auto icon = window_input_word(input_icon_00f72898);
    if (icon) {
        __asm {
            push icon
            push -14
            call main_window_005f50b0
            push eax
            call SetClassLongA
        }
    }
    ShowCursor(window_input_byte(registry_overlay_ready_007564d0) == 0);
    window_input_byte(registry_overlay_guard_007564d1) = 1;
}

void __cdecl end_0060e3f0() {
    end_keyboard_input_005cffe0();
    const auto window = main_window_005f50b0();
    if (window && IsWindow(window)) {
        GetWindowLongA(window, GWL_WNDPROC);
        SetWindowLongA(window, GWL_WNDPROC, static_cast<LONG>(window_input_word(input_outer_previous_00f72818)));
    }
    const auto cursor = window_input_word(input_previous_class_cursor_00f72890);
    __asm {
        push cursor
        push -12
        call main_window_005f50b0
        push eax
        call SetClassLongA
    }
    if (window_input_word(input_icon_00f72898)) {
        const auto icon = window_input_word(input_previous_class_icon_00f72894);
        if (icon) {
            __asm {
                push icon
                push -14
                call main_window_005f50b0
                push eax
                call SetClassLongA
            }
        }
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
