#include "window_input_startup.h"
#include "keyboard_input_messages.h"

namespace nr2003::core {

void __cdecl handle_input_key_message_005d1a60(UINT, std::uint32_t);
std::uint32_t __cdecl key_from_windows_name_005d19a0(WPARAM, LPARAM);
extern volatile std::uint32_t input_key_event_00f5d190;

namespace {

struct MainKeyboard {
    static constexpr auto update_key = core::handle_input_key_message_005d1a60;
    static constexpr auto name_key = core::key_from_windows_name_005d19a0;
    static constexpr auto press = core::press_input_key_005d0230;
    static constexpr auto release = core::release_input_key_005d0320;
    static constexpr auto* keys = core::profile_input_keys_00f5cd90;

    static void enqueue(std::uint32_t code) {
        input::enqueue_key_event(core::profile_input_ring_00f5d194, core::window_input_word(core::profile_input_buttons_00f5d1ac),
            core::input_key_event_00f5d190, code);
    }
};

}

// Main [005D1320,005D183C), including its jump table:
// SHA-256 406dfd5a3eb2d648d5e4d12d7e7882056d4a4fd98d00434e792abe1a905f78cf.
LRESULT CALLBACK input_keyboard_callback_005d1320(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    return input::keyboard_callback<MainKeyboard>(window, message, wparam, lparam,
        input_keyboard_callback_005d1320, window_input_word(input_keyboard_previous_00f5d4f4));
}

}
