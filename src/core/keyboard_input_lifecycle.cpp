#include "window_input_startup.h"

namespace nr2003::core {
void __cdecl begin_keyboard_input_005cff90() {
    for (std::uint32_t i = 0; i < 256; ++i)
        *reinterpret_cast<volatile std::uint32_t*>(profile_input_keys_00f5cd90 + i) = 0;
    __asm { push offset input_signal_00f5d1b0 }
    window_input_byte(profile_input_flag_00f5d1a8) = 0;
    window_input_word(profile_input_buttons_00f5d1ac) = 0;
    window_input_word(input_previous_event_00f5c988) = 0;
    __asm {
        call initialize_task_signal_005f8f30
        push offset input_ring_storage_00f5d1b8
        push 4
        push 16
        push offset profile_input_ring_00f5d194
        call ring_init_005cff00
        add esp, 20
    }
    window_input_byte(input_active_00f5d1f8) = 1;
    install_keyboard_input_005d1260();
    clear_profile_input_state_005cfff0();
}

void __cdecl end_keyboard_input_005cffe0() {
    window_input_byte(input_active_00f5d1f8) = 0;
    restore_keyboard_input_005d12e0();
}

void __cdecl install_keyboard_input_005d1260() {
    std::uint32_t state;
    __asm {
        push offset input_keyboard_callback_005d1320
        push -4
        call main_window_005f50b0
        push eax
        call SetWindowLongA
        push 20
        mov dword ptr [input_keyboard_previous_00f5d4f4], eax
        call GetKeyState
        mov state, eax
    }
    if (state & 1) {
        __asm {
            push 20
            call press_input_key_005d0230
            push 20
            call release_input_key_005d0320
            add esp, 8
        }
    }
    if (GetKeyState(VK_NUMLOCK) & 1) {
        __asm {
            push 0xC3
            call press_input_key_005d0230
            push 0xC3
            call release_input_key_005d0320
            add esp, 8
        }
    }
    if (GetKeyState(VK_SCROLL) & 1) {
        __asm {
            push 0xC4
            call press_input_key_005d0230
            push 0xC4
            call release_input_key_005d0320
            add esp, 8
        }
    }
}

void __cdecl restore_keyboard_input_005d12e0() {
    const auto window = main_window_005f50b0();
    if (window && IsWindow(window)) {
        GetWindowLongA(window, GWL_WNDPROC);
        SetWindowLongA(window, GWL_WNDPROC, static_cast<LONG>(window_input_word(input_keyboard_previous_00f5d4f4)));
    }
}
}
