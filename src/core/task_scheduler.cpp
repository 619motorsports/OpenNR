#include "task_scheduler.h"

#include "series_profiles.h"

namespace nr2003::core {

void __cdecl task_begin_005f8000() {
    auto& state = task_scheduler_00f72154;
    state.foreground_thread_id = GetCurrentThreadId();
    state.saved_foreground = replace_foreground_006c3950(in_foreground_005f8850);
    state.saved_background = replace_background_006c394a(in_background_005f8870);
    state.saved_server = replace_server_006c3944(in_server_005f8890);
    state.saved_action_request = replace_action_request_006c393e(request_foreground_action_005f79a0);
    ++state.begin_count;
    set_task_rate_adjust_005f7b30(1.0f);
    state.tasks_enabled = 0;
    begin_task_timer_005f8080(timer_callback_005f7fc0, 0x24);
}

void __cdecl task_end_005f84f0() {
    auto& state = task_scheduler_00f72154;
    state.tasks_enabled = 0;
    end_task_timer_005f8530();
    replace_foreground_006c3950(state.saved_foreground);
    replace_background_006c394a(state.saved_background);
    replace_server_006c3944(state.saved_server);
    replace_action_request_006c393e(state.saved_action_request);
}

void __cdecl task_start_005f8560(TaskFunction first, TaskFunction second, TaskFunction third,
                               std::int32_t rate, bool option) {
    auto& state = task_scheduler_00f72154;
    auto& signals = task_signals_007559b8;
    state.active = 1;
    signals.counter_bc = 0;
    signals.counter_c0 = 0;
    signals.interrupt_count = 0;
    signals.count_d4 = 0;
    signals.pending_action = nullptr;
    signals.action_second = nullptr;
    signals.action_first = nullptr;
    task_callbacks_007559a8[0] = first;
    task_callbacks_007559a8[1] = second;
    task_callbacks_007559a8[2] = third;
    network::task_rate_value_007559b4 = rate;
    signals.rate_adjust = 1.0f;
    signals.running = 0;
    static_cast<volatile std::int32_t&>(network::task_rate_override_00755a18) = option;
    signals.execution_mode = 0;
    register_task_communication_005f7a80(nullptr);
    register_interrupt_005f7c10(nullptr);
    initialize_task_signal_005f8f30(&signals.first_signal);
    initialize_task_signal_005f8f30(&signals.second_signal);
    initialize_task_signal_005f8f30(&signals.third_signal);
    signals.foreground_begin = 1;
    start_background_server_005f7e70();
    if (rate != 0 || !option) {
        set_task_timer_rate_005f84c0(rate);
    }
    state.foreground_thread = CreateThread(nullptr, 0, foreground_thread_005f8800,
                                           nullptr, CREATE_SUSPENDED, &state.foreground_thread_id);
    SetThreadPriority(state.foreground_thread, -1);
    state.interrupt_thread_id = GetCurrentThreadId();
    state.main_thread = GetCurrentThread();
    SetThreadPriority(state.main_thread, 1);
    const HANDLE target_process = GetCurrentProcess();
    const HANDLE source_thread = state.main_thread;
    const HANDLE source_process = GetCurrentProcess();
    DuplicateHandle(source_process, source_thread, target_process, &state.main_thread,
                    0, FALSE, DUPLICATE_SAME_ACCESS);
    signals.running = 1;
    state.tasks_enabled = 1;
    state.foreground_running = 1;
    std::int32_t attempt = 0;
    while (resume_task_thread_005f8f70(state.foreground_thread,
                "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp", 0x36E) == 0) {
        if (++attempt == 10) {
            break;
        }
    }
    if (attempt == 10) {
        char error[80];
        format_006c4f81(error, "Couldn't start fg thread.");
        OutputDebugStringA(error);
        papy_exit_process_006c38c6(1, true);
    }
    const char* location = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp";
    std::uint32_t line = 900;
    for (;;) {
        suspend_task_thread_005f8f90(GetCurrentThread(), location, line);
        if (!background_running_005f7c90() && !server_running_005f7ca0()) {
            break;
        }
        for (;;) {
            if (InterlockedDecrement(&state.pending_interrupts) < 0) {
                InterlockedIncrement(&state.pending_interrupts);
                break;
            }
            if (state.timer_callback != nullptr) {
                const std::uint64_t start = rdtsc_005cfcfc();
                state.timer_callback();
                const std::uint64_t elapsed = rdtsc_005cfcfc() - start;
                state.callback_cycles = static_cast<std::uint32_t>(elapsed >> 8);
            }
        }
        line = 0x3B4;
    }
    if (signals.running != 0) {
        state.tasks_enabled = 0;
        signals.running = 0;
    }
    while (state.foreground_running != 0) {
        Sleep(5);
    }
    SetThreadPriority(state.main_thread, 0);
    CloseHandle(state.main_thread);
    state.background.close_005f9100();
    state.server.close_005f9100();
    state.active = 0;
}

DWORD WINAPI foreground_thread_005f8800(void*) {
    task_callbacks_007559a8[0]();
    task_signals_007559b8.foreground_begin = 0;
    while (background_running_005f7c90() || server_running_005f7ca0()) {
        service_foreground_request_005f7a00();
        Sleep(1);
    }
    task_scheduler_00f72154.foreground_running = 0;
    task_scheduler_00f72154.foreground_thread_id = task_scheduler_00f72154.interrupt_thread_id;
    return 0;
}

}
