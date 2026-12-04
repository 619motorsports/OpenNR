#include "crt_x87.h"
#include <cstring>
#include "crt_x87_acos.h"

// === src/core/crt_x87_classifier.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006CFF08: binary64 exponent classifier.
std::uint32_t __cdecl crt_x87_classify_006cff08(double value) {
  std::uint64_t bits{};
  std::memcpy(&bits, &value, sizeof(bits));

  const auto high = static_cast<std::uint32_t>(bits >> 32);
  const auto exponent = high & 0x7FF00000U;
  return exponent == 0x7FF00000U ? high : exponent;
}

} // namespace nr2003::core

// === src/core/crt_x87_engines.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006C6D5D: legacy x87 _CIsin kernel (retained for link compatibility; callers use std::sin).
void __cdecl crt_x87_sin_006c6d5d() {}

// NR2003.exe 0x006C6E0D: legacy x87 _CIcos kernel (retained for link compatibility; callers use std::cos).
void __cdecl crt_x87_cos_006c6e0d() {}

// NR2003.exe 0x006C6EBD: legacy x87 _CIsqrt kernel (retained for link compatibility; callers use std::sqrt).
void __cdecl crt_x87_sqrt_006c6ebd() {}

} // namespace nr2003::core

// === src/core/crt_x87_acos_data.cpp ===
namespace nr2003::core {
char crt_x87_name_acos_0075cc80[5] = "acos";
}

// === src/core/crt_x87_data.cpp ===
namespace nr2003::core {

const std::uint32_t crt_x87_one_006fff80[2] = {0x00000000U, 0x3FF00000U};
const std::uint16_t crt_x87_control_006fff88 = 0x027FU;
const std::uint8_t crt_x87_period_006fff8a[10] = {0x35, 0xC2, 0x68, 0x21, 0xA2, 0xDA, 0x0F, 0xC9, 0x3E, 0x40};
std::uint8_t crt_x87_nan_0075d5a0[10] = {0, 0, 0, 0, 0, 0, 0, 0xC0, 0xFF, 0xFF};
char crt_x87_name_sin_0075cc40[16] = "sin";
char crt_x87_name_cos_0075cc50[16] = "cos";
char crt_x87_name_sqrt_0075cc60[16] = "sqrt";

} // namespace nr2003::core
