#include "crt_floor.h"
#include "crt_math_startup.h"

#include <cmath>
#include <cstring>

namespace nr2003::core {

// NR2003.exe 006C503F..006C510D (floor).
double __cdecl crt_floor_006c503f(double value) {
  const auto control = static_cast<std::uint32_t>(crt_x87_control_006cd762(
      *reinterpret_cast<volatile std::uint32_t *>(crt_floor_control_0075cbb0),
      0xFFFF));
  std::uint64_t bits{};
  std::memcpy(&bits, &value, sizeof(bits));
  if ((bits & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL) {
    const double normalized = value;
    const auto type = crt_special_type_006cd62a(normalized);
    if (type > 0 && type <= 2) {
      crt_x87_control_006cd762(control, 0xFFFF);
      return value;
    }
    if (type == 3) {
      return crt_quiet_nan_error_006ccdce(11, normalized, control);
    }
    const double result = value + crt_fdiv_limit_006ffa70;
    return crt_unary_math_error_006cce82(8, 11, normalized, result, control);
  }
  const double rounded = crt_round_x87_006cd58b(value);
  if (rounded == value || std::isnan(rounded) || (control & 0x20U) != 0U) {
    crt_x87_control_006cd762(control, 0xFFFF);
    return rounded;
  }
  return crt_unary_math_error_006cce82(0x10, 11, value, rounded, control);
}

} // namespace nr2003::core
