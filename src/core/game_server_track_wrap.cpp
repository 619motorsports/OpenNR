#include "game_server_track_wrap.h"
#include "crt_binary_dispatch.h"
#include "physics/track_initialization.h"
#include "x87_trig.h"
#include "x87_vector_normalize.h"
#include <cmath>

#if !defined(NR2003_SERVER_TRACK_WRAP)
#include "physics/track_edges.h"
#include "physics/track_links.h"
#endif

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

namespace {
using Word = std::uint32_t;

__forceinline unsigned compare(long double left, const volatile float &right) {
  const long double rhs = static_cast<long double>(right);
  if (left < rhs) return 0x0100u;
  if (left > rhs) return 0x0000u;
  if (left == rhs) return 0x4000u;
  return 0x4500u;
}

__forceinline unsigned compare_half(long double value,
                                    const volatile double &half) {
  const long double rhs = static_cast<long double>(half);
  if (value < rhs) return 0x0100u;
  if (value > rhs) return 0x0000u;
  if (value == rhs) return 0x4000u;
  return 0x4500u;
}

using nr2003::core::binding_load_float;

__forceinline long double add(long double left, const volatile float &right) {
  return left + static_cast<long double>(right);
}

__forceinline long double subtract(long double left,
                                   const volatile float &right) {
  return left - static_cast<long double>(right);
}

__forceinline long double multiply(long double left,
                                   const volatile float &right) {
  return left * static_cast<long double>(right);
}

bool less(long double left, const volatile float &right) {
  return (compare(left, right) & 0x0500u) == 0x0100u;
}

bool greater(long double left, const volatile float &right) {
  return (compare(left, right) & 0x4100u) == 0;
}

long double position_wrap(float position, const volatile float &length,
                          const volatile float &zero) {
  long double value = position;
  const float len = length;
  if (!__builtin_isfinite(value) || !(len > 0.0f))
    return 0.0L;
  const long double limit = static_cast<long double>(len) * 16.0L;
  if (__builtin_fabsl(value) > limit) {
    value = static_cast<long double>(
        std::fmod(static_cast<double>(value), static_cast<double>(len)));
    if (!__builtin_isfinite(value))
      return 0.0L;
  }
  while (less(value, zero))
    value = add(value, length);
  while (greater(value, length))
    value = subtract(value, length);
  return value;
}

long double forward_wrap(Word first, Word second, const volatile float &length,
                         const volatile float &zero) {
  long double value =
      static_cast<long double>(__builtin_bit_cast(float, second)) -
      static_cast<long double>(__builtin_bit_cast(float, first));
  const float len = length;
  if (!__builtin_isfinite(value) || !(len > 0.0f))
    return 0.0L;
  const long double limit = static_cast<long double>(len) * 16.0L;
  if (value < -limit) {
    value = static_cast<long double>(
        std::fmod(static_cast<double>(value), static_cast<double>(len)));
    if (!__builtin_isfinite(value))
      return 0.0L;
  }
  while (less(value, zero))
    value = add(value, length);
  return value;
}

long double signed_wrap(Word first, Word second, const volatile float &lower,
                        const volatile float &upper,
                        const volatile float &length) {
  long double value =
      static_cast<long double>(__builtin_bit_cast(float, second)) -
      static_cast<long double>(__builtin_bit_cast(float, first));
  if (less(value, lower))
    return add(value, length);
  if (greater(value, upper))
    return subtract(value, length);
  return value;
}

bool replace_gate_edge(const float &value, const float &edge,
                       const volatile double &half, bool minimum) {
  const auto order = compare(binding_load_float(value), edge);
  const auto span = compare_half(
      __builtin_fabsl(subtract(binding_load_float(value), edge)), half);
  const bool nearer =
      minimum ? (order & 0x0500) == 0x0100 : (order & 0x4100) == 0;
  return nearer ? (span & 0x0500) == 0x0100 : (span & 0x4100) == 0;
}

Word boundary_nonnegative(const nr::physics::TrackBoundary *boundary,
                          const float &along, const float &lateral,
                          const float &x, const float &y,
                          const volatile float &zero) {
  const auto address = reinterpret_cast<std::uintptr_t>(boundary);
  const auto field = [address](unsigned offset)->const volatile float & {
    return *reinterpret_cast<const volatile float *>(address + offset);
  };
  long double value;
  if (*reinterpret_cast<const volatile Word *>(address + 8)) {
    const auto dx =
        multiply(subtract(binding_load_float(x), field(0x14)), field(0x20));
    const auto dy =
        multiply(subtract(binding_load_float(y), field(0x18)), field(0x1c));
    value = dx - dy;
  } else {
    const auto edge =
        add(multiply(binding_load_float(along), field(0x10)), field(0x0c));
    value = subtract(edge, lateral);
  }
  return (compare(value, zero) & 0x0100u) == 0;
}
} // namespace

#if defined(NR2003_SERVER_TRACK_WRAP)
namespace nr2003::server {
extern float track_length_00bac988;
extern std::uint8_t server_zero_state_00760000[0x84f000];
namespace {
const volatile float track_zero = 0.0F;
constexpr float pit_gate_width = 12.0f;
constexpr float vector_cutoff_006f7b88 = 0x1.79ca1p-67f;
constexpr float one = 1.0f;

void wrap_pit_gate_edge(float &longitude, const volatile float &length) {
  const auto value = binding_load_float(longitude);
  if (!(compare(value, length) & 0x0100)) {
    core::binding_store_float(
        &longitude, crt_remainder_006c4d3a(value, binding_load_float(length)));
  } else if (less(value, track_zero)) {
    core::binding_store_float(&longitude, add(value, length));
  }
}
} // namespace

// Server 005F6580 has the same cutoff word and vector layout as Main 005F6A70.
void __cdecl normalize_track_vector_005f6580(float *vector) {
  core::normalize_vector_x87(vector, vector_cutoff_006f7b88, one);
}

// 0041DE80 extends the gate across the lane and keeps circular longitude
// bounds.
void __fastcall build_pit_rule_gate_0041de80(void *, void *, float *points) {
  const volatile float length = track_length_00bac988;
  const volatile double half =
      static_cast<double>(binding_load_float(length) * 0.5L);
  auto first = binding_load_float(points[1]);
  auto second = binding_load_float(points[3]);
  if ((compare_half(__builtin_fabsl(second - first), half) & 0x4100) == 0) {
    if (less(second, points[1]))
      second = add(second, length);
    else
      first = add(first, length);
  }
  float direction[]{
      static_cast<float>(second - first),
      static_cast<float>(subtract(binding_load_float(points[0]), points[2])),
      0.0f,
  };
  normalize_track_vector_005f6580(direction);
  const auto lateral =
      multiply(binding_load_float(direction[0]), pit_gate_width);
  const auto longitude =
      multiply(binding_load_float(direction[1]), pit_gate_width);
  core::binding_store_float(points + 4, add(lateral, points[2]));
  core::binding_store_float(points + 5, add(longitude, points[3]));
  core::binding_store_float(points + 6, add(lateral, points[0]));
  core::binding_store_float(points + 7, add(longitude, points[1]));
  wrap_pit_gate_edge(points[5], length);
  wrap_pit_gate_edge(points[7], length);

  auto *const words = reinterpret_cast<volatile Word *>(points);
  words[10] = words[1];
  words[11] = words[1];
  words[8] = words[0];
  words[9] = words[0];
  for (unsigned i = 2; i != 8; i += 2) {
    if (replace_gate_edge(points[i + 1], points[10], half, true))
      words[10] = words[i + 1];
    if (replace_gate_edge(points[i + 1], points[11], half, false))
      words[11] = words[i + 1];
    if (less(binding_load_float(points[i]), points[8]))
      words[8] = words[i];
    if (greater(binding_load_float(points[i]), points[9]))
      words[9] = words[i];
  }
}

// Server 0051684A: one signed correction, with both comparisons in ST0.
long double __cdecl track_pair_wrap_0051684a(Word first, Word second) {
  const auto bound = [](Word address) -> const volatile float & {
    return *reinterpret_cast<const volatile float *>(
        server_zero_state_00760000 + (address - 0x00760000u));
  };
  return signed_wrap(first, second, bound(0x00ba6288), bound(0x00bac9a4),
                     track_length_00bac988);
}

// Server 005168BA matches Main 00516DAA with Server's track length.
long double __cdecl track_pair_forward_wrap_005168ba(Word first, Word second) {
  return forward_wrap(first, second, track_length_00bac988, track_zero);
}

// Server 00516B1A leaves the upper endpoint unchanged.
long double __cdecl track_position_wrap_00516b1a(Word position) {
  return position_wrap(__builtin_bit_cast(float, position),
                       track_length_00bac988, track_zero);
}

// Server 005190E0 uses the same two boundary formulas as Main.
Word __fastcall
track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary *boundary,
                                    float along, float lateral, float x,
                                    float y) {
  return boundary_nonnegative(boundary, along, lateral, x, y, track_zero);
}
} // namespace nr2003::server
#else
namespace nr2003::core {
using nr::physics::track_float_00ba7218;
using nr::physics::track_float_00bad934;
using nr::physics::track_length_value_00bad918;
using nr::physics::track_zero_006ea454;

namespace {
constexpr float pit_gate_width_006ea630 = 12.0f;

__forceinline void wrap_main_pit_gate_edge(float &longitude, const float &home,
                                           const float &length,
                                           unsigned length_order) {
  if ((length_order & 0x0100u) == 0) {
    // ABI: 006C522A (_CIfmod) takes dividend in ST(1) and divisor in ST(0), returning in ST(0);
    // no C++ calling convention passes arguments in ST(0)/ST(1).
    const auto value = binding_load_float(home);
    const auto divisor = binding_load_float(length);
    long double result;
    __asm__ volatile(
        "call \"?model_render_binary_math_006c522a@network@nr2003@@YAXXZ\""
        : "=t"(result)
        : "0"(divisor), "u"(value)
        : "st(1)", "eax", "ecx", "edx", "cc", "memory");
    binding_store_float(&longitude, result);
  } else if (less(binding_load_float(home), track_zero_006ea454)) {
    binding_store_float(&longitude, add(binding_load_float(home), length));
  }
}
} // namespace

// Main 0041DE80-0041E067. Only the point pointer is on the stack (ret 4).
void __fastcall build_pit_rule_gate_0041de80(void *, void *, float *points) {
  const volatile float length = nr::physics::track_length_00516e1a();
  const volatile double half = static_cast<double>(
      binding_load_float(length) *
      static_cast<long double>(
          *reinterpret_cast<const double *>(nr::physics::track_edge_constant_006ea668)));
  auto first = binding_load_float(points[1]);
  auto second = binding_load_float(points[3]);
  if ((compare_half(__builtin_fabsl(second - first), half) & 0x4100) == 0) {
    if (less(second, points[1]))
      second = add(second, length);
    else
      first = add(first, length);
  }
  float direction[]{
      static_cast<float>(second - first),
      static_cast<float>(subtract(binding_load_float(points[0]), points[2])),
      0.0f,
  };
  nr::physics::normalize_track_vector_005f6a70(direction);

  const auto lateral =
      multiply(binding_load_float(direction[0]), pit_gate_width_006ea630);
  const auto longitude =
      multiply(binding_load_float(direction[1]), pit_gate_width_006ea630);
  binding_store_float(points + 4, add(lateral, points[2]));
  const float fifth = static_cast<float>(add(longitude, points[3]));
  binding_store_float(points + 6, add(lateral, points[0]));
  points[5] = fifth;
  const float seventh = static_cast<float>(add(longitude, points[1]));
  const auto first_order = compare(binding_load_float(fifth), length);
  points[7] = seventh;
  wrap_main_pit_gate_edge(points[5], fifth, static_cast<float>(length), first_order);
  wrap_main_pit_gate_edge(points[7], seventh, static_cast<float>(length),
                          compare(binding_load_float(seventh), length));

  auto *const words = reinterpret_cast<volatile Word *>(points);
  words[10] = words[1];
  words[11] = words[1];
  words[8] = words[0];
  words[9] = words[0];
  for (unsigned i = 2; i != 8; i += 2) {
    if (replace_gate_edge(points[i + 1], points[10], half, true))
      words[10] = words[i + 1];
    if (replace_gate_edge(points[i + 1], points[11], half, false))
      words[11] = words[i + 1];
    if (less(binding_load_float(points[i]), points[8]))
      words[8] = words[i];
    if (greater(binding_load_float(points[i]), points[9]))
      words[9] = words[i];
  }
}

// The Main assembly callers read ST0 through the existing void symbols.
long double __cdecl track_pair_wrap_00516d3a(Word, Word) __asm__(
    "?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
long double __cdecl track_pair_forward_wrap_00516daa(Word, Word) __asm__(
    "?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z");
long double __cdecl track_position_wrap_0051700a(Word) __asm__(
    "?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");

// Main [00516D3A, 00516D6C): keep the distance in ST0 and apply one correction.
long double __cdecl track_pair_wrap_00516d3a(Word first, Word second) {
  return signed_wrap(first, second, track_float_00ba7218, track_float_00bad934,
                     track_length_value_00bad918);
}

// Main [00516DAA, 00516DD3): re-read the live length on each correction.
long double __cdecl track_pair_forward_wrap_00516daa(Word first, Word second) {
  return forward_wrap(first, second, track_length_value_00bad918,
                      track_zero_006ea454);
}

// Main [0051700A, 00517053): correct below zero, then above the live length.
long double __cdecl track_position_wrap_0051700a(Word position) {
  return position_wrap(__builtin_bit_cast(float, position),
                       track_length_value_00bad918, track_zero_006ea454);
}
} // namespace nr2003::core

namespace nr::physics {
// Main 005195D0 checks the signed distance without storing it as a float.
Word __fastcall track_boundary_nonnegative_005195d0(TrackBoundary *boundary,
                                                    float along, float lateral,
                                                    float x, float y) {
  return boundary_nonnegative(boundary, along, lateral, x, y,
                              track_zero_006ea454);
}
} // namespace nr::physics
#endif
