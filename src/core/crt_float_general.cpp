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

// NR2003.exe 0x006CBF86 (_cftog).
void __cdecl crt_float_general_006cbf86(const double *value, char *buffer,
                                        std::int32_t precision,
                                        std::int32_t uppercase) {
  char scratch[24];
  FloatDigits digits{};
  crt_float_digits_006d7000(*value, &digits, scratch);
  const std::int32_t prev_exp = digits.decpt - 1;
  char *const text = buffer + ((digits.sign == '-') ? 1 : 0);
  crt_round_float_digits_006d6f89(text, precision, &digits);
  const std::int32_t exp = digits.decpt - 1;
  if (exp < -4 || exp >= precision) {
    crt_write_float_exponent_006cbdc8(buffer, precision, uppercase, &digits, 1);
  } else {
    if (prev_exp < exp) {
      char *end = text;
      while (*end != '\0')
        ++end;
      if (end > text)
        end[-1] = '\0';
    }
    crt_write_float_fixed_006cbedf(buffer, precision, &digits, 1);
  }
}

} // namespace nr2003::core
