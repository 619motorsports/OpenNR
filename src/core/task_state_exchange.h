#pragma once
#include "task_feedback.h"
#include "../network/communication.h"

namespace nr2003::core {

using TaskStateRead = void (__cdecl*)(void**, std::uint32_t);
using TaskStateRelease = void (__cdecl*)(void*, std::uint32_t);
#pragma pack(push, 1)
struct TaskStateRegistration {
    const char* name;
    TaskStateRead read;
    TaskStateRelease release;
    std::uint8_t active;
};
#pragma pack(pop)
struct TaskStateRequest {
    volatile std::uint32_t index;
    void* volatile state;
    volatile std::uint32_t argument;
};
struct TaskStateCycles { volatile std::uint32_t low, high; };
static_assert(sizeof(TaskStateRegistration) == 13);
static_assert(offsetof(TaskStateRegistration, read) == 4);
static_assert(offsetof(TaskStateRegistration, release) == 8);
static_assert(offsetof(TaskStateRegistration, active) == 12);
static_assert(sizeof(TaskStateRequest) == 12);
static_assert(sizeof(TaskStateCycles) == 8);

extern volatile TaskStateRegistration task_state_registrations_00f72358[64];
extern TaskStateCycles task_state_previous_cycles_00f72698;
extern TaskStateCycles task_state_cycles_00f726a0;
extern volatile std::int32_t task_state_wait_count_00f726a8;
extern volatile std::int32_t task_state_wait_limit_00755cbc;
extern volatile std::int32_t task_state_background_count_00755cc0;
extern char task_state_unregistered_00755cc4[13];
extern char task_state_unregistered_00755cd4[13];
void __cdecl initialize_task_states_005f8b10();
void __cdecl register_task_state_005f8b50(std::uint32_t, const char*, TaskStateRead, TaskStateRelease);
void __cdecl unregister_task_state_005f8b80(std::uint32_t);
void __cdecl acquire_task_states_005f8bb0(std::uint32_t, TaskStateRequest*, TaskStateCycles*);
void __cdecl release_task_states_005f8cb0(std::uint32_t, TaskStateRequest*);
using nr2003::network::background_count_005f7cb0;
bool __cdecl foreground_action_requested_005f79f0();
bool check_task_state_registration();

extern volatile std::uint8_t game_foreground_active_00d47db0;
extern TaskStateRequest game_foreground_request_00d47db4;
extern char game_foreground_begin_text_0074fe54[3];
extern char game_foreground_end_text_0074fe58[3];
void __cdecl wait_game_foreground_0057e0e0();

// Genuine game dependencies retain their original entry addresses.
extern std::uint8_t game_foreground_view_00f75168[];
void __cdecl initialize_game_states_0059d9d0();
void __cdecl destroy_game_states_0059dc30();
void __cdecl game_interrupt_005bea00();
void __cdecl prepare_game_foreground_005952b0();
std::uint32_t __cdecl begin_game_session_0043e9f0();
void __cdecl end_game_session_0043eaa0();
std::uint32_t __fastcall reset_game_view_00619970(void*);
void* __cdecl foreground_window_004888f0();
void __cdecl prepare_game_wait_005fb6a0();
void __cdecl enter_game_state_one_0056fbc0();
void __cdecl enter_game_state_other_00570c40();

}
