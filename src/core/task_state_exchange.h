#pragma once
#include "../platform/msvc_alias.h"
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
NR_ASSERT_LAYOUT_32((sizeof(TaskStateRegistration) == 13), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskStateRegistration, read) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskStateRegistration, release) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskStateRegistration, active) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(TaskStateRequest) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(TaskStateCycles) == 8), "");

namespace task_state_exchange {

struct State {
    volatile TaskStateRegistration* registrations;
    TaskStateCycles& previous_cycles;
    TaskStateCycles& cycles;
    volatile std::int32_t& wait_count;
    const volatile std::int32_t& wait_limit;
    volatile std::int32_t& background_count;
};

template<auto Running, auto Count, auto Lock, auto Unlock, auto Timestamp>
void acquire(const State& state, std::uint32_t count, TaskStateRequest* requests, TaskStateCycles* elapsed) {
    const auto sleep = ::Sleep;
    sleep(1);
    while (Running()) {
        const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.wait_count) + 1);
        const auto limit = state.wait_limit;
        state.wait_count = next;
        if (next < limit || Count() != state.background_count) break;
        sleep(1);
    }
    if (Count() != state.background_count) state.wait_count = 0;
    Lock();
    const auto start = Timestamp();
    state.background_count = Count();
    while (count--) {
        const auto index = requests->index;
        const auto argument = requests->argument;
        const auto read = state.registrations[index].read;
        read(const_cast<void**>(&requests->state), argument);
        const auto marked_index = requests->index;
        ++requests;
        state.registrations[marked_index].active = 1;
    }
    const auto previous_low = state.cycles.low;
    const auto previous_high = state.cycles.high;
    state.previous_cycles.low = previous_low;
    state.previous_cycles.high = previous_high;
    const auto duration = Timestamp() - start;
    const auto low = static_cast<std::uint32_t>(duration);
    const auto high = static_cast<std::uint32_t>(duration >> 32);
    state.cycles.low = low;
    state.cycles.high = high;
    if (elapsed) {
        elapsed->low = low;
        elapsed->high = high;
    }
    Unlock();
}

template<auto Lock, auto Unlock>
void release(volatile TaskStateRegistration* registrations, std::uint32_t count, TaskStateRequest* requests) {
    Lock();
    while (count--) {
        const auto index = requests->index;
        const auto release = registrations[index].release;
        if (release) {
            const auto value = requests->state;
            if (value) release(value, requests->argument);
        }
        requests->state = nullptr;
        ++requests;
        registrations[index].active = 0;
    }
    Unlock();
}

}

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
std::uint32_t __cdecl enter_game_state_one_0056fbc0();
std::uint32_t __cdecl enter_game_state_other_00570c40();

}

namespace nr2003::server {
extern volatile core::TaskStateRegistration task_state_registrations_00f713c8[64];
extern core::TaskStateCycles task_state_previous_cycles_00f71708;
extern core::TaskStateCycles task_state_cycles_00f71710;
extern volatile std::int32_t task_state_wait_count_00f71718;
extern volatile std::int32_t task_state_wait_limit_00754d24;
extern volatile std::int32_t task_state_background_count_00754d28;
void __cdecl initialize_task_states_005f8620();
void __cdecl register_task_state_005f8660(std::uint32_t, const char*, core::TaskStateRead, core::TaskStateRelease);
void __cdecl unregister_task_state_005f8690(std::uint32_t);
void __cdecl acquire_task_states_005f86c0(std::uint32_t, core::TaskStateRequest*, core::TaskStateCycles*);
void __cdecl release_task_states_005f87c0(std::uint32_t, core::TaskStateRequest*);
void __cdecl set_task_wait_limit_005f8820(std::int32_t);
std::uint32_t __cdecl foreground_action_requested_005f7500();
}
