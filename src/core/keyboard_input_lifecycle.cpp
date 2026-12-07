#include "../platform/ptr32.h"
#include "window_input_startup.h"

namespace nr2003::core {
// Main 005CFF90 clears 256 complete key words before installing the hook.
void __cdecl begin_keyboard_input_005cff90() {
    for (std::uint32_t i = 0; i < 256; ++i)
        window_input_word(profile_input_keys_00f5cd90 + i) = 0;
    window_input_byte(profile_input_flag_00f5d1a8) = 0;
    window_input_word(profile_input_buttons_00f5d1ac) = 0;
    window_input_word(input_previous_event_00f5c988) = 0;
    initialize_task_signal_005f8f30(reinterpret_cast<volatile LONG*>(input_signal_00f5d1b0));
    ring_init_005cff00(profile_input_ring_00f5d194, 16, 4, input_ring_storage_00f5d1b8);
    window_input_byte(input_active_00f5d1f8) = 1;
    install_keyboard_input_005d1260();
    clear_profile_input_state_005cfff0();
}

void __cdecl end_keyboard_input_005cffe0() {
    window_input_byte(input_active_00f5d1f8) = 0;
    restore_keyboard_input_005d12e0();
}

// Main 005D1260. Sample each toggle after the previous key updates.
void __cdecl install_keyboard_input_005d1260() {
    window_input_word(input_keyboard_previous_00f5d4f4) = static_cast<std::uint32_t>(
        SetWindowLongA(main_window_005f50b0(), GWL_WNDPROC, static_cast<LONG>(nr::platform::ptr_to_u32(input_keyboard_callback_005d1320))));
    if (GetKeyState(VK_CAPITAL) & 1) {
        press_input_key_005d0230(VK_CAPITAL);
        release_input_key_005d0320(VK_CAPITAL);
    }
    if (GetKeyState(VK_NUMLOCK) & 1) {
        press_input_key_005d0230(0xc3);
        release_input_key_005d0320(0xc3);
    }
    if (GetKeyState(VK_SCROLL) & 1) {
        press_input_key_005d0230(0xc4);
        release_input_key_005d0320(0xc4);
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
