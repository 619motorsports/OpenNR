#pragma once

#include "task_scheduler.h"
#include "task_clock_math.h"

namespace nr2003::core {

// Main 005F8230 and Server 005F7D40 have the same timer loop.
template<class ReadCycles, class StopProcess>
DWORD run_task_timer(TaskScheduler& state, TaskSignals& signals,
                     const std::uint64_t& cpu_rate, const volatile std::uint8_t& watchdog,
                     ReadCycles read_cycles, StopProcess stop_process) {
    constexpr char source[] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp";
    const auto initial = read_cycles();
    state.next_wake_low = static_cast<std::uint32_t>(initial);
    state.next_wake_high = static_cast<std::uint32_t>(initial >> 32);
    state.last_wake = initial;

    while (state.timer_enabled != 0) {
        if (state.timer_rate == 0) {
            state.last_wake = read_cycles();
            Sleep(10);
            continue;
        }

        const auto frequency = static_cast<std::int64_t>(cpu_rate);
        const auto adjust = static_cast<const volatile float&>(signals.rate_adjust);
        const auto interval = static_cast<std::uint64_t>(x87_task_interval(frequency, adjust, state.timer_rate));
        std::uint64_t extra = 0;
        if (state.pending_interrupts > 7) {
            state.pending_interrupts = 0;
            extra = static_cast<std::uint64_t>(state.callback_cycles) * 256 + interval * 3;
            ++state.value_00f72334;
        }
        const auto low = state.next_wake_low;
        const auto high = state.next_wake_high;
        const auto next = ((static_cast<std::uint64_t>(high) << 32) | low) + extra + interval;
        state.next_wake_low = static_cast<std::uint32_t>(next);
        state.next_wake_high = static_cast<std::uint32_t>(next >> 32);

        const auto now = read_cycles();
        const auto target_low = state.next_wake_low;
        const auto target_high = state.next_wake_high;
        auto delay = ((static_cast<std::uint64_t>(target_high) << 32) | target_low) - now;
        state.last_wake = now;
        const auto magnitude = static_cast<std::int64_t>(delay) < 0 ? std::uint64_t{0} - delay : delay;
        if (static_cast<std::int64_t>(magnitude) > static_cast<std::int64_t>(interval << 3)) {
            const auto corrected = now + interval;
            state.next_wake_low = static_cast<std::uint32_t>(corrected);
            state.next_wake_high = static_cast<std::uint32_t>(corrected >> 32);
            ++state.value_00f72330;
            delay = interval;
        } else if (static_cast<std::int64_t>(delay) < static_cast<std::int64_t>(interval >> 1)) {
            ++state.value_00f72338;
            delay = interval >> 1;
        }

        const auto wake_target = now + delay;
        const auto sleep_time = static_cast<DWORD>(x87_scale_cycles(static_cast<std::int64_t>(delay),
                                                                  state.cycles_to_milliseconds));
        if (signals.running != 0) {
            if (!extra) InterlockedIncrement(&state.pending_interrupts);
            if (watchdog != 0) {
                const auto backlog = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.pending_interrupts) -
                                                               static_cast<std::uint32_t>(state.value_00f7233c));
                if (backlog > 0x200) stop_process(1, true);
            }
            if (signals.interrupt_count != state.value_00f72340) {
                state.value_00f7233c = state.pending_interrupts;
                state.value_00f72340 = signals.interrupt_count;
            }
            const auto& owner = static_cast<HANDLE const volatile&>(state.main_thread);
            const auto suspended = suspend_task_thread_005f8f90(owner, source, 0x152);
            if (static_cast<std::int32_t>(suspended) >= 0) {
                auto remaining = suspended + 1;
                do {
                    resume_task_thread_005f8f70(owner, source, 0x15b);
                } while (--remaining != 0);
            }
        }
        // Hybrid coarse sleep + short spin to wake_target eliminates 1-3ms
        // Windows Sleep() wake jitter on the 36 Hz simulation cadence.
        if (sleep_time > 2u) {
            Sleep(sleep_time - 2u);
        }
        while (state.timer_enabled != 0 &&
               static_cast<std::int64_t>(wake_target - read_cycles()) > 0) {
            YieldProcessor();
        }
    }
    state.timer_running = 0;
    return 0;
}

} // namespace nr2003::core
