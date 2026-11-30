#include "task_scheduler.h"

namespace nr2003::core {

void __cdecl set_task_rate_adjust_005f7b30(float value) {
    auto& margin = task_rate_margin_007559a0;
    if (task_scheduler_00f72154.rate_initialized == 0) {
        task_scheduler_00f72154.rate_initialized = 1;
        if (margin < 0.05f) {
            margin = 0.05f;
        } else if (margin > 0.5f) {
            margin = 0.5f;
        }
    }
    const double upper = 1.0 + margin;
    if (value > upper) {
        value = static_cast<float>(upper);
    }
    const double lower = 1.0 - margin;
    task_signals_007559b8.rate_adjust = value < lower ? static_cast<float>(lower) : value;

}

} // namespace nr2003::core
