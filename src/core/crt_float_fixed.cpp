#include "crt_float_entries.h"

namespace nr2003::core {

namespace {
struct FloatDigits {
  std::int32_t sign;
  std::int32_t decpt;
  std::int32_t flag;
  char *mantissa;
};
} // namespace

// NR2003.exe 0x006CBE8A (_cftof).
char *__cdecl crt_float_fixed_006cbe8a(const double *value, char *buffer,
                                       std::int32_t precision) {
  char scratch[24];
  FloatDigits digits{};
  crt_float_digits_006d7000(*value, &digits, scratch);
  const std::int32_t sign_offset = (digits.sign == '-') ? 1 : 0;
  crt_round_float_digits_006d6f89(buffer + sign_offset,
                                  digits.decpt + precision, &digits);
  crt_write_float_fixed_006cbedf(buffer, precision, &digits, 0);
  return buffer;
}

} // namespace nr2003::core
