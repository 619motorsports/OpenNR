#include "../platform/msvc_alias.h"
#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error This unit requires the extended x87 compiler rule.
#endif

#include "x87_trig.h"

#if defined(NR2003_MAIN_VEHICLE_STATE_PIT_STALL)
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_fields.h"

#define PIT_STALL_EDITION(main, server) main

namespace nr2003::core {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr::physics::track_edge_constant_006f3e2c;
using nr::physics::track_field_three_006ea62c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;

// The Main bindings are void-decorated but return the wrapped values in ST0.
long double __cdecl track_pair_forward_wrap_00516daa(Word, Word) NR_MSVC_ALIAS(
    "?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z");
long double __cdecl track_pair_wrap_00516d3a(Word, Word) NR_MSVC_ALIAS(
    "?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
#else
#include "server_pit_stall.h"
#include "game_server_track_wrap.h"

#define PIT_STALL_EDITION(main, server) server

namespace nr2003::server {
extern const Word session_one_006e87d8;
extern const Word session_zero_006e9454;

namespace {
constexpr float stall_cubic_six_006f2e2c = 6.0f;
} // namespace
#endif

namespace {
#ifdef _WIN32
template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
#else
template <class T> struct [[gnu::may_alias]] Packed {
#endif
  T value;
};

template <class T> volatile T &field(Byte *object, unsigned offset) {
  return reinterpret_cast<volatile Packed<T> *>(object + offset)->value;
}

template <class F> F vmethod(Byte *receiver, unsigned offset) {
  return field<F>(field<Byte *>(receiver, 0), offset);
}

[[maybe_unused]] inline float as_float(float v) { return v; }
[[maybe_unused]] inline float as_float(Word bits) {
  return __builtin_bit_cast(float, bits);
}
[[maybe_unused]] inline float as_float(const Word (&bits)[1]) {
  return __builtin_bit_cast(float, bits[0]);
}
} // namespace

#define PIT_STALL_THREE PIT_STALL_EDITION(track_field_three_006ea62c, pit_speed_step_006e962c)
#define PIT_STALL_SIX PIT_STALL_EDITION(track_edge_constant_006f3e2c, stall_cubic_six_006f2e2c)
#define PIT_STALL_ONE PIT_STALL_EDITION(track_one_006e97d8, session_one_006e87d8)
#define PIT_STALL_ZERO PIT_STALL_EDITION(track_zero_006ea454, session_zero_006e9454)
#define PIT_STALL_FORWARD_WRAP PIT_STALL_EDITION(track_pair_forward_wrap_00516daa, track_pair_forward_wrap_005168ba)
#define PIT_STALL_SIGNED_WRAP PIT_STALL_EDITION(track_pair_wrap_00516d3a, track_pair_wrap_0051684a)

// Main 00526880 / Server 00526390: resolve the live path through +0x4C before
// invoking its +0x20 slot.
long double __thiscall
PIT_STALL_EDITION(stall_segment_speed_00526880, stall_segment_speed_00526390)(
    Byte *self, Byte *car, Word position) {
  Byte *const path =
      vmethod<Byte *(__thiscall *)(Byte *, Byte *)>(self, 0x4c)(self, car);
  return vmethod<long double(__thiscall *)(Byte *, Byte *, Word)>(path, 0x20)(
      path, car, position);
}

// Main 005268A0 / Server 005263B0: resolve the live path through +0x4C before
// invoking its +0x34 slot.
long double __thiscall
PIT_STALL_EDITION(stall_speed_ratio_005268a0, stall_speed_ratio_005263b0)(
    Byte *self, Byte *car) {
  Byte *const path =
      vmethod<Byte *(__thiscall *)(Byte *, Byte *)>(self, 0x4c)(self, car);
  return vmethod<long double(__thiscall *)(Byte *, Byte *)>(path, 0x34)(path,
                                                                        car);
}

// Main 00526970 / Server 00526480:
// Arguments: car, start position/lateral/slope, end position/lateral/slope.
// Store the cubic coefficients from constant to cubic term.
void __thiscall
PIT_STALL_EDITION(build_stall_cubic_00526970, build_stall_cubic_00526480)(
    Byte *, Byte *car, Word start_pos, Word start_lateral_bits,
    Word start_slope_bits, Word end_pos, Word end_lateral_bits,
    Word end_slope_bits) {
  const long double span = PIT_STALL_FORWARD_WRAP(start_pos, end_pos);
  const float start_lateral = __builtin_bit_cast(float, start_lateral_bits);
  const float end_lateral = __builtin_bit_cast(float, end_lateral_bits);
  const long double start_tangent =
      static_cast<long double>(__builtin_bit_cast(float, start_slope_bits)) *
      span;
  const long double end_tangent =
      span *
      static_cast<long double>(__builtin_bit_cast(float, end_slope_bits));

  field<float>(car, 0x1b6d) = start_lateral;
  field<float>(car, 0x1b69) = static_cast<float>(start_tangent);
  field<float>(car, 0x1b65) = static_cast<float>(
      ((static_cast<long double>(end_lateral) -
        static_cast<long double>(start_lateral)) *
           static_cast<long double>(as_float(PIT_STALL_THREE)) -
       (start_tangent + start_tangent)) -
      end_tangent);
  const long double diff = static_cast<long double>(start_lateral) -
                           static_cast<long double>(end_lateral);
  field<float>(car, 0x1b61) =
      static_cast<float>((diff + diff) + end_tangent + start_tangent);
}

// Main 005269E0 / Server 005264F0:
// Only ordered progress < 1 advances. The lower-bound check uses the unrounded
// quotient after storing it to the car.
void __thiscall
PIT_STALL_EDITION(advance_stall_cubic_005269e0, advance_stall_cubic_005264f0)(
    Byte *, Byte *car) {
  const bool below_one = field<float>(car, 0x1b5c) < as_float(PIT_STALL_ONE);
  field<Word>(car, 0x1b1e) = 0x24u;
  if (!below_one)
    return;

  const long double progress =
      PIT_STALL_SIGNED_WRAP(field<Word>(car, 0x1b54), field<Word>(car, 0x186a)) /
      static_cast<long double>(field<float>(car, 0x1b3c));
  field<float>(car, 0x1b5c) = static_cast<float>(progress);
  if (progress < static_cast<long double>(as_float(PIT_STALL_ZERO))) {
    field<Word>(car, 0x1b5c) = 0;
  }
}

// Main 00526A40 / Server 00526550:
// Output value, scaled slope, and scaled second derivative in that order.
// Reload the live coefficients and scales after each output store.
void __thiscall
PIT_STALL_EDITION(evaluate_stall_cubic_00526a40, evaluate_stall_cubic_00526550)(
    Byte *, Byte *car, float *out_value, float *out_slope,
    float *out_curvature) {
  const long double u = static_cast<long double>(field<float>(car, 0x1b5c));
  *out_value = static_cast<float>(
      ((u * static_cast<long double>(field<float>(car, 0x1b61)) +
        static_cast<long double>(field<float>(car, 0x1b65))) *
           u +
       static_cast<long double>(field<float>(car, 0x1b69))) *
          u +
      static_cast<long double>(field<float>(car, 0x1b6d)));

  const long double c2_slope = static_cast<long double>(field<float>(car, 0x1b65));
  const long double d1 =
      ((u * static_cast<long double>(field<float>(car, 0x1b61)) *
            static_cast<long double>(as_float(PIT_STALL_THREE)) +
        (c2_slope + c2_slope)) *
           u +
       static_cast<long double>(field<float>(car, 0x1b69))) *
      (static_cast<long double>(field<float>(car, 0x1abe)) /
       static_cast<long double>(field<float>(car, 0x1b3c)));
  *out_slope = static_cast<float>(d1);

  const long double scale_num =
      static_cast<long double>(field<float>(car, 0x1abe));
  const long double scale_den =
      static_cast<long double>(field<float>(car, 0x1b3c));
  const long double c2_curv = static_cast<long double>(field<float>(car, 0x1b65));
  const long double d2 =
      ((u * static_cast<long double>(field<float>(car, 0x1b61)) *
            static_cast<long double>(as_float(PIT_STALL_SIX)) +
        (c2_curv + c2_curv)) *
       (scale_num * scale_num)) /
      (scale_den * scale_den);
  *out_curvature = static_cast<float>(d2);
}

// Main 00526AE0 / Server 005265F0:
// Round the angle before FSINCOS; write sine first and then cosine.
void __thiscall
PIT_STALL_EDITION(stall_cubic_direction_00526ae0, stall_cubic_direction_005265f0)(
    Byte *, Byte *car, float *out_sine, float *out_cosine) {
  const long double u = static_cast<long double>(field<float>(car, 0x1b5c));
  const long double c2 = static_cast<long double>(field<float>(car, 0x1b65));
  const long double slope =
      (((u * static_cast<long double>(field<float>(car, 0x1b61)) *
             static_cast<long double>(as_float(PIT_STALL_THREE)) +
         (c2 + c2)) *
            u +
        static_cast<long double>(field<float>(car, 0x1b69))) /
       static_cast<long double>(field<float>(car, 0x1b3c))) *
      static_cast<long double>(field<float>(car, 0x1abe));
  const float angle =
      static_cast<float>(nr2003::core::binding_atan(slope, 1.0L));
  float cosine = 0.0f;
  float sine = 0.0f;
  nr2003::core::binding_sincos(angle, cosine, sine);
  *out_sine = sine;
  *out_cosine = cosine;
}

// Main 00526B50 / Server 00526660.
Byte *__thiscall
PIT_STALL_EDITION(stall_path_00526b50, stall_path_00526660)(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}

// Main 00526B60 / Server 00526670.
Byte *__thiscall
PIT_STALL_EDITION(stall_path_00526b60, stall_path_00526670)(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}

// Main 00528040 / Server 00527B50:
// Use the rounded wrapped displacement's sign bit (including negative zero),
// then write the signed Euclidean distance to the target point.
void __cdecl
PIT_STALL_EDITION(update_stall_distance_00528040, update_stall_distance_00527b50)(
    Byte *car) {
  Word sampled_position = 0;
  Word unused1 = 0;
  Word unused2 = 0;
  Byte *const geom = field<Byte *>(car, 0x13a3);
  vmethod<void(__thiscall *)(Byte *, Byte *, Word *, Word *, Word *)>(
      geom, 0x14)(geom, car, &sampled_position, &unused1, &unused2);

  const float wrapped = static_cast<float>(
      PIT_STALL_SIGNED_WRAP(field<Word>(car, 0x186a), sampled_position));
  const std::int32_t sign =
      (__builtin_bit_cast(Word, wrapped) & 0x80000000u) != 0 ? -1 : 1;

  Byte *const pose = field<Byte *>(car, 0x5ae);
  const long double dx =
      static_cast<long double>(field<float>(car, 0x1bf2)) -
      static_cast<long double>(field<float>(pose, 0));
  const long double dy =
      static_cast<long double>(field<float>(car, 0x1bf6)) -
      static_cast<long double>(field<float>(pose, 4));
  const long double dz =
      static_cast<long double>(field<float>(car, 0x1bfa)) -
      static_cast<long double>(field<float>(pose, 8));
  const long double dist =
      __builtin_elementwise_sqrt(dz * dz + dx * dx + dy * dy);
  field<float>(car, 0x1ca2) =
      static_cast<float>(dist * static_cast<long double>(sign));
}
} // namespace nr2003::core or nr2003::server

#undef PIT_STALL_SIGNED_WRAP
#undef PIT_STALL_FORWARD_WRAP
#undef PIT_STALL_ZERO
#undef PIT_STALL_ONE
#undef PIT_STALL_SIX
#undef PIT_STALL_THREE
#undef PIT_STALL_EDITION
