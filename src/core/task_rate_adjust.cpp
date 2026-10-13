#include "task_scheduler.h"

namespace nr2003::core {

void __cdecl set_task_rate_adjust_005f7b30(float value) {
    if (task_scheduler_00f72154.rate_initialized == 0) {
        task_scheduler_00f72154.rate_initialized = 1;
        if (0.05f <= task_rate_margin_007559a0) {
            if (0.5f < task_rate_margin_007559a0) {
                task_rate_margin_007559a0 = 0.5f;
            }
        } else {
            task_rate_margin_007559a0 = 0.05f;
        }
    }
    if (task_rate_margin_007559a0 + 1.0f < value) {
        value = task_rate_margin_007559a0 + 1.0f;
    }
    if (1.0f - task_rate_margin_007559a0 <= value) {
        task_signals_007559b8.rate_adjust = value;
        return;
    }
    task_signals_007559b8.rate_adjust = 1.0f - task_rate_margin_007559a0;
}

}
