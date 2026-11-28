#include "task_feedback.h"

namespace nr2003::core {

volatile LONG foreground_request_mode_00755a1c{};

void __cdecl service_foreground_request_005f7a00() {
    auto& signals = task_signals_007559b8;
    while (signals.pending_action != nullptr && foreground_request_mode_00755a1c != 1) {
        signals.action_active = 1;
        const auto second = signals.action_second;
        const auto first = signals.action_first;
        const auto action = signals.pending_action;
        action(first, second);
        signals.action_active = 0;
        disable_background_005f8940();
        signals.pending_action = nullptr;
        advance_background_005f7f10();
        enable_background_005f8980();
    }
    const auto communication = static_cast<volatile std::int32_t&>(
        nr2003::network::task_rate_override_00755a18) != 0;
    const auto interrupts = signals.running == 0;
    service_tasks_005f7780(interrupts, communication);
}

void __cdecl disable_background_005f8940() {
    auto& signal = task_signals_007559b8.first_signal;
    while (acquire_task_signal_005f8f3e(&signal) == 0) {
        release_task_signal_005f8f51(&signal);
        Sleep(1);
    }
}

void __cdecl enable_background_005f8980() {
    drain_background_005f8990();
}

void __cdecl drain_background_005f8990() {
    auto& signals = task_signals_007559b8;
    while (acquire_task_signal_005f8f3e(&signals.second_signal) == 0) {
        release_task_signal_005f8f51(&signals.second_signal);
        Sleep(1);
    }
    release_task_signal_005f8f51(&signals.first_signal);
    while (signals.count_d4 > 0) {
        signals.count_d4 = static_cast<LONG>(static_cast<std::uint32_t>(signals.count_d4) - 1);
        signals.counter_bc = static_cast<LONG>(static_cast<std::uint32_t>(signals.counter_bc) + 1);
        advance_background_005f7f10();
    }
    release_task_signal_005f8f51(&signals.second_signal);
}

}
