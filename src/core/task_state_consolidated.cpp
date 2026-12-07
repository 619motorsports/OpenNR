#include "../platform/ptr32.h"
#include "task_scheduler.h"
#include "task_state_exchange.h"

// === src/core/task_state.cpp ===
namespace nr2003::core {

std::uint64_t __cdecl task_cpu_rate_005f7fb0() {
    return cpu_rate_value_005f9340();
}

std::uint64_t __cdecl cpu_rate_value_005f9340() {
    return cpu_rate_00f72758;
}


void __cdecl set_task_timer_rate_005f84c0(std::int32_t rate) {
    const auto frequency = static_cast<std::int64_t>(cpu_rate_value_005f9340());
    task_scheduler_00f72154.timer_rate = rate;
    task_scheduler_00f72154.cycles_to_milliseconds = 1000.0 / static_cast<double>(frequency);
}

bool __cdecl in_foreground_005f8850() {
    if (task_scheduler_00f72154.active != 0 &&
        GetCurrentThreadId() != task_scheduler_00f72154.foreground_thread_id) {
        return false;
    }
    return true;
}

bool __cdecl in_background_005f8870() {
    const DWORD thread = task_scheduler_00f72154.background.thread_id;
    return GetCurrentThreadId() == thread;
}

bool __cdecl in_server_005f8890() {
    const DWORD thread = task_scheduler_00f72154.server.thread_id;
    return GetCurrentThreadId() == thread;
}

bool __cdecl in_interrupt_005f88b0() {
    return GetCurrentThreadId() == task_scheduler_00f72154.interrupt_thread_id;
}

bool __cdecl background_running_005f7c90() {
    return task_signals_007559b8.background_running != 0;
}

bool __cdecl server_running_005f7ca0() {
    return task_signals_007559b8.server_running != 0;
}

void __cdecl register_task_communication_005f7a80(TaskCommunication* functions) {
    auto& output = task_signals_007559b8.communication;
    if (functions != nullptr) {
        for (std::size_t index = 0; index < 5; ++index) {
            output.functions[index] = functions->functions[index];
        }
        return;
    }
    output.functions[0] = reinterpret_cast<void*>(default_task_communication_005f7c70);
    for (std::size_t index = 1; index < 5; ++index) {
        output.functions[index] = nullptr;
    }
}

void __cdecl register_interrupt_005f7c10(TaskFunction function) {
    task_signals_007559b8.interrupt_function = function;
}

void __cdecl request_foreground_action_005f79a0(ForegroundAction function, void* first, void* second) {
    if (in_background_005f8870()) {
        task_signals_007559b8.action_first = first;
        task_signals_007559b8.action_second = second;
        task_signals_007559b8.pending_action = function;
        // Main 005F79C6 reloads the published request before the first sleep.
        while (task_signals_007559b8.pending_action != nullptr) {
            background_sleep_005f7f90();
        }
    } else {
        function(first, second);
    }
}

void __cdecl timer_callback_005f7fc0() {
    if (task_scheduler_00f72154.tasks_enabled != 0) {
        task_scheduler_00f72154.expected_wake_low = task_scheduler_00f72154.next_wake_low;
        task_scheduler_00f72154.expected_wake_high = task_scheduler_00f72154.next_wake_high;
        timer_service_005f7710();
    }
}

}

// === src/core/task_state_registration.cpp ===
namespace nr2003::core {
namespace {
volatile TaskStateRegistration& registration(std::uint32_t index) {
    const auto base = nr::platform::ptr_to_u32(task_state_registrations_00f72358);
    return *reinterpret_cast<volatile TaskStateRegistration*>(base + index * 13u);
}
}

// NR2003.exe 005F8B10, 34 bytes. The native loop initializes all 64 packed records.
void __cdecl initialize_task_states_005f8b10() {
    for (unsigned index = 0; index < 64; ++index) {
        auto& record = task_state_registrations_00f72358[index];
        record.name = task_state_unregistered_00755cc4;
        record.read = nullptr;
        record.release = nullptr;
        record.active = 0;
    }
}

// NR2003.exe 005F8B50, 48 bytes.
void __cdecl register_task_state_005f8b50(std::uint32_t index, const char* name, TaskStateRead read, TaskStateRelease release) {
    auto& record = registration(index);
    record.name = name;
    record.read = read;
    record.release = release;
    record.active = 0;
}

// NR2003.exe 005F8B80, 41 bytes. The two native text owners remain distinct.
void __cdecl unregister_task_state_005f8b80(std::uint32_t index) {
    auto& record = registration(index);
    record.name = task_state_unregistered_00755cd4;
    record.read = nullptr;
    record.release = nullptr;
    record.active = 0;
}

}

// === src/core/task_state_exchange.cpp ===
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

// === src/core/task_state_exchange_data.cpp ===
namespace nr2003::core {

volatile std::int32_t task_state_wait_limit_00755cbc = 1;
volatile std::int32_t task_state_background_count_00755cc0 = -1;
char task_state_unregistered_00755cc4[13] = "Unregistered";
char task_state_unregistered_00755cd4[13] = "Unregistered";
char game_foreground_begin_text_0074fe54[3] = "FG";
char game_foreground_end_text_0074fe58[3] = "FG";

}
