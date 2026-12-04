#pragma once

#include <cstdint>

namespace nr2003::core {

// ST0 input, EDX:EAX output; supplied by msvcrt.dll.
extern "C" std::int64_t __cdecl _ftol();
std::int64_t x87_task_interval(std::int64_t frequency, float adjustment, std::int32_t rate);
std::int64_t x87_scale_cycles(std::int64_t cycles, double scale);
std::uint32_t x87_chassis_ticks(const volatile float& step, std::int32_t (__cdecl* task_rate)());
double x87_milliseconds_per_cycle(std::int64_t frequency);
float x87_feedback_sample(float count, std::int32_t rate);
float x87_feedback_start(std::int32_t rate);
void x87_update_feedback(volatile float& count, volatile float& average, volatile float& previous,
                         const volatile float& adjustment, float sample, std::int32_t rate,
                         std::int32_t measured, float& next_adjustment);
std::uint64_t select_cpu_sample(const std::uint64_t (&samples)[11]);
void check_task_clock_math();

}
