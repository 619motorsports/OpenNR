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

// NR2003.exe 0x006CBEDF (_cftof2).
void __cdecl crt_write_float_fixed_006cbedf(char *buffer,
                                            std::int32_t precision,
                                            void *info_ptr,
                                            std::int32_t from_general) {
  auto *const info = static_cast<FloatDigits *>(info_ptr);
  const bool g_fmt = (static_cast<std::uint8_t>(from_general) != 0);
  if (g_fmt && (info->decpt - 1) == precision) {
    const std::int32_t sign_off = (info->sign == '-') ? 1 : 0;
    char *tail = buffer + sign_off + (info->decpt - 1);
    tail[0] = '0';
    tail[1] = '\0';
  }

  char *p = buffer;
  if (info->sign == '-') {
    *p++ = '-';
  }

  if (info->decpt <= 0) {
    crt_shift_float_text_006cc06a(p, 1);
    *p++ = '0';
  } else {
    p += info->decpt;
  }

  if (precision > 0) {
    crt_shift_float_text_006cc06a(p, 1);
    *p++ = crt_decimal_point_0075d460;
    if (info->decpt < 0) {
      const std::int32_t neg_decpt = -info->decpt;
      const std::int32_t zeros =
          (g_fmt || precision >= neg_decpt) ? neg_decpt : precision;
      crt_shift_float_text_006cc06a(p, zeros);
      crt_fill_006d5d40(p, '0', static_cast<std::uint32_t>(zeros));
    }
  }
}

} // namespace nr2003::core
