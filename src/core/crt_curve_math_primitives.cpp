#include "crt_curve_math.h"

#include <cmath>
#include <cstring>
#include <limits>

#if !defined(NR2003_SERVER_FOREGROUND)
#include "task_clock_math.h"

namespace nr2003::core {

// NR2003.exe 006CD62A..006CD683.
std::int32_t __cdecl crt_special_type_006cd62a(double value) {
  std::uint64_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  const auto high = static_cast<std::uint32_t>(bits >> 32);
  const auto low = static_cast<std::uint32_t>(bits);
  if (high == 0x7FF00000U && low == 0U)
    return 1;
  if (high == 0xFFF00000U && low == 0U)
    return 2;
  if ((high & 0x7FF80000U) == 0x7FF80000U)
    return 3;
  if ((high & 0x7FF80000U) == 0x7FF00000U && ((high & 0x7FFFFU) || low))
    return 4;
  return 0;
}

// NR2003.exe 006C75E6..006C7606.
double __cdecl crt_copy_sign_006c75e6(double number, double sign) {
  std::uint64_t magnitude, sign_bits;
  std::memcpy(&magnitude, &number, sizeof(magnitude));
  std::memcpy(&sign_bits, &sign, sizeof(sign_bits));
  magnitude =
      (magnitude & 0x7FFFFFFFFFFFFFFFULL) | (sign_bits & 0x8000000000000000ULL);
  std::memcpy(&number, &magnitude, sizeof(number));
  return number;
}

// NR2003.exe 006CD58B..006CD59C. Round to integral double under the live rounding mode.
double __cdecl crt_round_x87_006cd58b(double value) {
  return std::rint(value);
}

// Truncate double toward zero to int64, matching _ftol out-of-range/NaN semantics.
std::int64_t __cdecl crt_ftol_double(double value) {
  constexpr double kMinInt64 = -9223372036854775808.0;
  constexpr double kMaxInt64PlusOne = 9223372036854775808.0;
  if (!std::isfinite(value) || value < kMinInt64 || value >= kMaxInt64PlusOne) {
    return (std::numeric_limits<std::int64_t>::min)();
  }
  return static_cast<std::int64_t>(value);
}

} // namespace nr2003::core
#else

namespace nr2003::server {

// server.exe 006CD09B..006CD0AC. Round to integral double under the live rounding mode.
double __cdecl crt_round_x87_006cd09b(double value) {
  return std::rint(value);
}

// server.exe 006CD13A..006CD193: classify binary64 without an x87 load.
std::int32_t __cdecl crt_special_type_006cd13a(double value) {
  std::uint64_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  const auto high = static_cast<std::uint32_t>(bits >> 32);
  const auto low = static_cast<std::uint32_t>(bits);
  if (high == 0x7FF00000U && low == 0U)
    return 1;
  if (high == 0xFFF00000U && low == 0U)
    return 2;
  if ((high & 0x7FF80000U) == 0x7FF80000U)
    return 3;
  if ((high & 0x7FF80000U) == 0x7FF00000U && ((high & 0x7FFFFU) || low))
    return 4;
  return 0;
}

} // namespace nr2003::server
#endif
