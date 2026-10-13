#include "task_thread.h"

namespace nr2003::core {

void __cdecl start_background_server_005f7e70() {
    start_server_005f7ec0();
    task_signals_007559b8.background_running = 1;
    task_scheduler_00f72154.background.initialize_005f8fe0(background_entry_005f7ea0, 0, "bg");
    task_scheduler_00f72154.background_owner = task_scheduler_00f72154.background.thread_id;
}

void __cdecl start_server_005f7ec0() {
    task_signals_007559b8.server_running = 1;
    task_scheduler_00f72154.server.initialize_005f8fe0(server_entry_005f7ef0, 0, "sv");
    task_scheduler_00f72154.server_owner = task_scheduler_00f72154.server.thread_id;
}

void __cdecl background_entry_005f7ea0() {
    if (task_callbacks_007559a8[1] != nullptr) {
        task_callbacks_007559a8[1]();
    }
    task_signals_007559b8.background_running = 0;
}

void __cdecl server_entry_005f7ef0() {
    if (task_callbacks_007559a8[2] != nullptr) {
        task_callbacks_007559a8[2]();
    }
    task_signals_007559b8.server_running = 0;
}

void __cdecl background_sleep_005f7f90() {
    task_scheduler_00f72154.background.sleep_005f9230();
}

void __cdecl server_sleep_005f7fa0() {
    task_scheduler_00f72154.server.sleep_005f9230();
}

void __cdecl advance_background_005f7f10() {
    if (background_running_005f7c90()) {
        task_scheduler_00f72154.background.advance_005f91b0();
    }
}

void __cdecl count_ignored_interrupt_005f7cf0() {
    task_signals_007559b8.ignored_interrupt_count = static_cast<LONG>(
        static_cast<std::uint32_t>(task_signals_007559b8.ignored_interrupt_count) + 1);
}

void __cdecl timer_service_005f7710() {
    auto& signals = task_signals_007559b8;
    if (acquire_task_signal_005f8f3e(&signals.second_signal) != 0) {
        signals.interrupt_count = static_cast<LONG>(static_cast<std::uint32_t>(signals.interrupt_count) + 1);
        const LONG previous = signals.execution_mode;
        signals.execution_mode = 3;
        service_tasks_005f7780(true, nr2003::network::task_rate_override_00755a18 == 0);
        signals.execution_mode = previous;
        release_task_signal_005f8f51(&signals.second_signal);
        return;
    }
    count_ignored_interrupt_005f7cf0();
    release_task_signal_005f8f51(&signals.second_signal);
}

}
