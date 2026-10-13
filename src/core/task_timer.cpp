#include "task_clock.h"

#include "task_clock_math.h"

namespace nr2003::core {

std::uint8_t task_watchdog_00755a20 = 1;

std::int64_t __cdecl cycles_to_sleep_005f84b0(std::int64_t cycles) {
    return x87_scale_cycles(cycles, task_scheduler_00f72154.cycles_to_milliseconds);
}

DWORD WINAPI timer_thread_005f8230(void*) {
    auto& state = task_scheduler_00f72154;
    auto& signals = task_signals_007559b8;
    const std::uint64_t initial = rdtsc_005cfcfc();
    state.next_wake_low = static_cast<std::uint32_t>(initial);
    state.next_wake_high = static_cast<std::uint32_t>(initial >> 32);
    state.last_wake = initial;

    while (state.timer_enabled != 0) {
        DWORD sleep_time;
        if (state.timer_rate == 0) {
            state.last_wake = rdtsc_005cfcfc();
            sleep_time = 10;
        } else {
            const std::uint64_t interval = static_cast<std::uint64_t>(
                x87_task_interval(static_cast<std::int64_t>(cpu_rate_value_005f9340()),
                                  signals.rate_adjust, state.timer_rate));
            std::uint64_t extra = 0;
            if (state.pending_interrupts > 7) {
                state.pending_interrupts = 0;
                extra = static_cast<std::uint64_t>(state.callback_cycles) * 256 + interval * 3;
                ++state.value_00f72334;
            }
            std::uint64_t next = (static_cast<std::uint64_t>(state.next_wake_high) << 32) |
                                 state.next_wake_low;
            next += extra + interval;
            state.next_wake_low = static_cast<std::uint32_t>(next);
            state.next_wake_high = static_cast<std::uint32_t>(next >> 32);
            const std::uint64_t now = rdtsc_005cfcfc();
            state.last_wake = now;
            std::uint64_t delay = next - now;
            const std::uint64_t magnitude = static_cast<std::int64_t>(delay) < 0 ?
                                            std::uint64_t{0} - delay : delay;
            if (static_cast<std::int64_t>(magnitude) > static_cast<std::int64_t>(interval << 3)) {
                ++state.value_00f72330;
                next = now + interval;
                state.next_wake_low = static_cast<std::uint32_t>(next);
                state.next_wake_high = static_cast<std::uint32_t>(next >> 32);
                delay = interval;
            } else if (static_cast<std::int64_t>(delay) < static_cast<std::int64_t>(interval >> 1)) {
                ++state.value_00f72338;
                delay = interval >> 1;
            }
            sleep_time = static_cast<DWORD>(cycles_to_sleep_005f84b0(static_cast<std::int64_t>(delay)));
            if (signals.running != 0) {
                if (extra == 0) {
                    InterlockedIncrement(&state.pending_interrupts);
                }
                const auto backlog = static_cast<std::int32_t>(
                    static_cast<std::uint32_t>(state.pending_interrupts) -
                    static_cast<std::uint32_t>(state.value_00f7233c));
                if (task_watchdog_00755a20 != 0 && backlog > 0x200) {
                    papy_exit_process_006c38c6(1, true);
                }
                if (signals.interrupt_count != state.value_00f72340) {
                    state.value_00f7233c = state.pending_interrupts;
                    state.value_00f72340 = signals.interrupt_count;
                }
                const DWORD suspended = suspend_task_thread_005f8f90(state.main_thread,
                    "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp", 0x152);
                if (static_cast<std::int32_t>(suspended) >= 0) {
                    DWORD remaining = suspended + 1;
                    do {
                        resume_task_thread_005f8f70(state.main_thread,
                            "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp", 0x15B);
                    } while (--remaining != 0);
                }
            }
        }
        Sleep(sleep_time);
    }
    state.timer_running = 0;
    return 0;
}

}
