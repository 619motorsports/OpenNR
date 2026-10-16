#pragma once
#include "task_thread.h"

namespace nr2003::core {

bool __cdecl foreground_running_005f7c80();
bool __cdecl clock_smash_pending_005f7c20();
void __cdecl clear_clock_smash_005f7c40();
std::int32_t __cdecl task_signal_pending_005f8f5c(volatile LONG*);
std::uint64_t __cdecl expected_task_wake_005f7ff0();
std::uint32_t __cdecl game_control_word_005676f0();
void __cdecl reset_game_control_word_00567704(std::uint32_t rounding, std::uint32_t precision);
bool check_game_background_signals();

// These native game providers and storage owners remain unresolved.
extern char game_background_begin_text_0074deb8[];
extern char game_background_end_text_0074debc[];
extern std::uint8_t game_background_queue_00c067ec[];
extern std::uint8_t game_background_wake_00c06d32[];
extern std::uint8_t* volatile game_background_context_00c08194;
extern void (__cdecl* volatile game_background_bind_queue_0074daf8)(std::uint32_t, void*);
void __cdecl initialize_game_background_0055d0e0();
void __cdecl reset_game_background_clock_0055d060();
std::int32_t __cdecl game_background_phase_0055a5a0();
void __cdecl set_game_wake_0055a620(std::uint64_t);
std::uint64_t __cdecl game_wake_0055a640();
void __cdecl drain_task_updates_005f8ec0();
void __cdecl update_game_session_0057abc0();
void __cdecl update_game_background_0055c830();
void __cdecl update_game_background_views_005743f0();
struct BackgroundFirstObject {
    void __thiscall update_0053ab70();
    void __thiscall update_0053add0();
};
struct BackgroundSecondObject { void __thiscall update_0053c440(); };
BackgroundFirstObject* __cdecl background_first_object_00538b00();
BackgroundSecondObject* __cdecl background_second_object_00538b10();
void __cdecl publish_game_background_0055d390();
void __cdecl update_game_states_0059b650();
void __cdecl close_game_background_0055d430();
std::int32_t __cdecl set_game_background_index_0055ab30(std::int32_t);
void __cdecl set_game_background_phase_0055a4f0(std::int32_t);

}
