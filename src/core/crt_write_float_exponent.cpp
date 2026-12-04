#include "crt_float_backends.h"

namespace nr2003::core {

namespace {
struct FloatDigits {
  std::int32_t sign;
  std::int32_t decpt;
  std::int32_t flag;
  char *mantissa;
};
} // namespace

// NR2003.exe 0x006CBDC8 (_cftoe2).
void __cdecl crt_write_float_exponent_006cbdc8(char *buffer,
                                               std::int32_t precision,
                                               std::int32_t uppercase,
                                               void *info_ptr,
                                               std::int32_t from_general) {
  auto *const info = static_cast<FloatDigits *>(info_ptr);
  const bool g_fmt = (static_cast<std::uint8_t>(from_general) != 0);
  if (g_fmt) {
    const std::int32_t sign_off = (info->sign == '-') ? 1 : 0;
    crt_shift_float_text_006cc06a(buffer + sign_off, (precision > 0) ? 1 : 0);
  }

  char *p = buffer;
  if (info->sign == '-') {
    *p++ = '-';
  }
  if (precision > 0) {
    p[0] = p[1];
    p[1] = crt_decimal_point_0075d460;
    ++p;
  }

  char *exp_ptr = p + precision + (g_fmt ? 0 : 1);
  crt_strcpy_006d3a20(exp_ptr, crt_float_exponent_template_006ffdd8);
  if (uppercase != 0) {
    exp_ptr[0] = 'E';
  }

  ++exp_ptr;
  if (info->mantissa[0] != '0') {
    std::int32_t exp = info->decpt - 1;
    if (exp < 0) {
      exp = -exp;
      exp_ptr[0] = '-';
    }
    ++exp_ptr;
    if (exp >= 100) {
      exp_ptr[0] = static_cast<char>(exp_ptr[0] + (exp / 100));
      exp %= 100;
    }
    ++exp_ptr;
    if (exp >= 10) {
      exp_ptr[0] = static_cast<char>(exp_ptr[0] + (exp / 10));
      exp %= 10;
    }
    exp_ptr[1] = static_cast<char>(exp_ptr[1] + exp);
  }
}

} // namespace nr2003::core
