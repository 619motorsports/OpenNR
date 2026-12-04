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

// NR2003.exe 0x006D6F89 (_fptostr).
void __cdecl crt_round_float_digits_006d6f89(char *buffer, std::int32_t digits,
                                             void *info_ptr) {
  auto *const info = static_cast<FloatDigits *>(info_ptr);
  const char *src = info->mantissa;
  char *dst = buffer + 1;
  buffer[0] = '0';

  std::int32_t remaining = digits;
  if (remaining > 0) {
    while (remaining > 0) {
      if (*src != '\0') {
        *dst++ = *src++;
      } else {
        *dst++ = '0';
      }
      --remaining;
    }
  }
  *dst = '\0';

  if (remaining >= 0 && *src >= '5') {
    char *p = dst - 1;
    while (*p == '9') {
      *p = '0';
      --p;
    }
    ++(*p);
  }

  if (buffer[0] == '1') {
    ++info->decpt;
  } else {
    const std::uint32_t len = crt_strlen_006cbb00(buffer + 1) + 1U;
    crt_move_006c5390(buffer, buffer + 1, len);
  }
}

} // namespace nr2003::core
