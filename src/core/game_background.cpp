#include "game_background.h"
#include "background_queue_dispatch.h"
#include "crt_locale.h"
#include "interface_startup.h"
#include "game_server_session_transition.h"
#include "../network/communication.h"
#include "../network/session_chat.h"

namespace nr2003::core {

extern std::uint8_t main_zero_state_00761000[0x84f000];
background_queue::Callback volatile game_background_bind_queue_0074daf8 =
    background_queue::dispatch<main_zero_state_00761000, 0x00761000, 0xf90, upper_char_006c6c02>;

// NR2003.exe 0055A620..0055A633.
void __cdecl set_game_wake_0055a620(std::uint64_t wake) {
    *reinterpret_cast<volatile std::uint64_t*>(game_background_wake_00c06d32) = wake;
}

// NR2003.exe 0055A640..0055A64B.
std::uint64_t __cdecl game_wake_0055a640() {
    return *reinterpret_cast<volatile std::uint64_t*>(game_background_wake_00c06d32);
}

// NR2003.exe 0055AB30..0055AB39. EAX retains the input word.
std::int32_t __cdecl set_game_background_index_0055ab30(std::int32_t index) {
    *reinterpret_cast<volatile std::int32_t*>(server_selected_model_00c06926) = index;
    return index;
}

// NR2003.exe 00538B00..00538B05.
BackgroundFirstObject* __cdecl background_first_object_00538b00() {
    return *reinterpret_cast<BackgroundFirstObject* volatile*>(startup_interface_slot_00be0e38);
}

// NR2003.exe 00538B10..00538B15.
BackgroundSecondObject* __cdecl background_second_object_00538b10() {
    return *reinterpret_cast<BackgroundSecondObject* volatile*>(startup_interface_slot_00be0e3c);
}

// NR2003.exe 0055CEF0, 357 bytes. Reload the context after every native call.
void __cdecl task_callback_0055cef0() {
    test_stack_usage_begin_005cfda4(game_background_begin_text_0074deb8, 0x3C00);
    initialize_game_background_0055d0e0();
    background_sleep_005f7f90();
    game_background_bind_queue_0074daf8(0, network::client_message_queue_00c067ec);
    while (server_running_005f7ca0()) {
        if (!foreground_running_005f7c80() || game_background_phase_0055a5a0() == 7) break;
        if (game_control_word_005676f0() != 0x77F) reset_game_control_word_00567704(1, 3);
        set_game_wake_0055a620(expected_task_wake_005f7ff0());
        drain_task_updates_005f8ec0();
        if (clock_smash_pending_005f7c20()) {
            reset_game_background_clock_0055d060();
            clear_clock_smash_005f7c40();
        }
        if (!network::valid_context_005c2cf0(game_background_context_00c08194) ||
            network::context_mode_005c2d20(game_background_context_00c08194) != 1 ||
            network::context_state_005c2d40(game_background_context_00c08194) != 2) {
            update_game_session_0057abc0();
        }
        if (!network::valid_context_005c2cf0(game_background_context_00c08194) ||
            network::context_mode_005c2d20(game_background_context_00c08194) != 1) {
            update_game_background_0055c830();
        }
        update_game_background_views_005743f0();
        background_first_object_00538b00()->update_0053ab70();
        background_first_object_00538b00()->update_0053add0();
        background_second_object_00538b10()->update_0053c440();
        publish_game_background_0055d390();
        update_game_states_0059b650();
        background_sleep_005f7f90();
    }
    close_game_background_0055d430();
    set_game_background_index_0055ab30(-1);
    set_game_background_phase_0055a4f0(0);
    test_stack_usage_end_005cfd80(game_background_end_text_0074debc, 0x3C00);
}

}
