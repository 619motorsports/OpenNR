#if !defined(NR2003_EXTENDED_X87)
#error This unit requires the extended x87 compiler rule.
#endif

#include "x87_trig.h"
#include <cstdint>

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {
using Byte = std::uint8_t;
using Word = std::uint32_t;

extern Byte server_zero_state_00760000[0x84f000];
extern Byte track_range_directory_00bdae08[];
extern float track_length_00bac988;
bool __cdecl compare_track_path_range_0052edd0(float, float, float);
bool __cdecl lateral_crosses_boundary(const void *, float, float);
long double __cdecl track_pair_forward_wrap_005168ba(Word, Word);

void __thiscall no_action_005291c0(Byte *, Word);
Word __thiscall zero_005291d0(Byte *);
Word __thiscall stop_kind_005291e0(Byte *, Word);
Byte __thiscall false_005291f0(Byte *, Word);
Word __thiscall identity_00529200(Byte *, Word);
Word __thiscall identity_00529210(Byte *, Word);
Word __thiscall identity_00529220(Byte *, Word);
Word __thiscall identity_00529230(Byte *, Word);
void __thiscall path_forward_00526250(Byte *, Byte *, Word, Word, Word, Word);
void __thiscall path_forward_00526280(Byte *, Byte *, Word, Word, Word, Word);
void __thiscall path_forward_00526310(Byte *, Byte *, Word, Word, Word, Word);
long double __thiscall path_forward_00526340(Byte *, Byte *, Word, Word, Word);
long double __thiscall path_forward_00526370(Byte *, Byte *, Word);
void __thiscall path_forward_005263d0(Byte *, Byte *, Word, Word);
long double __thiscall path_forward_00526400(Byte *, Byte *, Word);
long double __thiscall path_forward_00526420(Byte *, Byte *, Word);
void __thiscall path_forward_00526440(Byte *, Byte *, Word, Word, Word);

Byte __thiscall path_is_spline_00529270(Byte *);
long double __thiscall path_overlay_lookahead_00529280(Byte *, Word);
Byte *__thiscall path_reference_00526470(Byte *, Byte *);
void __thiscall path_steering_00527190(Byte *, Byte *, float *, float *,
                                       float *);
void __thiscall path_speed_005272a0(Byte *, Byte *, float *);

namespace {
using core::binding_add_float;
using core::binding_compare_float;
using core::binding_copy_float;
using core::binding_divide_float;
using core::binding_load_float;
using core::binding_multiply_float;
using core::binding_store_float;
using core::binding_subtract_float;
using core::X87Order;

template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
  T value;
};

template <class T> volatile T &field(Byte *object, unsigned offset = 0) {
  return reinterpret_cast<volatile Packed<T> *>(object + offset)->value;
}

template <Word Address>
constexpr auto *state = server_zero_state_00760000 + (Address - 0x00760000);

constexpr float units_per_second = 60.0f; // 0074A0E8
constexpr float speed_conversion =
    __builtin_bit_cast(float, 0x3c4b4aedu); // 006E8810
constexpr float zero = 0.0f;                // 006E9454
constexpr float one = 1.0f;                 // 006E87D8
constexpr float half = 0.5f;
constexpr float speed_step = 3.0f; // 006E962C

template <unsigned Offset, class Method> Method path_method(Byte *path) {
  return reinterpret_cast<Method>(
      field<const Word *>(path)[Offset / sizeof(Word)]);
}

float round_float(long double value) {
  float result;
  binding_store_float(&result, value);
  return result;
}

Byte *pit_lane_record(Word index) {
  return track_range_directory_00bdae08 + 0xc + 0x394u * index; // 00535D70
}

long double pit_lane_speed_004ffa90(Byte *car) {
  auto *const lane = pit_lane_record(field<Word>(field<Byte *>(car, 0x21e8)));
  return binding_multiply_float(binding_load_float(field<float>(lane, 0x2b)),
                                speed_conversion);
}

long double pace_speed_limit() {
  return binding_multiply_float(binding_load_float(units_per_second),
                                speed_conversion);
}

void __cdecl cap_pace_speed_00528f10(Byte *, float offset, float *target) {
  auto *const target_bytes = reinterpret_cast<Byte *>(target);
  if (binding_compare_float(binding_load_float(field<float>(target_bytes)),
                            zero) == X87Order::less)
    field<Word>(target_bytes) = 0;
  const auto cap = binding_add_float(pace_speed_limit(), offset);
  if (binding_compare_float(cap, zero) == X87Order::greater &&
      binding_compare_float(cap, field<float>(target_bytes)) == X87Order::less)
    binding_store_float(target, cap);
}

void __thiscall begin_pacing_00528ec0(Byte *, Byte *) {} // Stock RET 4.
void __thiscall pacing_step_005293a0(Byte *, Word) {}    // Stock RET 4.

void __thiscall pacing_steering_00528ed0(Byte *, Byte *car, float *lateral,
                                         float *heading, float *advance) {
  path_steering_00527190(state<0x00bd69c4>, car, lateral, heading, advance);
}

void __thiscall pacing_speed_00528ee0(Byte *, Byte *car, float *target) {
  path_speed_005272a0(state<0x00bd69c4>, car, target);
  cap_pace_speed_00528f10(car, zero, target);
}

Byte *__thiscall pacing_path_00528f60(Byte *, Byte *) {
  return state<0x00bd69c4>;
}
long double __thiscall pacing_segment_limit_00528f70(Byte *, Byte *, Word) {
  return pace_speed_limit();
}

long double __thiscall pacing_speed_ratio_00528f80(Byte *overlay, Byte *car) {
  using SegmentLimit = long double(__thiscall *)(Byte *, Byte *, Word);
  const auto *const table = field<const Word *>(overlay);
  const auto index = field<Word>(car, 0x186e);
  auto limit = reinterpret_cast<SegmentLimit>(table[0x20 / sizeof(Word)])(
      overlay, car, index);
  __asm__ volatile("fdivrs %1" : "+t"(limit) : "m"(field<float>(car, 0x1872)));
  return limit;
}

Byte *indexed_pit_path(Byte *car) {
  // 0074ABC4 holds the two owned pit-path objects installed by CRT 2266/2267.
  constexpr Byte *paths[]{state<0x00bd692c>, state<0x00bd6910>};
  return paths[field<Word>(field<Byte *>(car, 0x21e8))];
}

struct PitEnvelope {
  float high;
  float center;
  float low;
};

PitEnvelope pit_envelope(Byte *path, Word row) {
  const auto offset = 0x1cu * row + 0x14;
  const auto high = round_float(
      binding_load_float(field<float>(field<Byte *>(path, 0x10), offset)));
  auto *const center_rows = field<Byte *>(path, 0x0c);
  auto *const low_rows = field<Byte *>(path, 0x14);
  const auto center =
      round_float(binding_load_float(field<float>(center_rows, offset)));
  const auto low =
      round_float(binding_load_float(field<float>(low_rows, offset)));
  return {high, center, low};
}

bool outside_pit_envelope(Byte *car, const PitEnvelope &envelope) {
  const auto &lateral = field<float>(car, 0x1886);
  if (binding_compare_float(binding_load_float(lateral), envelope.high) ==
          X87Order::greater &&
      lateral_crosses_boundary(field<Byte *>(car, 0x5ae), envelope.high,
                               lateral))
    return true;
  return binding_compare_float(binding_load_float(lateral), envelope.low) ==
             X87Order::less &&
         lateral_crosses_boundary(field<Byte *>(car, 0x5ae), lateral,
                                  envelope.low);
}

long double pit_envelope_distance(const volatile float &lateral,
                                  const PitEnvelope &envelope) {
  if (binding_compare_float(binding_load_float(lateral), envelope.high) ==
      X87Order::greater)
    return binding_add_float(
        binding_subtract_float(binding_load_float(lateral), envelope.high),
        one);
  if (binding_compare_float(binding_load_float(lateral), envelope.center) ==
      X87Order::greater)
    return binding_subtract_float(binding_load_float(lateral),
                                  envelope.center) /
           binding_subtract_float(binding_load_float(envelope.high),
                                  envelope.center);
  if (binding_compare_float(binding_load_float(lateral), envelope.low) ==
      X87Order::greater)
    return binding_subtract_float(binding_load_float(envelope.center),
                                  lateral) /
           binding_subtract_float(binding_load_float(envelope.center),
                                  envelope.low);
  return binding_add_float(
      binding_subtract_float(binding_load_float(envelope.low), lateral), one);
}

Byte *__cdecl select_pit_path_00525f10(Byte *car) {
  auto *const pit0 = state<0x00bd692c>;
  auto *const pit1 = state<0x00bd6910>;
  if (!field<Byte *>(car, 0x5ae))
    return indexed_pit_path(car);

  const auto in_range = [car](unsigned offset) {
    auto *const ranges = state<0x00bdae08>;
    const auto end = field<Word>(ranges, offset + 4);
    const auto start = field<Word>(ranges, offset);
    const auto position = field<Word>(car, 0x186a);
    return compare_track_path_range_0052edd0(
        __builtin_bit_cast(float, position), __builtin_bit_cast(float, start),
        __builtin_bit_cast(float, end));
  };
  if (in_range(0x40))
    return pit1;
  if (in_range(0x48))
    return pit0;

  const auto kind = field<Word>(field<Byte *>(car, 0x5ae), 0x50);
  if (kind == 2 || kind == 4) {
    const auto reference = field<Word>(state<0x00bdae44>);
    const auto position = field<Word>(car, 0x186a);
    const auto distance =
        round_float(track_pair_forward_wrap_005168ba(position, reference));
    const auto half_length =
        binding_multiply_float(binding_load_float(track_length_00bac988), half);
    return binding_compare_float(half_length, distance) == X87Order::greater
               ? pit0
               : pit1;
  }

  const auto first = pit_envelope(pit0, field<Word>(car, 0x186e));
  if (outside_pit_envelope(car, first))
    return pit1;
  const auto second = pit_envelope(pit1, field<Word>(car, 0x186e));
  if (outside_pit_envelope(car, second))
    return pit0;

  const auto &lateral = field<float>(car, 0x1886);
  const auto first_distance = pit_envelope_distance(lateral, first);
  const auto second_distance = pit_envelope_distance(lateral, second);
  unsigned short status;
  __asm__ volatile("fcompp; fnstsw %%ax"
                   : "=a"(status)
                   : "t"(first_distance), "u"(second_distance)
                   : "st", "st(1)");
  return (status & 0x4500u) == 0x0100u ? pit0 : pit1;
}

// 005290D0 replaces ECX with 00BD69EC and jumps to 00528850, which never reads
// ECX.
void __thiscall begin_pace_pit_exit_005290d0(Byte *, Byte *car) {
  if (field<Byte>(state<0x00bdae43>)) {
    field<Byte *>(car, 0x13bb) = select_pit_path_00525f10(car);
    field<Word>(car, 0x1986) = 0;
  } else {
    auto *const path = indexed_pit_path(car);
    field<Word>(car, 0x1986) = 0;
    field<Byte *>(car, 0x13bb) = path;
  }
}

using SegmentLimit = long double(__thiscall *)(Byte *, Byte *, Word);
using PathAdvance = void(__thiscall *)(Byte *, Byte *, float *, float *,
                                       float *);

long double __thiscall pit_exit_segment_limit_00528a60(Byte *, Byte *car,
                                                       Word index) {
  const auto limit = pit_lane_speed_004ffa90(car);
  if (binding_compare_float(limit, zero) == X87Order::greater)
    return limit;
  auto *const path = field<Byte *>(car, 0x13bb);
  return path_method<0x20, SegmentLimit>(path)(path, car, index);
}

void __thiscall pace_pit_exit_step_005293b0(Byte *, Word) {} // Stock RET 4.

void __thiscall pace_pit_exit_steering_005290e0(Byte *overlay, Byte *car,
                                                float *lateral, float *heading,
                                                float *advance) {
  using Lookahead = decltype(&path_forward_005263d0);
  float scale, speed_factor;
  path_method<0x38, Lookahead>(overlay)(overlay, car,
                                        reinterpret_cast<Word>(&scale),
                                        reinterpret_cast<Word>(&speed_factor));

  constexpr auto adjustment_scale =
      __builtin_bit_cast(float, 0x4019999au); // 006F4114
  constexpr auto acceleration_scale =
      __builtin_bit_cast(float, 0x3eaaaaabu); // 006F39D0
  const auto scaled_step = binding_multiply_float(
      binding_multiply_float(binding_load_float(speed_factor),
                             field<float>(car, 0x1972)),
      adjustment_scale);
  float step, baseline, target;
  binding_copy_float(&step, scaled_step);
  const auto projected =
      binding_add_float(scaled_step, field<float>(car, 0x1872));
  binding_copy_float(&baseline, projected);
  binding_store_float(&target, projected);
  cap_pace_speed_00528f10(car, zero, &target);

  const auto acceleration = binding_multiply_float(
      binding_subtract_float(
          binding_add_float(binding_load_float(baseline), step), target),
      acceleration_scale);
  binding_copy_float(car + 0x1986, acceleration);
  if (binding_compare_float(acceleration, field<float>(car, 0x1b75)) ==
      X87Order::greater)
    field<Word>(car, 0x1986) = field<Word>(car, 0x1b75);

  auto *const path = field<Byte *>(car, 0x13bb);
  path_method<0x28, PathAdvance>(path)(path, car, lateral, heading, advance);
  const auto &speed = field<float>(car, 0x1872);
  if (binding_compare_float(binding_load_float(speed), zero) ==
      X87Order::greater) {
    const auto live_speed = binding_load_float(speed);
    const auto adjusted_step = binding_multiply_float(
        binding_divide_float(binding_load_float(scale), speed_factor),
        field<float>(car, 0x1986));
    binding_store_float(
        advance,
        binding_add_float(adjusted_step / (live_speed * live_speed), *advance));
  }
}

void __thiscall pit_exit_speed_00528a40(Byte *, Byte *car, float *target) {
  binding_store_float(
      target,
      binding_add_float(
          binding_multiply_float(binding_load_float(field<float>(car, 0x1986)),
                                 speed_step),
          field<float>(car, 0x1872)));
}

long double __thiscall pit_exit_speed_ratio_00528ac0(Byte *overlay, Byte *car) {
  const auto row = field<Word>(car, 0x186e);
  auto limit = path_method<0x20, SegmentLimit>(overlay)(overlay, car, row);
  __asm__ volatile("fdivrs %1" : "+t"(limit) : "m"(field<float>(car, 0x1872)));
  return limit;
}

Byte *__thiscall pit_exit_path_00528aa0(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}
Byte *__thiscall pit_exit_reference_00528ab0(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}

static_assert(sizeof(Word) == sizeof(void *));
const Word pacing_path_methods_006f3f10[28] = {
    reinterpret_cast<Word>(&begin_pacing_00528ec0),
    reinterpret_cast<Word>(&no_action_005291c0),
    reinterpret_cast<Word>(&zero_005291d0),
    reinterpret_cast<Word>(&path_forward_00526250),
    reinterpret_cast<Word>(&path_forward_00526280),
    reinterpret_cast<Word>(&path_forward_00526310),
    reinterpret_cast<Word>(&path_forward_00526340),
    reinterpret_cast<Word>(&path_forward_00526370),
    reinterpret_cast<Word>(&pacing_segment_limit_00528f70),
    reinterpret_cast<Word>(&pacing_step_005293a0),
    reinterpret_cast<Word>(&pacing_steering_00528ed0),
    reinterpret_cast<Word>(&pacing_speed_00528ee0),
    reinterpret_cast<Word>(&path_is_spline_00529270),
    reinterpret_cast<Word>(&pacing_speed_ratio_00528f80),
    reinterpret_cast<Word>(&path_forward_005263d0),
    reinterpret_cast<Word>(&path_forward_00526400),
    reinterpret_cast<Word>(&path_forward_00526420),
    reinterpret_cast<Word>(&path_overlay_lookahead_00529280),
    reinterpret_cast<Word>(&path_forward_00526440),
    reinterpret_cast<Word>(&pacing_path_00528f60),
    reinterpret_cast<Word>(&path_reference_00526470),
    reinterpret_cast<Word>(&stop_kind_005291e0),
    reinterpret_cast<Word>(&false_005291f0),
    reinterpret_cast<Word>(&identity_00529200),
    reinterpret_cast<Word>(&identity_00529210),
    reinterpret_cast<Word>(&identity_00529220),
    reinterpret_cast<Word>(&identity_00529230),
    0,
};
char pacing_path_name_0074ac3c[] = "Pacing";
const Word pace_pit_exit_methods_006f3ff0[28] = {
    reinterpret_cast<Word>(&begin_pace_pit_exit_005290d0),
    reinterpret_cast<Word>(&no_action_005291c0),
    reinterpret_cast<Word>(&zero_005291d0),
    reinterpret_cast<Word>(&path_forward_00526250),
    reinterpret_cast<Word>(&path_forward_00526280),
    reinterpret_cast<Word>(&path_forward_00526310),
    reinterpret_cast<Word>(&path_forward_00526340),
    reinterpret_cast<Word>(&path_forward_00526370),
    reinterpret_cast<Word>(&pit_exit_segment_limit_00528a60),
    reinterpret_cast<Word>(&pace_pit_exit_step_005293b0),
    reinterpret_cast<Word>(&pace_pit_exit_steering_005290e0),
    reinterpret_cast<Word>(&pit_exit_speed_00528a40),
    reinterpret_cast<Word>(&path_is_spline_00529270),
    reinterpret_cast<Word>(&pit_exit_speed_ratio_00528ac0),
    reinterpret_cast<Word>(&path_forward_005263d0),
    reinterpret_cast<Word>(&path_forward_00526400),
    reinterpret_cast<Word>(&path_forward_00526420),
    reinterpret_cast<Word>(&path_overlay_lookahead_00529280),
    reinterpret_cast<Word>(&path_forward_00526440),
    reinterpret_cast<Word>(&pit_exit_path_00528aa0),
    reinterpret_cast<Word>(&pit_exit_reference_00528ab0),
    reinterpret_cast<Word>(&stop_kind_005291e0),
    reinterpret_cast<Word>(&false_005291f0),
    reinterpret_cast<Word>(&identity_00529200),
    reinterpret_cast<Word>(&identity_00529210),
    reinterpret_cast<Word>(&identity_00529220),
    reinterpret_cast<Word>(&identity_00529230),
    0,
};
char pace_pit_exit_name_0074ac54[] = "PacePitExit";
} // namespace

// Server CRT 2263: 00525E00 tail-calls 00525E10.
void __cdecl cpp_initializer_00525e00() {
  auto *const pacing = state<0x00bd695c>;
  field<char *>(pacing, 4) = pacing_path_name_0074ac3c;
  field<Word>(pacing, 8) = 10;
  field<const Word *>(pacing) = pacing_path_methods_006f3f10;
}

// Server CRT 2265: 00525E60 tail-calls 00525E70.
void __cdecl cpp_initializer_00525e60() {
  auto *const path = state<0x00bd6974>;
  field<char *>(path, 4) = pace_pit_exit_name_0074ac54;
  field<Word>(path, 8) = 12;
  field<const Word *>(path) = pace_pit_exit_methods_006f3ff0;
}
} // namespace nr2003::server
