#include "coefficient_table.h"
#include "suspension_condition.h"

#include <cstdint>

namespace nr::physics {

namespace {
#pragma pack(push, 1)
template <class T> struct Unaligned {
  T value;
};
#pragma pack(pop)

volatile float &float_field(void *base, std::uintptr_t offset) {
  return reinterpret_cast<volatile Unaligned<float> *>(
             reinterpret_cast<std::uintptr_t>(base) + offset)
      ->value;
}
} // namespace

// NR2003.exe 0x0052F020. Computes suspension wear products and condition factors.
void __fastcall compute_suspension_condition(void *car) {
  const float a = float_field(car, 0x1d72);
  const float b = float_field(car, 0x1d76);
  const float c = float_field(car, 0x1d7a);
  const float d = float_field(car, 0x1d7e);

  const double ac = static_cast<double>(a) * c;
  const double bd = static_cast<double>(b) * d;
  const double dc = static_cast<double>(d) * c;
  const double ba = static_cast<double>(b) * a;

  float_field(car, 0x1d1a) = static_cast<float>(ac);
  float_field(car, 0x1d1e) = static_cast<float>(bd);
  float_field(car, 0x1d26) = static_cast<float>(dc);
  float_field(car, 0x1d22) = static_cast<float>(ba);

  const auto *coeffs =
      reinterpret_cast<const std::uint8_t *>(coefficient_records_0074aa70);
  const float coeff_front = *reinterpret_cast<const float *>(coeffs + 0x2b0);
  const float coeff_rear = *reinterpret_cast<const float *>(coeffs + 0x2c8);

  float_field(car, 0x18e6) = static_cast<float>((1.0 - ba) * coeff_front);
  float_field(car, 0x18ea) = static_cast<float>((1.0 - ac) * coeff_rear);
}

} // namespace nr::physics
