#include "crt_float_producer.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 0x006D962A (__multtenpow12).
void __cdecl crt_scale_extended_006d962a(void *value, std::int32_t power,
                                         std::int32_t keep_low) {
  if (power == 0)
    return;

  const auto *table =
      reinterpret_cast<const std::uint8_t *>(crt_positive_powers_007604c0);
  if (power < 0) {
    power = -power;
    table =
        reinterpret_cast<const std::uint8_t *>(crt_negative_powers_00760620);
  }
  table -= 0x60;

  if (keep_low == 0) {
    *reinterpret_cast<std::uint16_t *>(value) = 0;
  }

  while (power != 0) {
    table += 0x54;
    const std::int32_t digit = power & 7;
    power >>= 3;
    if (digit != 0) {
      const std::uint8_t *entry = table + digit * 12;
      std::uint8_t adjusted[12];
      const std::uint16_t low_word =
          *reinterpret_cast<const std::uint16_t *>(entry);
      if (low_word >= 0x8000U) {
        std::memcpy(adjusted, entry, sizeof(adjusted));
        --(*reinterpret_cast<std::uint32_t *>(adjusted + 2));
        entry = adjusted;
      }
      crt_multiply_extended_006d940a(value, entry);
    }
  }
}

} // namespace nr2003::core
