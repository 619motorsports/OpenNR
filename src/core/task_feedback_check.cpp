#include "task_feedback.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_task_feedback_reset() {
    const float saved_count = feedback_count_00f7213c;
    const float saved_rate = feedback_rate_00f72140;
    const float saved_previous = feedback_previous_00f72150;
    const float saved_adjust = task_signals_007559b8.rate_adjust;
    const float saved_margin = task_rate_margin_007559a0;
    const auto saved_initialized = task_scheduler_00f72154.rate_initialized;
    const auto saved_task_rate = nr2003::network::task_rate_value_007559b4;
    const auto saved_override = nr2003::network::task_rate_override_00755a18;

    nr2003::network::task_rate_override_00755a18 = 0;
    nr2003::network::task_rate_value_007559b4 = 24;
    feedback_count_00f7213c = 17.0f;
    feedback_previous_00f72150 = -12.0f;
    task_rate_margin_007559a0 = 0.02f;
    task_scheduler_00f72154.rate_initialized = 0;
    reset_task_rate_adjust_005f7ae0();
    assert(feedback_count_00f7213c == 0.0f && feedback_previous_00f72150 == 0.0f);
    assert(feedback_rate_00f72140 == 1440.0f && task_signals_007559b8.rate_adjust == 1.0f);
    assert(task_scheduler_00f72154.rate_initialized == 1 && task_rate_margin_007559a0 == 0.05f);
    nr2003::network::task_rate_override_00755a18 = -1;
    reset_task_rate_adjust_005f7ae0();
    assert(feedback_rate_00f72140 == 2160.0f);
    nr2003::network::task_rate_override_00755a18 = 0;
    nr2003::network::task_rate_value_007559b4 = -12;
    reset_task_rate_adjust_005f7ae0();
    assert(feedback_rate_00f72140 == -720.0f);
    nr2003::network::task_rate_value_007559b4 = 0;
    reset_task_rate_adjust_005f7ae0();
    std::uint32_t bits;
    std::memcpy(&bits, &feedback_rate_00f72140, sizeof(bits));
    assert(bits == 0 && task_signals_007559b8.rate_adjust == 1.0f);

    constexpr std::uint32_t nan_bits = 0x7fc12345;
    float nan;
    std::memcpy(&nan, &nan_bits, sizeof(nan));
    set_task_rate_adjust_005f7b30(nan);
    std::memcpy(&bits, &task_signals_007559b8.rate_adjust, sizeof(bits));
    assert(bits == nan_bits);

    task_rate_margin_007559a0 = nan;
    task_scheduler_00f72154.rate_initialized = 0;
    set_task_rate_adjust_005f7b30(1.0f);
    std::memcpy(&bits, &task_rate_margin_007559a0, sizeof(bits));
    assert(bits == nan_bits && task_signals_007559b8.rate_adjust == 1.0f);

    feedback_count_00f7213c = saved_count;
    feedback_rate_00f72140 = saved_rate;
    feedback_previous_00f72150 = saved_previous;
    task_signals_007559b8.rate_adjust = saved_adjust;
    task_rate_margin_007559a0 = saved_margin;
    task_scheduler_00f72154.rate_initialized = saved_initialized;
    nr2003::network::task_rate_value_007559b4 = saved_task_rate;
    nr2003::network::task_rate_override_00755a18 = saved_override;
}

}
