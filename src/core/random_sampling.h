#pragma once

#include "x87_trig.h"
#include <cstdint>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr2003::core::random_sampling {
using Seeds = volatile std::uint32_t[2];

inline void seed(Seeds& seeds, std::int32_t value, std::uint32_t stream) {
    seeds[stream < 2 ? stream : 0] = static_cast<std::uint32_t>(value);
}

inline std::uint32_t next(Seeds& seeds, std::uint32_t stream) {
    auto& state = seeds[stream < 2 ? stream : 0];
    const auto value = state * 1664525u + 1013904223u;
    state = value;
    return value;
}

inline double uniform(Seeds& seeds, std::uint32_t stream) {
    const auto odd = (next(seeds, stream) & 0x7ffffffeu) | 1u;
    return static_cast<std::int32_t>(odd) * 0x1p-31;
}

inline long double normal(Seeds& seeds, std::uint32_t stream) {
    for (;;) {
        const double u = uniform(seeds, stream);
        const long double v = uniform(seeds, stream);
        const long double sample = ((v - 0.5L) / u) * 0x1.b72cd3f387a1ap+0L;
        const long double square = sample * sample;
        if (square <= 5.0L - u * 0x1.48b5e3c42c8cap+2L ||
            square <= -4.0L * binding_log(u)) {
            return sample;
        }
    }
}
} // namespace nr2003::core::random_sampling
