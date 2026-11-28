#pragma once

#include "x87_trig.h"
#include <cstdint>

namespace nr2003::core {

__attribute__((always_inline)) inline void normalize_vector_x87(
    volatile float* values, const volatile float& threshold, const volatile float& one) {
#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)
    const long double z = values[2];
    const long double y = values[1];
    const long double x = values[0];
    const long double xx = x * x;
    const long double yy = y * y;
    const long double xy = xx + yy;
    const long double zz = z * z;
    const long double length = __builtin_elementwise_sqrt(xy + zz);
    const long double magnitude = __builtin_fabsl(length);
    const long double limit = threshold;
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(limit), "u"(magnitude) : "st", "st(1)");
    if ((status & 0x4100u) == 0) {
        values[0] = 1.0f;
        values[1] = 0.0f;
        values[2] = 0.0f;
        return;
    }
    const long double reciprocal = static_cast<long double>(one) / length;
    values[0] = static_cast<float>(reciprocal * values[0]);
    values[1] = static_cast<float>(reciprocal * values[1]);
    values[2] = static_cast<float>(reciprocal * values[2]);
}

} // namespace nr2003::core
