#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "../physics/pit_lane_query.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reactions.h"
#include "pit_stall_entry.h"
#include "vehicle_state_startup.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

NR_ASSERT_X87_80();

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

// The binding declares void, but 00516D3A returns an extended result in ST0.
long double __cdecl stop_pair_wrap(std::uint32_t, std::uint32_t) NR_MSVC_ALIAS(
    "?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
long double __cdecl pit_stall_random(std::uint32_t) NR_MSVC_ALIAS(
    "?random_uniform_005f56b0@core@nr2003@@YAXI@Z");

extern "C" __declspec(noinline) void __cdecl
nr2003_main_finish_pit_stall(std::uint8_t *car, const PitStallOutputs *outputs,
                             float *original_argument_home) {
  finish_pit_stall(
      car, outputs, original_argument_home,
      reinterpret_cast<std::uint8_t *const volatile *>(
          track_initial_rows_0074bb5c),
      [](std::uint8_t *lane) {
        return reinterpret_cast<TrackPitSelection *>(lane)->flag_004fffa0();
      },
      pit_stall_random);
}

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
NR_ASSERT_LAYOUT_32((sizeof(void *) == sizeof(Word)), "");

#ifdef _WIN32
template <class T> struct [[gnu::packed, gnu::may_alias]] Cell {
#else
template <class T> struct [[gnu::may_alias]] Cell {
#endif
  T value;
};

template <class T> volatile T &field(Byte *base, Word offset = 0) {
  return reinterpret_cast<volatile Cell<T> *>(base + offset)->value;
}

template <Word Bits>
constexpr float stock_float = __builtin_bit_cast(float, Bits);
constexpr auto zero = stock_float<0x00000000>;
constexpr auto one = stock_float<0x3f800000>;
constexpr auto gap_weight = stock_float<0x40800000>;
constexpr auto correction_weight = stock_float<0x42900000>;
constexpr auto gap_maximum = stock_float<0x40a00000>;
constexpr auto correction_maximum = stock_float<0x40c00000>;
constexpr auto correction_scale = stock_float<0x3f8b61fe>;
constexpr auto gap_scale = stock_float<0x3d9adea8>;
constexpr auto adjustment_scale = stock_float<0x40400000>;
constexpr auto stop_limit = stock_float<0x412ccccd>;

Byte *__thiscall begin_stop_00527b20(Byte *, Byte *car) {
  const auto row = field<Word>(field<Byte *>(car, 0x21e8));
  auto *const path = field<Byte *>(track_initial_rows_0074bb5c, row * 4u);
  const auto position = field<Word>(car, 0x186a);
  field<Byte *>(car, 0x13bb) = path;
  const auto lateral = field<Word>(car, 0x1886);
  field<Word>(car, 0x1b54) = position;
  const auto heading = field<Word>(car, 0x18aa);
  field<Word>(car, 0x1b50) = lateral;
  field<Word>(car, 0x1b58) = heading;
  return car;
}
} // namespace

void __thiscall no_action_005296b0(Byte *, Word) {}
Word __thiscall zero_005296c0(Byte *) { return 0; }

// Resolve the path through overlay +0x4c, then call its corresponding slot.
// Calling through a void-returning function pointer preserves ST0 when the
// underlying path slot returns a floating-point value.
namespace {
Byte *resolve_stop_path(Byte *self, Byte *car) {
  auto *const vtable = field<Byte *>(self);
  return field<Byte *(__thiscall *)(Byte *, Byte *)>(vtable, 0x4c)(self, car);
}
} // namespace

void __thiscall forward_00526740(Byte *self, Byte *car, Word a, Word b, Word c,
                                 Word d) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word, Word, Word, Word)>(
      field<Byte *>(path), 0x0c)(path, car, a, b, c, d);
}
void __thiscall forward_00526770(Byte *self, Byte *car, Word a, Word b, Word c,
                                 Word d) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word, Word, Word, Word)>(
      field<Byte *>(path), 0x10)(path, car, a, b, c, d);
}
void __thiscall forward_00526800(Byte *self, Byte *car, Word a, Word b, Word c,
                                 Word d) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word, Word, Word, Word)>(
      field<Byte *>(path), 0x14)(path, car, a, b, c, d);
}
void __thiscall forward_00526830(Byte *self, Byte *car, Word a, Word b,
                                 Word c) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word, Word, Word)>(
      field<Byte *>(path), 0x18)(path, car, a, b, c);
}
void __thiscall forward_00526860(Byte *self, Byte *car, Word a) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word)>(field<Byte *>(path),
                                                  0x1c)(path, car, a);
}
void __thiscall forward_005268c0(Byte *self, Byte *car, Word a, Word b) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word, Word)>(field<Byte *>(path),
                                                        0x38)(path, car, a, b);
}
void __thiscall forward_005268f0(Byte *self, Byte *car, Word a) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word)>(field<Byte *>(path),
                                                  0x3c)(path, car, a);
}
void __thiscall forward_00526910(Byte *self, Byte *car, Word a) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word)>(field<Byte *>(path),
                                                  0x40)(path, car, a);
}
void __thiscall forward_00526930(Byte *self, Byte *car, Word a, Word b,
                                 Word c) {
  auto *const path = resolve_stop_path(self, car);
  field<void(__thiscall *)(Byte *, Byte *, Word, Word, Word)>(
      field<Byte *>(path), 0x48)(path, car, a, b, c);
}

namespace {

long double __thiscall stop_lateral_00527b60(Byte *, Byte *car, Word, Word,
                                             Word) {
  return binding_load_float(field<float>(car, 0x1b50));
}

long double __thiscall zero_00527b70(Byte *, Word, Word) {
  return binding_load_float(zero);
}
long double __thiscall zero_00527b80(Byte *, Word, Word) {
  return binding_load_float(zero);
}
void __thiscall no_action_00527b90(Byte *, Word) {}

void __thiscall stop_lateral_limits_00527ba0(Byte *, Byte *car, Byte *lateral,
                                             Byte *first, Byte *second) {
  field<Word>(lateral) = field<Word>(car, 0x1b50);
  field<Word>(first) = 0;
  field<Word>(second) = 0;
}

// Keep the live correction in ST0 while making its binary32 copy. Double it
// only when speed and gap have opposite strict signs, in the stock test order.
[[gnu::always_inline]] inline long double
initial_stop_correction(const volatile float &speed, const float &gap,
                        float &rounded) {
  long double correction = -binding_load_float(speed);
  binding_copy_float(&rounded, correction);
  const bool opposite_signs =
      (binding_compare_float(binding_load_float(speed), zero) ==
           X87Order::greater &&
       binding_compare_float(binding_load_float(gap), zero) ==
           X87Order::less) ||
      (binding_compare_float(binding_load_float(speed), zero) ==
           X87Order::less &&
       binding_compare_float(binding_load_float(gap), zero) ==
           X87Order::greater);
  if (opposite_signs) {
    correction += correction;
    binding_copy_float(&rounded, correction);
  }
  return correction;
}

float magnitude_bits(float value) {
  return __builtin_bit_cast(float,
                            __builtin_bit_cast(Word, value) & 0x7fffffffu);
}

// Both gain bounds use ordered comparisons.
[[gnu::always_inline]] inline long double clamp_stop_gain(float gain,
                                                          float maximum) {
  if (binding_compare_float(binding_load_float(maximum), gain) ==
      X87Order::less) {
    return binding_load_float(maximum);
  }
  if (binding_compare_float(binding_load_float(one), gain) ==
      X87Order::greater) {
    return binding_load_float(one);
  }
  return binding_load_float(gain);
}

[[gnu::always_inline]] inline long double
apply_stop_gains(long double, const float &rounded, float &gap) {
  const auto abs_correction = magnitude_bits(rounded);
  const auto abs_gap = magnitude_bits(gap);
  float gain;
  // Discard the live correction for nonselected models. Use its rounded
  // copy, and round the adjusted gap before the final speed calculation.
  binding_store_float(
      &gain,
      binding_multiply_float(binding_load_float(abs_correction),
                             correction_weight) +
          binding_multiply_float(binding_load_float(abs_gap), gap_weight));
  binding_store_float(
      &gap, binding_multiply_float(clamp_stop_gain(gain, gap_maximum), gap));
  binding_store_float(
      &gain, binding_multiply_float(binding_load_float(abs_correction),
                                    correction_weight));
  return binding_multiply_float(clamp_stop_gain(gain, correction_maximum),
                                rounded);
}

void __thiscall stop_speed_00527bd0(Byte *, Byte *car, Byte *out) {
  const auto reference = field<Word>(car, 0x1b54);
  const auto position = field<Word>(car, 0x186a);
  float gap, rounded;
  binding_store_float(&gap, stop_pair_wrap(position, reference));

  const auto &speed = field<float>(car, 0x1872);
  auto correction = initial_stop_correction(speed, gap, rounded);
  if (car != static_cast<void *const volatile &>(
                 nr::physics::selected_model_00760b38)) {
    correction = apply_stop_gains(correction, rounded, gap);
  }

  // The last speed read must precede the output store, even when they alias.
  const auto adjusted =
      binding_multiply_float(correction, correction_scale) +
      binding_multiply_float(binding_load_float(gap), gap_scale);
  const auto result = binding_add_float(
      binding_multiply_float(adjusted, adjustment_scale), speed);
  binding_store_float(out, result);
}

Byte __thiscall false_00529730(Byte *) { return 0; }
long double __thiscall zero_00529740(Byte *, Word) {
  return binding_load_float(zero);
}
long double __thiscall stop_limit_00529750(Byte *, Word) {
  return binding_load_float(stop_limit);
}
Byte *__thiscall stop_path_00527d70(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}
Byte *__thiscall stop_path_00527d80(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}
} // namespace

Word __thiscall stop_kind_005296d0(Byte *, Word) { return 3; }
Byte __thiscall false_005296e0(Byte *, Word) { return 0; }
Word __thiscall identity_005296f0(Byte *, Word value) { return value; }
Word __thiscall identity_00529700(Byte *, Word value) { return value; }
Word __thiscall identity_00529710(Byte *, Word value) { return value; }
Word __thiscall identity_00529720(Byte *, Word value) { return value; }

namespace {

NR2003_PIT_STALL_ENTRY(begin_pit_stall_00527d90,
                       nr2003_main_finish_pit_stall)

#define STOP_METHODS_AFTER_ENTRY                                               \
  nr::platform::ptr_to_u32(&no_action_005296b0),                                 \
      nr::platform::ptr_to_u32(&zero_005296c0),                                  \
      nr::platform::ptr_to_u32(&forward_00526740),                               \
      nr::platform::ptr_to_u32(&forward_00526770),                               \
      nr::platform::ptr_to_u32(&forward_00526800),                               \
      nr::platform::ptr_to_u32(&stop_lateral_00527b60),                          \
      nr::platform::ptr_to_u32(&zero_00527b70),                                  \
      nr::platform::ptr_to_u32(&zero_00527b80),                                  \
      nr::platform::ptr_to_u32(&no_action_00527b90),                             \
      nr::platform::ptr_to_u32(&stop_lateral_limits_00527ba0),                   \
      nr::platform::ptr_to_u32(&stop_speed_00527bd0),                            \
      nr::platform::ptr_to_u32(&false_00529730),                                 \
      nr::platform::ptr_to_u32(&zero_00529740),                                  \
      nr::platform::ptr_to_u32(&forward_005268c0),                               \
      nr::platform::ptr_to_u32(&forward_005268f0),                               \
      nr::platform::ptr_to_u32(&forward_00526910),                               \
      nr::platform::ptr_to_u32(&stop_limit_00529750),                            \
      nr::platform::ptr_to_u32(&forward_00526930),                               \
      nr::platform::ptr_to_u32(&stop_path_00527d70),                             \
      nr::platform::ptr_to_u32(&stop_path_00527d80),                             \
      nr::platform::ptr_to_u32(&stop_kind_005296d0),                             \
      nr::platform::ptr_to_u32(&false_005296e0),                                 \
      nr::platform::ptr_to_u32(&identity_005296f0),                              \
      nr::platform::ptr_to_u32(&identity_00529700),                              \
      nr::platform::ptr_to_u32(&identity_00529710),                              \
      nr::platform::ptr_to_u32(&identity_00529720), 0,

const Word vehicle_control_stop_methods_006f4ab0[28] = {
    nr::platform::ptr_to_u32(&begin_stop_00527b20), STOP_METHODS_AFTER_ENTRY};
const Word vehicle_control_pit_stall_methods_006f4b20[28] = {
    nr::platform::ptr_to_u32(&begin_pit_stall_00527d90),
    STOP_METHODS_AFTER_ENTRY};
#undef STOP_METHODS_AFTER_ENTRY

char vehicle_control_stop_name_0074bb64[] = "Stop";
char vehicle_control_pit_stall_name_0074bb6c[] = "PitStall";
} // namespace

// Main CRT slot 2253: 005260E0 tail-jumps to the publication at 005260F0.
void __cdecl cpp_initializer_005260e0() {
  auto *const stop = vehicle_control_stop_00bd78f8;
  field<char *>(stop, 4) = vehicle_control_stop_name_0074bb64;
  field<Word>(stop, 8) = 0;
  field<const Word *>(stop) = vehicle_control_stop_methods_006f4ab0;
}

// Main CRT slot 2254: 00526110 tail-jumps to the publication at 00526120.
void __cdecl cpp_initializer_00526110() {
  auto *const pit_stall = main_zero_state_00761000 + (0x00bd7924 - 0x00761000);
  field<char *>(pit_stall, 4) = vehicle_control_pit_stall_name_0074bb6c;
  field<Word>(pit_stall, 8) = 1;
  field<const Word *>(pit_stall) = vehicle_control_pit_stall_methods_006f4b20;
}
} // namespace nr2003::core
