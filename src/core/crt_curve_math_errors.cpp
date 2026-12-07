#include "../platform/msvc_alias.h"
#include "crt_curve_math.h"
#include "network/crt_thread.h"

#include <cstddef>

namespace nr2003::core {

// NR2003.exe 006CD539..006CD55D.
const char *__cdecl crt_math_name_006cd539(std::int32_t operation) {
  for (const auto &entry : crt_math_names_0075d488)
    if (entry.operation == operation)
      return entry.name;
  return nullptr;
}

// NR2003.exe 006CD55E..006CD58A.
std::int32_t __cdecl crt_math_error_type_006cd55e(std::uint8_t flags) {
  if (flags & 0x20)
    return 5;
  if (flags & 8)
    return 1;
  if (flags & 4)
    return 2;
  if (flags & 1)
    return 3;
  return (flags & 2) << 1;
}

// NR2003.exe 006CD489..006CD510.
double __cdecl crt_matherr_record_006cd489(std::int32_t type,
                                           std::int32_t operation, double first,
                                           double second, double result,
                                           std::uint32_t control) {
  struct MathError {
    std::int32_t type;
    const char *name;
    double first, second, result;
  };
  NR_ASSERT_LAYOUT_32((sizeof(MathError) == 32), "");
  NR_ASSERT_LAYOUT_32((offsetof(MathError, result) == 24), "");
  const auto *name = crt_math_name_006cd539(operation);
  if (name) {
    MathError error{type, name, first, second, result};
    crt_x87_control_006cd762(control, 0xFFFF);
    if (crt_x87_default_matherr_006d7206(&error) == 0)
      crt_x87_set_errno_006cd511(type);
    return error.result;
  }
  crt_x87_control_006cd762(control, 0xFFFF);
  crt_x87_set_errno_006cd511(type);
  return result;
}

// NR2003.exe 006CCDCE..006CCE21.
double __cdecl crt_quiet_nan_error_006ccdce(std::int32_t operation,
                                            double value,
                                            std::uint32_t control) {
  if (crt_x87_matherr_selector_00760470 == 0)
    return crt_matherr_record_006cd489(1, operation, value, 0.0, value,
                                       control);
  *thread_errno_006d0586() = 33;
  crt_x87_control_006cd762(control, 0xFFFF);
  return value;
}

// NR2003.exe 006CCE82..006CCF19.
double __cdecl crt_unary_math_error_006cce82(std::uint32_t flags,
                                             std::int32_t operation,
                                             double input, double result,
                                             std::uint32_t control) {
  if (crt_x87_handle_masked_006cd272(flags, &result, control) == 0) {
    alignas(4) std::uint8_t record[0x58]{};
    *reinterpret_cast<std::uint32_t *>(record + 0x38) &= 0xFFFFFFFEu;
    crt_x87_raise_record_006ccfbf(record, &control, flags, operation, &input,
                                  &result);
  }
  const auto type =
      crt_math_error_type_006cd55e(static_cast<std::uint8_t>(flags));
  if (crt_x87_matherr_selector_00760470 == 0 && type != 0)
    return crt_matherr_record_006cd489(type, operation, input, 0.0, result,
                                       control);
  crt_x87_set_errno_006cd511(type);
  crt_x87_control_006cd762(control, 0xFFFF);
  return result;
}

} // namespace nr2003::core
