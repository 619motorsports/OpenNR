#include "task_scheduler.h"

namespace nr2003::core {

TaskScheduler task_scheduler_00f72154{};
TaskFunction task_callbacks_007559a8[3]{};
float task_rate_margin_007559a0 = 0.1f;
std::uint64_t cpu_rate_00f72758{};
TaskSignals task_signals_007559b8{
    1.0f, 0, 0, 0, 0, -1, -1, 0, nullptr, nullptr, nullptr, 0,
    {{reinterpret_cast<void*>(default_task_communication_005f7c70),
      nullptr, nullptr, nullptr, nullptr}},
    nullptr, -1, 0, 0, 0, 0, 0
};

std::uint64_t __cdecl task_cpu_rate_005f7fb0() {
    return cpu_rate_value_005f9340();
}

std::uint64_t __cdecl cpu_rate_value_005f9340() {
    return cpu_rate_00f72758;
}

void __cdecl set_task_rate_adjust_005f7b30(float value) {
    if (task_scheduler_00f72154.rate_initialized == 0) {
        task_scheduler_00f72154.rate_initialized = 1;
        if (0.05f <= task_rate_margin_007559a0) {
            if (0.5f < task_rate_margin_007559a0) {
                task_rate_margin_007559a0 = 0.5f;
            }
        } else {
            task_rate_margin_007559a0 = 0.05f;
        }
    }
    if (task_rate_margin_007559a0 + 1.0f < value) {
        value = task_rate_margin_007559a0 + 1.0f;
    }
    if (1.0f - task_rate_margin_007559a0 <= value) {
        task_signals_007559b8.rate_adjust = value;
        return;
    }
    task_signals_007559b8.rate_adjust = 1.0f - task_rate_margin_007559a0;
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

std::int32_t __cdecl default_task_communication_005f7c70() {
    return 0;
}

void __cdecl request_foreground_action_005f79a0(ForegroundAction function, void* first, void* second) {
    if (in_background_005f8870()) {
        task_signals_007559b8.action_first = first;
        task_signals_007559b8.action_second = second;
        task_signals_007559b8.pending_action = function;
        if (function != nullptr) {
            do {
                background_sleep_005f7f90();
            } while (task_signals_007559b8.pending_action != nullptr);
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
