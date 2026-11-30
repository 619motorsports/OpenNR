#include "embedded_car_interface.h"
#include "game_server_frame_decode.h"
#include "menus/audio_backend_dispatch.h"
#include "network/model_auxiliary_math.h"

#if !defined(NR2003_EXTENDED_X87)
#error Car sample integration requires the extended x87 rule.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr2003::core {
namespace {
using network::auxiliary_fp::add_float;
using network::auxiliary_fp::field;
using network::auxiliary_fp::multiply_float;

// Main 006EA44C / Server 006E944C both contain the float word 3F000000.
constexpr float half_step = 0.5f;

// Direct memory operands keep Clang from staging binary32 values through
// scratch slots.
long double read_float(const volatile void *base, unsigned offset = 0) {
  long double value;
  __asm__ volatile("flds %1"
                   : "=t"(value)
                   : "m"(field<float>(base, offset)->value));
  return value;
}

void store_float(volatile void *base, unsigned offset, long double value) {
  __asm__ volatile("fstps %0"
                   : "=m"(field<float>(base, offset)->value)
                   : "t"(value)
                   : "st");
}

void sum_vector(void *output, const void *left, const void *right) {
  // Load and add all three lanes before the first store, including when output
  // aliases an input.
  const auto x = add_float(read_float(left, 0), right, 0);
  const auto y = add_float(read_float(left, 4), right, 4);
  const auto z = add_float(read_float(left, 8), right, 8);
  store_float(output, 0, x);
  store_float(output, 4, y);
  store_float(output, 8, z);
}

void scale_vector_reloading_step(void *output, const void *input,
                                 const volatile void *step) {
  for (unsigned lane = 0; lane != 12; lane += 4) {
    store_float(output, lane, multiply_float(read_float(step), input, lane));
  }
}

void integrate_velocity_samples(std::uint8_t *car, const volatile void *step,
                                float (&delta)[3]) {
  scale_vector_reloading_step(delta, car + 0x160, step);
  sum_vector(car + 0x13c, car + 0x130, delta);
  scale_vector_reloading_step(delta, car + 0x16c, step);
  sum_vector(car + 0x154, car + 0x148, delta);
}

void integrate_orientation(std::uint8_t *car, const float (&angular_step)[3]) {
  float derivative[4];
  auto *const base = car + 0x7c;
  auto *const integrated = car + 0x114;
  network::auxiliary_quaternion_delta_005f7150(derivative, base, angular_step);
  for (unsigned lane = 0; lane != 16; lane += 4) {
    store_float(integrated, lane,
                add_float(read_float(derivative, lane), base, lane));
  }
  network::normalize_auxiliary_quaternion_005f6ff0(integrated);
  write_track_quaternion_matrix_005f6e40(car + 0xf0, integrated);
}

// Main 005F6290 / Server 005F5DA0: transform into actual local scratch, then
// forward the transform's EAX. On its non-alias branch EAX is the input, not
// scratch.
void *rebuild_sample_motion(std::uint8_t *car) {
  const auto scale = read_float(car, 0x188);
  for (unsigned lane = 0; lane != 12; lane += 4) {
    store_float(car, 0xa4 + lane, multiply_float(scale, car, 0x13c + lane));
  }
  float transformed[3];
  const std::uint32_t result = menus::transform_listener_vector_005f6dc0(
      transformed, reinterpret_cast<const float *>(car + 0xf0),
      reinterpret_cast<const float *>(car + 0x154));
  for (unsigned lane = 0; lane != 12; lane += 4) {
    store_float(
        car, 0x124 + lane,
        multiply_float(read_float(transformed, lane), car, 0x18c + lane));
  }
  return reinterpret_cast<void *>(result);
}
} // namespace

// Shared owner for Main 005F60C0 and Server 005F5BD0.
void *__cdecl advance_car_samples_005f60c0(void *object, std::uint32_t step) {
  auto *const car = static_cast<std::uint8_t *>(object);
  float delta[3];
  integrate_velocity_samples(car, &step, delta);
  scale_vector_reloading_step(delta, car + 0x0c, &step);
  sum_vector(car + 0x98, car, delta);

  const auto angular_scale = multiply_float(read_float(&step), &half_step);
  for (unsigned lane = 0; lane != 12; lane += 4) {
    store_float(delta, lane, multiply_float(angular_scale, car, 0x8c + lane));
  }
  integrate_orientation(car, delta);
  return rebuild_sample_motion(car);
}

// Shared owner for Main 005F6320 and Server 005F5E30.
void *__cdecl apply_car_samples_005f6320(void *object, std::uint32_t step) {
  auto *const car = static_cast<std::uint8_t *>(object);
  store_float(&step, 0, multiply_float(read_float(&step), &half_step));
  float delta[3];
  integrate_velocity_samples(car, &step, delta);
  sum_vector(delta, car + 0x0c, car + 0xa4);
  for (unsigned lane = 0; lane != 12; lane += 4) {
    store_float(delta, lane, multiply_float(read_float(delta, lane), &step));
  }
  sum_vector(car + 0x98, car, delta);

  sum_vector(delta, car + 0x8c, car + 0x124);
  const auto angular_scale = multiply_float(read_float(&step), &half_step);
  for (unsigned lane = 0; lane != 12; lane += 4) {
    auto component = read_float(delta, lane);
    // The native multiply takes the component in ST(0) and the live scale in
    // ST(1).
    __asm__ volatile("fmul %%st(1), %%st"
                     : "+t"(component)
                     : "u"(angular_scale));
    store_float(delta, lane, component);
  }
  integrate_orientation(car, delta);
  rebuild_sample_motion(car);
  for (unsigned offset = 0x160; offset != 0x178; offset += 4) {
    field<std::uint32_t>(car, offset)->value = 0;
  }
  return nullptr;
}
} // namespace nr2003::core
