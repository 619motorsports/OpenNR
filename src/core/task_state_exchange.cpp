#include "task_state_exchange.h"

namespace nr2003::core {
namespace {
volatile TaskStateRegistration& registration(std::uint32_t index) {
    const auto base = reinterpret_cast<std::uint32_t>(task_state_registrations_00f72358);
    return *reinterpret_cast<volatile TaskStateRegistration*>(base + index * 13u);
}
}

// NR2003.exe 005F8BB0, 247 bytes. Capture Sleep once, as the native IAT load does.
void __cdecl acquire_task_states_005f8bb0(std::uint32_t count, TaskStateRequest* requests, TaskStateCycles* elapsed) {
    const auto sleep = ::Sleep;
    sleep(1);
    while (background_running_005f7c90()) {
        const auto next = static_cast<std::uint32_t>(task_state_wait_count_00f726a8) + 1;
        const auto limit = task_state_wait_limit_00755cbc;
        task_state_wait_count_00f726a8 = static_cast<std::int32_t>(next);
        if (static_cast<std::int32_t>(next) < limit || background_count_005f7cb0() != task_state_background_count_00755cc0) break;
        sleep(1);
    }
    if (background_count_005f7cb0() != task_state_background_count_00755cc0) task_state_wait_count_00f726a8 = 0;
    disable_background_005f8940();
    const auto start = rdtsc_005cfcfc();
    task_state_background_count_00755cc0 = background_count_005f7cb0();
    while (count--) {
        const auto index = requests->index;
        const auto argument = requests->argument;
        const auto read = registration(index).read;
        read(const_cast<void**>(&requests->state), argument);
        const auto marked_index = requests->index;
        ++requests;
        registration(marked_index).active = 1;
    }
    const auto previous_low = task_state_cycles_00f726a0.low;
    const auto previous_high = task_state_cycles_00f726a0.high;
    task_state_previous_cycles_00f72698.low = previous_low;
    task_state_previous_cycles_00f72698.high = previous_high;
    const auto duration = rdtsc_005cfcfc() - start;
    const auto low = static_cast<std::uint32_t>(duration);
    const auto high = static_cast<std::uint32_t>(duration >> 32);
    task_state_cycles_00f726a0.low = low;
    task_state_cycles_00f726a0.high = high;
    if (elapsed) {
        elapsed->low = low;
        elapsed->high = high;
    }
    enable_background_005f8980();
}

// NR2003.exe 005F8CB0, 87 bytes. Keep the captured index across the release callback.
void __cdecl release_task_states_005f8cb0(std::uint32_t count, TaskStateRequest* requests) {
    disable_background_005f8940();
    while (count--) {
        const auto index = requests->index;
        const auto release = registration(index).release;
        if (release) {
            const auto state = requests->state;
            if (state) release(state, requests->argument);
        }
        requests->state = nullptr;
        ++requests;
        registration(index).active = 0;
    }
    enable_background_005f8980();
}

// NR2003.exe 005F7CB0, six bytes; 005F79F0, twelve bytes.
std::int32_t __cdecl background_count_005f7cb0() { return task_signals_007559b8.counter_bc; }
bool __cdecl foreground_action_requested_005f79f0() { return task_signals_007559b8.pending_action != nullptr; }

}
