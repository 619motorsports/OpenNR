#include "task_feedback.h"
#include "task_clock_math.h"
#include "../network/communication.h"

namespace nr2003::core {

using nr2003::network::primary_context_005c2d50;
using nr2003::network::context_mode_005c2d20;
using nr2003::network::task_rate_005f7c50;

namespace {

void call_optional_communication(void* const volatile& slot) {
    if (slot != nullptr) {
        reinterpret_cast<TaskFunction>(slot)();
    }
}

} // namespace

// Main 005F7780..005F78E7.
void __cdecl service_tasks_005f7780(bool interrupts, bool communication) {
    auto& signals = task_signals_007559b8;
    auto& slots = signals.communication.functions;
    if (communication) {
        call_optional_communication(slots[1]);
    }
    if (interrupts) {
        const auto& interrupt = static_cast<TaskFunction const volatile&>(signals.interrupt_function);
        if (interrupt != nullptr) {
            interrupt();
        }
    }
    if (!communication) {
        return;
    }

    call_optional_communication(slots[2]);
    advance_server_signal_005f7940();
    call_optional_communication(slots[3]);
    call_optional_communication(slots[4]);
    using Measure = std::int32_t (__cdecl*)();
    const auto count = reinterpret_cast<Measure>(static_cast<void* volatile&>(slots[0]))();
    const auto* context = primary_context_005c2d50();
    if (context != nullptr && context_mode_005c2d20(context) != 1) {
        const auto sample_rate = task_rate_005f7c50();
        const float sample = x87_feedback_sample(feedback_count_00f7213c, sample_rate);
        const auto rate = task_rate_005f7c50();
        float adjustment;
        x87_update_feedback(feedback_count_00f7213c, feedback_rate_00f72140,
                            feedback_previous_00f72150, signals.rate_adjust,
                            sample, rate, count, adjustment);
        set_task_rate_adjust_005f7b30(adjustment);
        advance_background_signal_005f78f0();
        return;
    }

    set_task_rate_adjust_005f7b30(1.0f);
    if (count > 0) {
        return;
    }
    if (count < 0) {
        advance_background_signal_005f78f0();
    }
    advance_background_signal_005f78f0();
}

}

