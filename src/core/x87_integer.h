#pragma once

#include <cmath>
#include <cstdint>
#include <limits>

#if (defined(__i386__) || defined(__x86_64__)) && (!defined(_WIN32) || defined(NR2003_EXTENDED_X87))
static_assert(__LDBL_MANT_DIG__ == 64);
#endif

namespace nr2003::core {

__attribute__((always_inline)) inline std::int64_t binding_truncate_integer(long double value) {
    // Matches x87 fistpll with round-toward-zero: out-of-range / NaN / Inf yields INT64_MIN.
    // Do NOT call std::trunc(long double): Clang -mlong-double-80 passes a 10-byte x86_fp80
    // while Windows UCRT _truncl expects an 8-byte IEEE-754 double.
    // static_cast<std::int64_t>(value) already truncates toward zero via x87 fistp qword.
    constexpr long double kMinInt64 = -9223372036854775808.0L;
    constexpr long double kMaxInt64PlusOne = 9223372036854775808.0L;
    if (!std::isfinite(value) || value < kMinInt64 || value >= kMaxInt64PlusOne) {
        return (std::numeric_limits<std::int64_t>::min)();
    }
    return static_cast<std::int64_t>(value);
}

__attribute__((always_inline)) inline void binding_store_rounded_integer(volatile std::uint32_t& word, long double value) {
    // Matches x87 fistpl using the current rounding mode: out-of-range / NaN / Inf yields 0x80000000.
    // Do NOT call std::rint(long double): Clang -mlong-double-80 passes a 10-byte x86_fp80
    // while Windows UCRT _rintl expects an 8-byte IEEE-754 double.
    // Narrow to double before std::rint so UCRT rint(double) receives the expected 8-byte ABI;
    // all int32 values (-2^31..2^31-1) are exact in IEEE-754 binary64 (53-bit significand).
    constexpr double kMinInt32 = -2147483648.0;
    constexpr double kMaxInt32 = 2147483647.0;
    if (!std::isfinite(value)) {
        word = 0x80000000u;
        return;
    }
    const double rounded = std::rint(static_cast<double>(value));
    if (!(rounded >= kMinInt32 && rounded <= kMaxInt32)) {
        word = 0x80000000u;
        return;
    }
    word = static_cast<std::uint32_t>(static_cast<std::int32_t>(rounded));
}

}
