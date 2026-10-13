#include "task_scheduler.h"

#include "series_profiles.h"

namespace nr2003::core {

void __cdecl begin_task_timer_005f8080(TaskFunction function, std::int32_t rate) {
    initialize_time_period_005f9600();
    calibrate_cpu_005f94e0();
    if (find_string_006c5910(GetCommandLineA(), "-kh0") == nullptr &&
        find_string_006c5910(GetCommandLineA(), "-KH0") == nullptr) {
        SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
    }
    const HMODULE kernel = LoadLibraryA("kernel32");
    if (kernel != nullptr) {
        using SetBoost = BOOL (WINAPI*)(HANDLE, BOOL);
        const auto set_boost = reinterpret_cast<SetBoost>(GetProcAddress(kernel, "SetProcessPriorityBoost"));
        if (set_boost != nullptr) {
            set_boost(GetCurrentProcess(), TRUE);
        }
        FreeLibrary(kernel);
    }
    auto& state = task_scheduler_00f72154;
    state.foreground_running = 0;
    state.timer_callback = function;
    if (rate < 1) {
        rate = 100;
    }
    set_task_timer_rate_005f84c0(rate);
    state.callback_cycles = static_cast<std::uint32_t>((task_cpu_rate_005f7fb0() /
                             static_cast<std::uint64_t>(rate)) >> 9);
    state.timer_enabled = 1;
    state.pending_interrupts = 0;
    state.timer_running = 1;
    state.timer_thread = CreateThread(nullptr, 0, timer_thread_005f8230,
                                      nullptr, CREATE_SUSPENDED, &state.timer_thread_id);
    SetThreadPriority(state.timer_thread, 2);
    DWORD_PTR process_mask;
    DWORD_PTR system_mask;
    if (GetProcessAffinityMask(GetCurrentProcess(), &process_mask, &system_mask) != 0 &&
        process_mask != 0) {
        for (std::uint32_t bit = 0; bit < 32; ++bit) {
            const DWORD_PTR mask = DWORD_PTR{1} << bit;
            if ((process_mask & mask) != 0) {
                SetThreadAffinityMask(state.timer_thread, mask);
                break;
            }
        }
    }
    std::int32_t attempt = 0;
    while (resume_task_thread_005f8f70(state.timer_thread,
                "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp", 0x205) == 0) {
        if (++attempt == 10) {
            break;
        }
    }
    if (attempt == 10) {
        char error[80];
        format_006c4f81(error, "Couldn't start timer thread.");
        OutputDebugStringA(error);
        papy_exit_process_006c38c6(1, true);
    }
}

void __cdecl end_task_timer_005f8530() {
    task_scheduler_00f72154.timer_enabled = 0;
    while (task_scheduler_00f72154.timer_running != 0) {
        Sleep(5);
    }
}

}
