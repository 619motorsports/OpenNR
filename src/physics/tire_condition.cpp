#include "tire_condition.h"
#include "../core/crt_curve_math.h"

#include <cstdint>
#include <cstring>

namespace nr::physics {

float track_tire_wear_loss = 0.2f;
float track_tire_wear_exp = 1.0f;

// Main 005100A0 and 005100B0 read the current tuning values.
__declspec(noinline) float __cdecl get_tire_wear_loss() {
  return static_cast<const volatile float &>(track_tire_wear_loss);
}

__declspec(noinline) float __cdecl get_tire_wear_exp() {
  return static_cast<const volatile float &>(track_tire_wear_exp);
}

// NR2003.exe 0x0054EF10.
float __cdecl tire_wear_grip(float wear) {
  const float exp = get_tire_wear_exp();
  const float powered = static_cast<float>(
      nr2003::core::crt_pow_double(static_cast<double>(wear),
                                   static_cast<double>(exp)));
  return 1.0f - get_tire_wear_loss() * powered;
}

// NR2003.exe 0x0052EF90.
void __fastcall compute_tire_condition(void *car) {
  auto *const bytes = static_cast<std::uint8_t *>(car);
  auto read_f32 = [bytes](std::size_t off) {
    float v{};
    std::memcpy(&v, bytes + off, sizeof(v));
    return v;
  };
  auto write_f32 = [bytes](std::size_t off, float v) {
    std::memcpy(bytes + off, &v, sizeof(v));
  };

  float wear =
      (read_f32(0x1cba) + read_f32(0x1cb6) + read_f32(0x1cb2) +
       read_f32(0x1cae)) *
      0.25f;
  if (wear < 0.0f)
    wear = 0.0f;
  write_f32(0x1cfa, tire_wear_grip(wear));
  write_f32(0x1cfe, read_f32(0x1d62) * read_f32(0x1d6a));
  write_f32(0x1d02, read_f32(0x1d66) * read_f32(0x1d6e));
  write_f32(0x1d06, read_f32(0x1d6e) * read_f32(0x1d6a));
}

} // namespace nr::physics
