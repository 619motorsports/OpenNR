#include "task_clock.h"

#include "task_timer_loop.h"

namespace nr2003::core {

std::uint8_t task_watchdog_00755a20 = 1;

std::int64_t __cdecl cycles_to_sleep_005f84b0(std::int64_t cycles) {
    return x87_scale_cycles(cycles, task_scheduler_00f72154.cycles_to_milliseconds);
}

DWORD WINAPI timer_thread_005f8230(void*) {
    return run_task_timer(task_scheduler_00f72154, task_signals_007559b8, cpu_rate_00f72758,
        task_watchdog_00755a20, [] { return rdtsc_005cfcfc(); },
        [](std::uint32_t code, bool report) { papy_exit_process_006c38c6(code, report); });
}

}
