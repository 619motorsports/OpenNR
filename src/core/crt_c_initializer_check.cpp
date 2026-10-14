#include "crt_c_initializers.h"

#include <cassert>

namespace nr2003::core {

void check_crt_c_initializer_primitives() {
    const std::uint64_t values[] = {0, 1, 0xFFFFFFFFULL, 0x100000000ULL, 0x8000000000000000ULL, 0xFFFFFFFFFFFFFFFFULL};
    for (const auto left : values) {
        for (const auto right : values) assert(crt_multiply_006c69f0(left, right) == left * right);
    }
    const std::uint32_t saved[2] = {crt_start_time_00f9f278[0], crt_start_time_00f9f278[1]};
    FILETIME before{}, after{};
    GetSystemTimeAsFileTime(&before);
    crt_initialize_start_time_006cb016();
    GetSystemTimeAsFileTime(&after);
    const auto start = (static_cast<std::uint64_t>(crt_start_time_00f9f278[1]) << 32) | crt_start_time_00f9f278[0];
    const auto first = (static_cast<std::uint64_t>(before.dwHighDateTime) << 32) | before.dwLowDateTime;
    const auto last = (static_cast<std::uint64_t>(after.dwHighDateTime) << 32) | after.dwLowDateTime;
    assert(first <= start && start <= last);
    crt_start_time_00f9f278[0] = saved[0];
    crt_start_time_00f9f278[1] = saved[1];
}

}
