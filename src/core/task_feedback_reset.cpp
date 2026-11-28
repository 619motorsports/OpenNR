#include "task_feedback.h"
#include "../network/socket_service.h"

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::core {

// Main 005F7AE0..005F7B1B: taskResetRateAdjust.
void __cdecl reset_task_rate_adjust_005f7ae0() {
    static_cast<volatile float&>(feedback_count_00f7213c) = 0.0f;
    static_cast<volatile float&>(feedback_previous_00f72150) = 0.0f;
    const auto rate = network::task_rate_005f7c50();
    static_cast<volatile float&>(feedback_rate_00f72140) =
        static_cast<float>(static_cast<long double>(rate) * 60.0L);
    set_task_rate_adjust_005f7b30(1.0f);
}

}
