#include "tapi_modem.h"
#include "socket_service.h"

#include <cassert>

namespace nr2003::network {

void check_tapi_transfer_window() {
    const auto saved_rate = task_rate_value_007559b4;
    const auto saved_override = task_rate_override_00755a18;
    struct Case {
        std::int32_t task_rate;
        std::int32_t rate;
        std::int32_t first_overhead;
        std::int32_t second_overhead;
        std::uint32_t divisor;
        std::int32_t expected;
    };
    const Case cases[] = {
        {36, 28800, 0, 0, 2, 162},
        {72, 28800, 0, 0, 2, 73},
        {35, 28800, 0, 0, 2, 173},
        {36, 28800, 0, 0, 4, 340},
        {36, 28800, 100, 11, 2, -2},
        {36, 0, 0, 0, 2, -15},
        {36, 0x20000000, 0, 0, 2, -15},
        {36, 28800, -8, 0, 2, 1585},
        {0x40000001, 28800, 0, 0, 1, 3185},
        {-1, 28800, 0, 0, UINT32_MAX, 3185},
    };
    task_rate_override_00755a18 = 0;
    for (const auto& item : cases) {
        task_rate_value_007559b4 = item.task_rate;
        assert(tapi_transfer_window_005caf80(item.rate, item.first_overhead,
            item.second_overhead, item.divisor) == item.expected);
    }
    task_rate_value_007559b4 = 72;
    task_rate_override_00755a18 = 1;
    assert(tapi_transfer_window_005caf80(28800, 0, 0, 2) == 162);
    task_rate_value_007559b4 = saved_rate;
    task_rate_override_00755a18 = saved_override;
}

}
