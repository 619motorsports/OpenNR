#pragma once

#include <cstdint>

namespace nr2003::core {

extern "C" std::int64_t __cdecl ftol_006c5018();
std::int64_t x87_task_interval(std::int64_t frequency, float adjustment, std::int32_t rate);
std::int64_t x87_scale_cycles(std::int64_t cycles, double scale);
std::uint64_t select_cpu_sample(const std::uint64_t (&samples)[11]);
void check_task_clock_math();

}
