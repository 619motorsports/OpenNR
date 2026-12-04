#pragma once

#include <cmath>
#include <cstdint>
#include <limits>

static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr2003::core {

__attribute__((always_inline)) inline std::int64_t binding_truncate_integer(long double value) {
    // Matches x87 fistpll with round-toward-zero: out-of-range / NaN / Inf yields INT64_MIN.
    constexpr long double kMinInt64 = -9223372036854775808.0L;
    constexpr long double kMaxInt64PlusOne = 9223372036854775808.0L;
    if (!std::isfinite(value) || value < kMinInt64 || value >= kMaxInt64PlusOne) {
        return (std::numeric_limits<std::int64_t>::min)();
    }
    return static_cast<std::int64_t>(std::trunc(value));
}

__attribute__((always_inline)) inline void binding_store_rounded_integer(volatile std::uint32_t& word, long double value) {
    // Matches x87 fistpl using the current rounding mode: out-of-range / NaN / Inf yields 0x80000000.
    constexpr long double kMinInt32 = -2147483648.0L;
    constexpr long double kMaxInt32 = 2147483647.0L;
    if (!std::isfinite(value)) {
        word = 0x80000000u;
        return;
    }
    const long double rounded = std::rint(value);
    if (rounded < kMinInt32 || rounded > kMaxInt32) {
        word = 0x80000000u;
        return;
    }
    word = static_cast<std::uint32_t>(static_cast<std::int32_t>(rounded));
}

}
