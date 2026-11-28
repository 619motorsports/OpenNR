#include "task_state_exchange.h"

namespace nr2003::core {
namespace {
constexpr task_state_exchange::State exchange{
    task_state_registrations_00f72358, task_state_previous_cycles_00f72698, task_state_cycles_00f726a0,
    task_state_wait_count_00f726a8, task_state_wait_limit_00755cbc, task_state_background_count_00755cc0
};
}

// NR2003.exe 005F8BB0, 247 bytes. Capture Sleep once, as the native IAT load does.
void __cdecl acquire_task_states_005f8bb0(std::uint32_t count, TaskStateRequest* requests, TaskStateCycles* elapsed) {
    task_state_exchange::acquire<background_running_005f7c90, background_count_005f7cb0,
        disable_background_005f8940, enable_background_005f8980, rdtsc_005cfcfc>(
        exchange, count, requests, elapsed);
}

// NR2003.exe 005F8CB0, 87 bytes. Keep the captured index across the release callback.
void __cdecl release_task_states_005f8cb0(std::uint32_t count, TaskStateRequest* requests) {
    task_state_exchange::release<disable_background_005f8940, enable_background_005f8980>(
        exchange.registrations, count, requests);
}

// NR2003.exe 005F79F0, twelve bytes.
bool __cdecl foreground_action_requested_005f79f0() { return task_signals_007559b8.pending_action != nullptr; }

}
