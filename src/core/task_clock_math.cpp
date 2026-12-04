#include "task_clock_math.h"

#if defined(NR2003_TASK_CLOCK_ARITHMETIC)
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);
#endif

namespace nr2003::core {

#if defined(NR2003_TASK_CLOCK_ARITHMETIC)
namespace {
std::int64_t truncate_x87(long double value) {
    if (value >= -9223372036854775808.0L && value < 9223372036854775808.0L) {
        return static_cast<std::int64_t>(value);
    }
    // Match the masked x87 invalid result and exception flag.
    (void)__builtin_sqrtl(-1.0L);
    return -9223372036854775807LL - 1;
}
}

std::int64_t x87_task_interval(std::int64_t frequency, float adjustment, std::int32_t rate) {
    const long double divisor = static_cast<long double>(adjustment) * static_cast<long double>(rate);
    return truncate_x87(static_cast<long double>(frequency) / divisor);
}

std::int64_t x87_scale_cycles(std::int64_t cycles, double scale) {
    return truncate_x87(static_cast<long double>(cycles) * static_cast<long double>(scale));
}

// Main 005504D0 / Server 0054FFE0 round the reciprocal before reading the rate.
std::uint32_t x87_chassis_ticks(const volatile float& step, std::int32_t (__cdecl* task_rate)()) {
    const volatile float reciprocal = static_cast<float>(1.0L / step);
    const auto rate = task_rate();
    const auto ticks = static_cast<long double>(reciprocal) / rate + 0.5L;
    return static_cast<std::uint32_t>(truncate_x87(ticks));
}

double x87_milliseconds_per_cycle(std::int64_t frequency) {
    return static_cast<double>(1000.0L / static_cast<long double>(frequency));
}

float x87_feedback_sample(float count, std::int32_t rate) {
    const auto cycles = static_cast<long double>(rate);
    return static_cast<float>(count / (cycles + cycles));
}

float x87_feedback_start(std::int32_t rate) {
    return static_cast<float>(static_cast<long double>(rate) * 60.0L);
}

// Main 005F7846 and Server 005F7356 use these same extended calculations.
void x87_update_feedback(volatile float& count, volatile float& average, volatile float& previous,
                         const volatile float& adjustment, float sample, std::int32_t rate,
                         std::int32_t measured, float& next_adjustment) {
    const long double window = static_cast<long double>(rate) * 60.0L;
    const long double change = average / window;
    count = static_cast<float>((static_cast<long double>(count) - sample) + measured);
    const long double remaining = static_cast<long double>(average) - change;
    average = static_cast<float>(adjustment + remaining);

    const long double proportional = static_cast<long double>(sample) * -0.01f;
    const long double difference = static_cast<long double>(sample) - previous;
    previous = sample;
    next_adjustment = static_cast<float>((proportional - difference * 0.3f) + change);
}
#else
std::uint64_t select_cpu_sample(const std::uint64_t (&samples)[11]) {
    std::int32_t rank[11]{};
    for (std::int32_t current = 0; current < 11; ++current) {
        for (std::int32_t other = 0; other < 11; ++other) {
            if (current != other) {
                rank[current] += samples[current] < samples[other] ? -1 :
                                 samples[current] > samples[other] ? 1 : 0;
            }
        }
    }
    std::int32_t smallest = 11;
    std::int32_t selected = 0;
    for (std::int32_t current = 0; current < 11; ++current) {
        if (rank[current] == 0) {
            return samples[current];
        }
        const std::int32_t magnitude = rank[current] < 0 ? -rank[current] : rank[current];
        if (magnitude < smallest) {
            smallest = magnitude;
            selected = current;
        }
    }
    return samples[selected];
}
#endif

}
