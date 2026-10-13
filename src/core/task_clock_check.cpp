#include "task_clock_math.h"

#include <cassert>
#include <limits>

namespace nr2003::core {

void check_task_clock_math() {
    std::uint16_t original_control;
    std::uint16_t final_control;
    __asm fnstcw original_control
    assert(x87_task_interval(1000001, 1.0f, 60) == 16666);
    assert(x87_task_interval(-1000001, 1.0f, 60) == -16666);
    assert(x87_scale_cycles(1999, 0.001) == 1);
    assert(x87_scale_cycles(-1999, 0.001) == -1);
    assert(x87_scale_cycles(1, std::numeric_limits<double>::infinity()) ==
           std::numeric_limits<std::int64_t>::min());
    const std::uint64_t ordered[11]{11, 1, 9, 3, 7, 5, 6, 4, 8, 2, 10};
    assert(select_cpu_sample(ordered) == 6);
    const std::uint64_t equal[11]{4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4};
    assert(select_cpu_sample(equal) == 4);
    const std::uint64_t tied[11]{2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2};
    assert(select_cpu_sample(tied) == 2);
    __asm fnstcw final_control
    assert(original_control == final_control);
}

}
