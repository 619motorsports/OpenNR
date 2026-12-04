#include "window_input_startup.h"
#include "input_key_transitions.h"

namespace nr2003::core {

extern volatile std::uint32_t input_last_key_00f5d4f8;
extern volatile std::uint32_t input_last_message_00f5d4fc;

std::uint32_t __cdecl press_input_key_005d0230(std::uint32_t index) {
    return input::press_key(profile_input_keys_00f5cd90, window_input_word(profile_input_buttons_00f5d1ac),
        window_input_byte(profile_input_flag_00f5d1a8), index);
}

std::uint32_t __cdecl release_input_key_005d0320(std::uint32_t index) {
    return input::release_key(profile_input_keys_00f5cd90, window_input_word(profile_input_buttons_00f5d1ac), index);
}

// Main 005D1A60 keeps the last event even when it skips a press.
void __cdecl handle_input_key_message_005d1a60(UINT message, std::uint32_t key) {
    input::handle_key_message<press_input_key_005d0230, release_input_key_005d0320>(message, key,
        window_input_word(profile_input_buttons_00f5d1ac), input_last_key_00f5d4f8, input_last_message_00f5d4fc);
}
}
