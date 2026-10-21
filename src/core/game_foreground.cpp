#include "task_state_exchange.h"
#include "series_profiles.h"
#include "../menus/application_view_session.h"

namespace nr2003::core {

// NR2003.exe 0057E070, 100 bytes.
void __cdecl task_callback_0057e070() {
    test_stack_usage_begin_005cfda4(game_foreground_begin_text_0074fe54, 0x14000);
    initialize_game_states_0059d9d0();
    register_interrupt_005f7c10(game_interrupt_005bea00);
    game_foreground_active_00d47db0 = 1;
    prepare_game_foreground_005952b0();
    load_series_0056bd60();
    if (begin_game_session_0043e9f0()) {
        wait_game_foreground_0057e0e0();
        end_game_session_0043eaa0();
    }
    register_interrupt_005f7c10(nullptr);
    destroy_game_states_0059dc30();
    test_stack_usage_end_005cfd80(game_foreground_end_text_0074fe58, 0x14000);
}

// NR2003.exe 0057E0E0, 171 bytes. A state transition does not replace the captured state pointer.
void __cdecl wait_game_foreground_0057e0e0() {
    reset_game_view_00619970(game_foreground_view_00f75168);
    if (auto* window = foreground_window_004888f0()) {
        auto** table = *static_cast<void***>(window);
        reinterpret_cast<void (__fastcall*)(void*)>(table[18])(window);
    }
    menus::run_application_views_005fb6a0();
    acquire_task_states_005f8bb0(1, &game_foreground_request_00d47db4, nullptr);
    auto* state = static_cast<volatile std::int32_t*>(game_foreground_request_00d47db4.state);
    if (state) {
        const auto initial = *state;
        if (initial == 1) enter_game_state_one_0056fbc0();
        else if (initial != 0 && initial != 7) enter_game_state_other_00570c40();
        for (;;) {
            const auto current = *state;
            if (current == 0 || current == 7) break;
            release_task_states_005f8cb0(1, &game_foreground_request_00d47db4);
            if (foreground_action_requested_005f79f0()) service_foreground_request_005f7a00();
            acquire_task_states_005f8bb0(1, &game_foreground_request_00d47db4, nullptr);
            state = static_cast<volatile std::int32_t*>(game_foreground_request_00d47db4.state);
            if (!state) break;
        }
    }
    release_task_states_005f8cb0(1, &game_foreground_request_00d47db4);
}

}
