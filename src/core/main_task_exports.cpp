#include "task_state_exchange.h"

namespace nr2003::core {

void __cdecl foreground_sleep_005f7f70() {
    if (foreground_action_requested_005f79f0()) {
        service_foreground_request_005f7a00();
    } else {
        Sleep(2);
    }
}

std::int32_t __cdecl ignored_interrupt_count_005f7ce0() {
    return task_signals_007559b8.ignored_interrupt_count;
}

bool __cdecl foreground_has_background_disabled_005f7950() {
    return in_foreground_005f8850() && task_signals_007559b8.first_signal != -1;
}

bool __cdecl foreground_is_servicing_background_005f7980() {
    return in_foreground_005f8850() && task_signals_007559b8.action_active != 0;
}

std::int32_t __cdecl task_thread_id_005f88f0() {
    const auto current = GetCurrentThreadId();
    const volatile auto& state = task_scheduler_00f72154;
    if (current == state.foreground_thread_id) return 0;
    if (current == state.background.thread_id) return 1;
    if (current == state.server.thread_id) return 2;
    if (current == state.interrupt_thread_id) return 3;
    return current == state.timer_thread_id ? 4 : 5;
}

void __cdecl set_server_count_005f7d20(std::int32_t count) {
    task_signals_007559b8.counter_c0 = count;
}

} // namespace nr2003::core
