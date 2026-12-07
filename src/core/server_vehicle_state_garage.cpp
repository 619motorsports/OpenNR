#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error This unit requires the extended x87 compiler rule.
#endif

#include "game_server_track_wrap.h"
#include "physics/coefficient_table.h"
#include "physics/damage_classification.h"
#include "physics/damage_condition_input.h"
#include "pit_stall_entry.h"
#include "server_pit_stall.h"
#include "x87_integer.h"
#include "x87_trig.h"
#include <cstdint>

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {
using Byte = std::uint8_t;
using Word = std::uint32_t;

extern Byte server_zero_state_00760000[0x84f000];
extern void *selected_model_0075fba8;
extern Byte track_range_directory_00bdae08[0xc]; // Header before the lane rows.

void *__thiscall stop_garage_auxiliary_005219b0(Byte *);
void __fastcall start_garage_auxiliary_005216d0(Byte *);
Word __fastcall refresh_pace_car_garage_0052f2e0(Byte *);
long double __cdecl track_position_wrap_00516b1a(Word);
long double __cdecl track_pair_forward_wrap_005168ba(Word, Word);
long double __cdecl crt_power_006c5750(long double, long double);
void __cdecl write_garage_protected_double(void *, const double *);
std::int32_t __cdecl race_mode_005094c0();
Byte *__cdecl race_configuration_00544700();
Byte *__cdecl snapshot_model_damage_00567140(std::int32_t);
Word __cdecl restore_model_damage_00567170(std::int32_t);
void __thiscall reset_model_damage_packet_0054aed0(Byte *, Word);
long double __thiscall path_segment_speed_00527070(Byte *, Byte *, Word);
long double __thiscall path_speed_ratio_00527480(Byte *, Byte *);
Byte *__thiscall path_identity_00527620(Byte *, Byte *);
Byte *__thiscall pit_lane_record_00535d70(Byte *, Word);
void __thiscall no_action_005291c0(Byte *, Word);

// The export's declared C++ type is double; the native caller keeps ST0
// extended.
long double __cdecl garage_random_uniform(Word) NR_MSVC_ALIAS(
    "?server_random_uniform_005f51c0@core@nr2003@@YANI@Z");

namespace {
#ifdef _WIN32
template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
#else
template <class T> struct [[gnu::may_alias]] Packed {
#endif
  T value;
};

template <Word Bits>
constexpr float stock_float = __builtin_bit_cast(float, Bits);

using core::binding_compare_float;
using core::binding_load_float;
using core::binding_subtract_float;
using core::binding_subtract_from_float;
using core::X87Order;

X87Order compare_registers(long double left, long double right) {
  if (left > right)
    return X87Order::greater;
  if (left < right)
    return X87Order::less;
  if (left == right)
    return X87Order::equal;
  return X87Order::unordered;
}

long double divide_float_by(const volatile float &numerator,
                            long double denominator) {
  return static_cast<long double>(numerator) / denominator;
}

template <class T> volatile T &field(Byte *object, unsigned offset) {
  return reinterpret_cast<volatile Packed<T> *>(object + offset)->value;
}

template <class T> volatile T &cell(Word address) {
  return field<T>(server_zero_state_00760000, address - 0x00760000);
}

template <class F> F method(Byte *receiver, unsigned offset) {
  return field<F>(field<Byte *>(receiver, 0), offset);
}

Byte *stop_controller() {
  // Startup slot 2253 (00525BF0) constructs this object with table 006F3AB0.
  return server_zero_state_00760000 + (0x00bd6968 - 0x00760000);
}

using ControllerBegin = void(__thiscall *)(Byte *, Byte *);
using ControllerValue = long double(__thiscall *)(Byte *, Byte *);

void *stop_after_garage_entry(Byte *car) {
  auto *const result = stop_garage_auxiliary_005219b0(car + 0x61f);
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
  return result;
}

// The slow entry reads the controller table after storing the first controller
// pointer.
void *__thiscall begin_garage_slow_00403720(void *, Byte *car) {
  auto *const stop = stop_controller();
  const auto flags = field<Word>(car, 0x139f);
  field<Word>(car, 0x16ba) = 0;
  field<Byte *>(car, 0x1b91) = stop;
  field<Word>(car, 0x139f) = flags & ~0x200u;
  auto *const table = field<Byte *>(stop, 0);
  field<Byte *>(car, 0x13b7) = stop;
  field<Byte *>(car, 0x13b3) = stop;
  field<ControllerBegin>(table, 0)(stop, car);
  const long double sample = garage_random_uniform(0);
  // 006E9440 is a double; 006C4B28 truncates the extended product.
  field<Word>(car, 0x1b0a) =
      static_cast<Word>(core::binding_truncate_integer(sample * 60.0L));
  return stop_after_garage_entry(car);
}

// The fast entry reads the controller table before touching the car and makes
// no draw.
void *__thiscall begin_garage_fast_00403800(void *, Byte *car) {
  auto *const stop = stop_controller();
  auto *const table = field<Byte *>(stop, 0);
  const auto flags = field<Word>(car, 0x139f);
  field<Word>(car, 0x16ba) = 0;
  field<Word>(car, 0x139f) = flags & ~0x200u;
  field<Byte *>(car, 0x1b91) = stop;
  field<Byte *>(car, 0x13b7) = stop;
  field<Byte *>(car, 0x13b3) = stop;
  field<ControllerBegin>(table, 0)(stop, car);
  field<Word>(car, 0x1b0a) = 1;
  return stop_after_garage_entry(car);
}

Word advance_garage(Byte *car) {
  start_garage_auxiliary_005216d0(car + 0x61f);
  refresh_pace_car_garage_0052f2e0(car);
  const Word count = field<Word>(car, 0x21ec) + 1u;
  field<Word>(car, 0x1a7e) = 0;
  field<Word>(car, 0x21ec) = count;
  return count;
}

Word __thiscall advance_garage_slow_004037a0(void *, Byte *car) {
  return advance_garage(car);
}
Word __thiscall advance_garage_fast_00403870(void *, Byte *car) {
  return advance_garage(car);
}

Byte *__thiscall finish_garage_slow_004037e0(void *, Byte *car) {
  field<Word>(car, 0x1b2e) = 0;
  return car;
}

Byte *__thiscall finish_garage_fast_004038b0(void *, Byte *car) {
  field<Word>(car, 0x1b2e) = 0;
  return car;
}

// These independent stock entries are single RETs or write only AL.
void __thiscall no_action_00408f90(void *, Byte *) {}
void __thiscall no_action_00408fa0(void *, Byte *) {}
Byte __thiscall false_00408fb0(void *, Byte *) { return 0; }
void __thiscall no_action_00408fc0(void *, Byte *) {}
void __thiscall no_action_00408fd0(void *, Byte *) {}
Byte __thiscall false_00408fe0(void *, Byte *) { return 0; }

long double longitudinal_distance(Byte *from, Byte *to) {
  const auto second = field<Word>(to, 0x186a);
  const auto first = field<Word>(from, 0x186a);
  return track_pair_wrap_0051684a(first, second);
}

// Server 00531330 returns the supplied base plus the ordered lateral
// comparison.
Word lateral_code(Word base, Byte *car, Byte *neighbor) {
  const auto offset = binding_load_float(field<float>(car, 0x1886));
  return base +
         (binding_compare_float(offset, field<float>(neighbor, 0x1886)) ==
          X87Order::greater);
}

using SegmentSpeed = long double(__thiscall *)(Byte *, Byte *, Word);
using ControllerPath = Byte *(__thiscall *)(Byte *, Byte *);

Byte *fallback_path() {
  return server_zero_state_00760000 + (0x00bd69c4 - 0x00760000);
}

Word wrapped_neighbor_sample(long double position) {
  float argument;
  core::binding_store_float(&argument, position);
  const auto input = __builtin_bit_cast(Word, argument);
  const auto wrapped = track_position_wrap_00516b1a(input);
  const auto scale = binding_load_float(cell<float>(0x00bd6a40));
  float scaled;
  core::binding_store_float(&scaled, scale * wrapped);
  Word result;
  core::binding_store_rounded_integer(result, binding_load_float(scaled));
  return result;
}

// Server 0052A1F0: compare limits sampled at the two predicted positions.
bool predicted_neighbor_0052a1f0(Byte *car, Byte *neighbor) {
  const auto speed = binding_load_float(field<float>(car, 0x1872));
  const auto displacement =
      core::binding_multiply_float(speed, field<float>(car, 0x1b8d));
  const auto first = wrapped_neighbor_sample(
      core::binding_add_float(displacement, field<float>(neighbor, 0x186a)));
  const auto delay = core::binding_add_float(
      binding_load_float(field<float>(car, 0x1b8d)), stock_float<0x42100000>);
  const auto future =
      core::binding_multiply_float(delay, field<float>(car, 0x1872));
  const auto second = wrapped_neighbor_sample(
      core::binding_add_float(future, field<float>(neighbor, 0x186a)));

  float first_limit;
  long double second_limit;
  float ratio;
  if (field<Byte>(car, 0x59b)) {
    auto *const ratio_controller = field<Byte *>(car, 0x13b3);
    const auto extended_ratio =
        method<ControllerValue>(ratio_controller, 0x34)(ratio_controller, car);
    auto *const first_controller = field<Byte *>(car, 0x13b3);
    core::binding_store_float(&ratio, extended_ratio);
    const auto first_speed = method<SegmentSpeed>(first_controller, 0x20)(
        first_controller, car, first);
    const auto extended_first =
        core::binding_multiply_float(first_speed, ratio);
    auto *const second_controller = field<Byte *>(car, 0x13b3);
    const auto query = method<SegmentSpeed>(second_controller, 0x20);
    core::binding_store_float(&first_limit, extended_first);
    second_limit = query(second_controller, car, second);
  } else {
    core::binding_store_float(&ratio,
                              path_speed_ratio_00527480(fallback_path(), car));
    const auto first_speed =
        path_segment_speed_00527070(fallback_path(), car, first);
    core::binding_store_float(&first_limit,
                              core::binding_multiply_float(first_speed, ratio));
    second_limit = path_segment_speed_00527070(fallback_path(), car, second);
  }
  second_limit = core::binding_multiply_float(second_limit, ratio);
  if (compare_registers(binding_load_float(first_limit), second_limit) !=
      X87Order::less)
    core::binding_store_float(&first_limit, second_limit);
  if (binding_compare_float(binding_load_float(field<float>(neighbor, 0x1872)),
                            first_limit) != X87Order::less)
    return false;
  const auto destination = field<Word>(neighbor, 0x186a);
  const auto origin = field<Word>(car, 0x186a);
  const auto gap = track_pair_forward_wrap_005168ba(origin, destination);
  const auto speed_delta = binding_subtract_float(
      binding_load_float(first_limit), field<float>(neighbor, 0x1872));
  if (binding_compare_float(gap / speed_delta, stock_float<0x42fc0000>) !=
      X87Order::less)
    return false;
  const auto speed_with_margin = core::binding_add_float(
      binding_load_float(field<float>(neighbor, 0x1872)),
      stock_float<0x3f1ed289>);
  return binding_compare_float(speed_with_margin, first_limit) ==
         X87Order::less;
}

// Server 0052A6D0 first checks the other car's state, then its team and motion.
bool same_group_neighbor_0052a6d0(Byte *car, Byte *neighbor) {
  if (!field<Byte>(car, 0x59b))
    return false;
  if (field<Byte>(neighbor, 0x59b)) {
    auto *const receiver = field<Byte *>(neighbor, 0x13a7);
    using Query = Byte(__thiscall *)(Byte *, Byte *);
    if (method<Query>(receiver, 0x2c)(receiver, neighbor))
      return true;
  }
  auto *const neighbor_group = field<Byte *>(neighbor, 0x5ae);
  auto *const group = field<Byte *>(car, 0x5ae);
  const auto neighbor_id = field<Word>(neighbor_group, 0x50);
  if (neighbor_id != field<Word>(group, 0x50))
    return false;
  const auto speed = field<Word>(neighbor, 0x18a6);
  const auto magnitude = __builtin_bit_cast(float, speed & 0x7fffffffu);
  return binding_compare_float(binding_load_float(magnitude),
                               stock_float<0x3f851eb8>) == X87Order::greater ||
         predicted_neighbor_0052a1f0(car, neighbor);
}

bool neighbor_speed_gate_0052a370(Byte *car, Byte *neighbor) {
  if (same_group_neighbor_0052a6d0(car, neighbor))
    return true;
  float segment_limit;
  long double ratio;
  if (field<Byte>(car, 0x59b)) {
    auto *const receiver = field<Byte *>(car, 0x13b3);
    const auto index = field<Word>(neighbor, 0x186e);
    const auto value =
        method<SegmentSpeed>(receiver, 0x20)(receiver, car, index);
    auto *const ratio_controller = field<Byte *>(car, 0x13b3);
    core::binding_store_float(&segment_limit, value);
    ratio =
        method<ControllerValue>(ratio_controller, 0x34)(ratio_controller, car);
  } else {
    const auto index = field<Word>(neighbor, 0x186e);
    core::binding_store_float(&segment_limit, path_segment_speed_00527070(
                                                  fallback_path(), car, index));
    ratio = path_speed_ratio_00527480(fallback_path(), car);
  }
  const auto target = core::binding_multiply_float(ratio, segment_limit);
  constexpr auto initial_margin = stock_float<0x3e7e1da8>;
  constexpr auto minimum_margin = stock_float<0x3d7e1da8>;
  long double margin = initial_margin;
  if (compare_registers(binding_load_float(segment_limit), target) ==
      X87Order::greater) {
    margin = binding_subtract_from_float(
        binding_subtract_from_float(target, segment_limit) * 0.5F,
        initial_margin);
    if (binding_compare_float(margin, minimum_margin) == X87Order::less)
      margin = minimum_margin;
  }
  const auto neighbor_limit =
      core::binding_add_float(margin, field<float>(neighbor, 0x1872));
  return compare_registers(target, neighbor_limit) == X87Order::greater;
}

// Server 00529F60: the two power results stay extended through their
// product; each is also written to the same float home used by the final
// division.
bool neighbor_distance_gate_00529f60(Byte *car, Byte *neighbor,
                                     const float *distance, float *output) {
  const auto gap = distance ? binding_load_float(*distance)
                            : longitudinal_distance(car, neighbor);
  const auto uses_controller = field<Byte>(car, 0x59b);
  const auto extended_adjusted =
      binding_subtract_float(gap, stock_float<0x40a8d91a>);
  const auto neighbor_segment = field<Word>(neighbor, 0x186e);
  float adjusted;
  core::binding_store_float(&adjusted, extended_adjusted);
  float reference;
  Word car_segment;
  Byte *path;
  float limit;
  if (uses_controller) {
    auto *const receiver = field<Byte *>(car, 0x13b3);
    const auto value =
        method<SegmentSpeed>(receiver, 0x20)(receiver, car, neighbor_segment);
    const auto query_ratio = method<ControllerValue>(receiver, 0x34);
    core::binding_store_float(&limit, value);
    const auto ratio = query_ratio(receiver, car);
    const auto extended_reference = core::binding_multiply_float(ratio, limit);
    auto *const path_controller = field<Byte *>(car, 0x13b3);
    car_segment = field<Word>(car, 0x186e);
    const auto query_path = method<ControllerPath>(path_controller, 0x4c);
    core::binding_store_float(&reference, extended_reference);
    path = query_path(path_controller, car);
  } else {
    core::binding_store_float(
        &limit,
        path_segment_speed_00527070(fallback_path(), car, neighbor_segment));
    const auto extended_reference = core::binding_multiply_float(
        path_speed_ratio_00527480(fallback_path(), car), limit);
    car_segment = field<Word>(car, 0x186e);
    core::binding_store_float(&reference, extended_reference);
    path = path_identity_00527620(fallback_path(), car);
  }
  const auto curvature = binding_load_float(
      field<float>(field<Byte *>(path, 0x0c) + car_segment * 0x1cu, 0x10));
  const auto curved_speed =
      core::binding_multiply_float(curvature, field<float>(car, 0x1872));
  const auto curved_speed_squared =
      core::binding_multiply_float(curved_speed, field<float>(car, 0x1872));
  constexpr auto distance_limit = stock_float<0x40a0cec4>;
  long double weight = 0.0L;
  if (binding_compare_float(binding_load_float(adjusted), distance_limit) !=
      X87Order::less) {
    const auto fast =
        binding_compare_float(binding_load_float(field<float>(car, 0x1872)),
                              stock_float<0x3f6e3bcd>) != X87Order::less;
    const auto beyond =
        binding_subtract_float(binding_load_float(adjusted), distance_limit);
    if (fast) {
      const auto rate = core::binding_divide_float(
          binding_load_float(stock_float<0x3ecccccd>),
          field<float>(car, 0x1872));
      weight = rate * beyond;
    } else {
      weight = core::binding_multiply_float(beyond, stock_float<0x3edc12b5>);
    }
    if (binding_compare_float(weight, stock_float<0x3f800000>) ==
        X87Order::greater)
      weight = 1.0L;
  }
  const auto own_speed =
      core::binding_multiply_float(1.0L - weight, field<float>(car, 0x1872));
  const auto target =
      own_speed + core::binding_multiply_float(weight, reference);
  float delta;
  core::binding_store_float(
      &delta, binding_subtract_float(target, field<float>(neighbor, 0x1872)));
  float rounded_curved_speed;
  core::binding_store_float(&rounded_curved_speed, curved_speed_squared);
  const auto absolute_speed = __builtin_bit_cast(
      float, __builtin_bit_cast(Word, rounded_curved_speed) & 0x7fffffffu);
  constexpr auto exponent_scale =
      __builtin_bit_cast(double, std::uint64_t{0xc00357a4e3c68f99});
  const auto first_power =
      crt_power_006c5750(2.0L, binding_load_float(delta) * exponent_scale);
  float power_home;
  core::binding_copy_float(&power_home, first_power);
  const auto second_power = crt_power_006c5750(
      4.0L, core::binding_multiply_float(binding_load_float(delta),
                                         stock_float<0x42a12fb3>));
  core::binding_copy_float(&power_home, second_power);
  const auto product = first_power * second_power;
  const auto curvature_weight = core::binding_add_float(
      core::binding_multiply_float(binding_load_float(absolute_speed),
                                   stock_float<0x41d39591>),
      stock_float<0x3f800000>);
  const auto denominator = core::binding_multiply_float(
      product * curvature_weight, stock_float<0x3e800000>);
  const auto result = core::binding_multiply_float(
      divide_float_by(power_home, denominator), stock_float<0x3f18d41a>);
  if (output)
    core::binding_copy_float(output, result);
  return binding_compare_float(binding_load_float(delta), stock_float<0>) ==
             X87Order::less ||
         binding_compare_float(result, stock_float<0x3f800000>) ==
             X87Order::greater;
}

// Server 005311F0 resets progress on a new type-6 event and invalidates the
// cached update bit for all event types.
void write_neighbor_event(Byte *entry, Word kind, Word code, Byte *neighbor,
                          Word extra) {
  if (kind == 6 &&
      (field<Word>(entry, 0x10) != 6 || field<Byte *>(entry, 0x1c) != neighbor))
    field<Word>(entry, 0x18) = 0;
  field<Word>(entry, 0x10) = kind;
  field<Word>(entry, 0x0c) = extra;
  field<Word>(entry, 0x14) = code;
  const auto flags = field<Byte>(entry, 0x48);
  field<Byte *>(entry, 0x1c) = neighbor;
  field<Byte>(entry, 0x48) = flags & ~0x10u;
}

using NeighborPriority = long double(__thiscall *)(Byte *, Byte *, Byte *);

// Server 00529D30 searches for the same car first, then an empty slot, then
// a slot whose score exceeds the incoming score.
void __thiscall publish_neighbor_00529d30(Byte *car, Word kind, Word code,
                                          Byte *neighbor, Word extra) {
  if (!field<Byte>(car, 0x59b))
    return;
  constexpr unsigned stride = 0x5d;
  constexpr unsigned count = 8;
  auto *const entries = car + 0x13c3;
  for (unsigned i = 0; i != count; ++i) {
    auto *const entry = entries + i * stride;
    if (field<Byte *>(entry, 0x1c) == neighbor) {
      if (static_cast<std::int32_t>(kind) > field<std::int32_t>(entry, 0x10))
        write_neighbor_event(entry, kind, code, neighbor, extra);
      return;
    }
  }
  for (unsigned i = 0; i != count; ++i) {
    auto *const entry = entries + i * stride;
    if (!field<Word>(entry, 0x10)) {
      write_neighbor_event(entry, kind, code, neighbor, extra);
      return;
    }
  }
  auto *const incoming_receiver = field<Byte *>(car, 0x13a7);
  float best;
  core::binding_store_float(&best,
                            method<NeighborPriority>(incoming_receiver, 0x14)(
                                incoming_receiver, car, neighbor));
  Byte *replacement = nullptr;
  for (unsigned i = 0; i != count; ++i) {
    auto *const entry = entries + i * stride;
    auto *const receiver = field<Byte *>(car, 0x13a7);
    auto *const candidate = field<Byte *>(entry, 0x1c);
    const auto score =
        method<NeighborPriority>(receiver, 0x14)(receiver, car, candidate);
    if (binding_compare_float(score, best) == X87Order::greater) {
      core::binding_store_float(&best, score);
      replacement = entry;
    }
  }
  if (replacement)
    write_neighbor_event(replacement, kind, code, neighbor, extra);
}

Word neighbor_edge_code_005314d0(Word, Byte *, Byte *);
// Server 0052A160's optional distance has no caller in this table family.
bool beyond_neighbor(Byte *car, Byte *neighbor) {
  return binding_compare_float(longitudinal_distance(neighbor, car),
                               stock_float<0x40c00000>) == X87Order::greater;
}

long double controller_value(Byte *car) {
  auto *const control = field<Byte *>(car, 0x13b3);
  return method<ControllerValue>(control, 0x34)(control, car);
}

using CacheLimits = void(__thiscall *)(Byte *, Byte *, Byte *, Byte *, Word,
                                       float);

Byte *query_controller_path(Byte *car) {
  auto *const receiver = field<Byte *>(car, 0x13b3);
  return method<ControllerPath>(receiver, 0x4c)(receiver, car);
}

// Server 0052BA90: cache the bounds in the path frame selected by the owner.
void refresh_neighbor_cache(Byte *car, Byte *owner) {
  field<Byte *>(car, 0x1bce) = query_controller_path(owner);
  const auto speed_scale =
      binding_load_float(coefficient_records_00749ad8[91].value); // 0074A370
  const auto speed =
      core::binding_multiply_float(speed_scale, field<float>(car, 0x1872));
  const auto position = wrapped_neighbor_sample(
      core::binding_add_float(speed, field<float>(car, 0x186a)));

  const auto lateral_scale =
      binding_load_float(coefficient_records_00749ad8[92].value); // 0074A388
  const auto drift =
      core::binding_multiply_float(lateral_scale, field<float>(car, 0x188a));
  auto *const path = field<Byte *>(car, 0x1bce);
  const auto extended_lateral =
      core::binding_add_float(drift, field<float>(car, 0x1886));
  const auto limits = method<CacheLimits>(path, 0x10);
  float lateral;
  core::binding_store_float(&lateral, extended_lateral);
  limits(path, owner, car + 0x1bd2, car + 0x1bd6, position, lateral);
}

void refresh_neighbor_cache_if_needed(Byte *car, Byte *owner) {
  auto *const path = query_controller_path(owner);
  if (path != field<Byte *>(car, 0x1bce))
    refresh_neighbor_cache(car, owner);
}

// Server 005314D0 queries the path before each endpoint read, not just once per
// car.
Word neighbor_edge_code_005314d0(Word base, Byte *car, Byte *neighbor) {
  refresh_neighbor_cache_if_needed(neighbor, car);
  const Word neighbor_end = field<Word>(neighbor, 0x1bd6);
  refresh_neighbor_cache_if_needed(neighbor, car);
  const auto neighbor_start =
      binding_load_float(field<float>(neighbor, 0x1bd2));
  auto *const first_car_controller = field<Byte *>(car, 0x13b3);
  const auto neighbor_end_value = __builtin_bit_cast(float, neighbor_end);
  const auto extended_neighbor_width =
      binding_subtract_from_float(neighbor_start, neighbor_end_value);
  const auto first_car_path =
      method<ControllerPath>(first_car_controller, 0x4c);
  float neighbor_width;
  core::binding_store_float(&neighbor_width, extended_neighbor_width);
  if (first_car_path(first_car_controller, car) != field<Byte *>(car, 0x1bce))
    refresh_neighbor_cache(car, car);
  const Word car_end = field<Word>(car, 0x1bd6);
  refresh_neighbor_cache_if_needed(car, car);
  const auto car_start = binding_load_float(field<float>(car, 0x1bd2));
  const auto car_end_value = __builtin_bit_cast(float, car_end);
  const auto car_width = binding_subtract_from_float(car_start, car_end_value);
  return base + (binding_compare_float(car_width, neighbor_width) ==
                 X87Order::greater);
}

Word __thiscall stop_status_0051cc00(void *, Byte *car) {
  return binding_compare_float(controller_value(car),
                               stock_float<0x3f400000>) == X87Order::less ||
         (field<Word>(car, 0x139f) & 0x200u) != 0;
}

Word __thiscall is_stopped_0051cc40(void *, Byte *car) {
  const float limit = cell<Word>(0x00bdad70) == 5 ? 0.2F : 0.4F;
  return field<Word>(field<Byte *>(car, 0x5ae), 0x50) == 1 &&
         binding_compare_float(controller_value(car), limit) == X87Order::less;
}

} // namespace

Byte *volatile stop_paths_0074abc4[2] = {
    server_zero_state_00760000 + (0x00bd692c - 0x00760000),
    server_zero_state_00760000 + (0x00bd6910 - 0x00760000),
};

namespace {

// Server 00527630 snapshots the path and pose at the moment the car stops.
void __thiscall begin_stop_00527630(Byte *, Byte *car) {
  const auto index = field<Word>(field<Byte *>(car, 0x21e8), 0);
  auto *const path = stop_paths_0074abc4[index];
  const auto position = field<Word>(car, 0x186a);
  field<Byte *>(car, 0x13bb) = path;
  const auto lateral = field<Word>(car, 0x1886);
  field<Word>(car, 0x1b54) = position;
  const auto heading = field<Word>(car, 0x18aa);
  field<Word>(car, 0x1b50) = lateral;
  field<Word>(car, 0x1b58) = heading;
}

// The Stop and pacing overlays select the active path through slot 19.
template <unsigned Slot, class Result, class... Args>
Result __thiscall forward_stop_path(Byte *controller, Byte *car, Args... args) {
  auto *const path = method<ControllerPath>(controller, 0x4c)(controller, car);
  using Function = Result(__thiscall *)(Byte *, Byte *, Args...);
  return method<Function>(path, Slot)(path, car, args...);
}
} // namespace

// Server 004FFAB0 reads byte +8 from the pit-lane record indexed by *lane.
Byte __thiscall pit_lane_flag_004ffab0(Byte *lane) {
  Byte *const record = pit_lane_record_00535d70(track_range_directory_00bdae08,
                                                field<Word>(lane, 0));
  return field<Byte>(record, 8);
}

extern "C" [[gnu::noinline]] void __cdecl
nr2003_server_finish_pit_stall(Byte *car, const core::PitStallOutputs *outputs,
                               float *original_argument_home) {
  core::finish_pit_stall(car, outputs, original_argument_home,
                         stop_paths_0074abc4, pit_lane_flag_004ffab0,
                         garage_random_uniform);
}

namespace {
NR2003_PIT_STALL_ENTRY(begin_pit_stall_005278a0,
                       nr2003_server_finish_pit_stall)
} // namespace

void __thiscall path_forward_00526250(Byte *overlay, Byte *car, Word a, Word b,
                                      Word c, Word d) {
  forward_stop_path<0x0c, void>(overlay, car, a, b, c, d);
}
void __thiscall path_forward_00526280(Byte *overlay, Byte *car, Word a, Word b,
                                      Word c, Word d) {
  forward_stop_path<0x10, void>(overlay, car, a, b, c, d);
}
void __thiscall path_forward_00526310(Byte *overlay, Byte *car, Word a, Word b,
                                      Word c, Word d) {
  forward_stop_path<0x14, void>(overlay, car, a, b, c, d);
}
long double __thiscall path_forward_00526340(Byte *overlay, Byte *car, Word a,
                                             Word b, Word c) {
  return forward_stop_path<0x18, long double>(overlay, car, a, b, c);
}
long double __thiscall path_forward_00526370(Byte *overlay, Byte *car,
                                             Word index) {
  return forward_stop_path<0x1c, long double>(overlay, car, index);
}
void __thiscall path_forward_005263d0(Byte *overlay, Byte *car, Word a,
                                      Word b) {
  forward_stop_path<0x38, void>(overlay, car, a, b);
}
long double __thiscall path_forward_00526400(Byte *overlay, Byte *car,
                                             Word position) {
  return forward_stop_path<0x3c, long double>(overlay, car, position);
}
long double __thiscall path_forward_00526420(Byte *overlay, Byte *car,
                                             Word index) {
  return forward_stop_path<0x40, long double>(overlay, car, index);
}
void __thiscall path_forward_00526440(Byte *overlay, Byte *car, Word index,
                                      Word first, Word second) {
  forward_stop_path<0x48, void>(overlay, car, index, first, second);
}

namespace {

long double __thiscall stop_lateral_00527670(Byte *, Byte *car, Word, Word,
                                             Word) {
  return binding_load_float(field<float>(car, 0x1b50));
}

long double __thiscall zero_00527680(Byte *, Word, Word) { return 0.0L; }
long double __thiscall zero_00527690(Byte *, Word, Word) { return 0.0L; }
void __thiscall no_action_005276a0(Byte *, Word) {}

void __thiscall stop_lateral_limits_005276b0(Byte *, Byte *car,
                                             volatile Word *lateral,
                                             volatile Word *first,
                                             volatile Word *second) {
  *lateral = field<Word>(car, 0x1b50);
  *first = 0;
  *second = 0;
}

long double clamp_stop_gain(const volatile float &value, float maximum) {
  if (binding_compare_float(maximum, value) == X87Order::less)
    return maximum;
  const auto gain = binding_load_float(value);
  return binding_compare_float(1.0L, value) == X87Order::greater ? 1.0L : gain;
}

void __thiscall stop_speed_005276e0(Byte *, Byte *car, volatile float *out) {
  const auto reference = field<Word>(car, 0x1b54);
  const auto position = field<Word>(car, 0x186a);
  float gap;
  core::binding_store_float(&gap,
                            track_pair_wrap_0051684a(position, reference));
  auto correction = -binding_load_float(field<float>(car, 0x1872));
  float rounded_correction;
  core::binding_copy_float(&rounded_correction, correction);
  if ((binding_compare_float(binding_load_float(field<float>(car, 0x1872)),
                             stock_float<0>) == X87Order::greater &&
       binding_compare_float(binding_load_float(gap), stock_float<0>) ==
           X87Order::less) ||
      (binding_compare_float(binding_load_float(field<float>(car, 0x1872)),
                             stock_float<0>) == X87Order::less &&
       binding_compare_float(binding_load_float(gap), stock_float<0>) ==
           X87Order::greater)) {
    correction += correction;
    core::binding_copy_float(&rounded_correction, correction);
  }
  if (car != static_cast<void *const volatile &>(selected_model_0075fba8)) {
    const auto gap_magnitude =
        __builtin_bit_cast(float, __builtin_bit_cast(Word, gap) & 0x7fffffffu);
    const auto correction_magnitude = __builtin_bit_cast(
        float, __builtin_bit_cast(Word, rounded_correction) & 0x7fffffffu);
    const auto weighted_speed = core::binding_multiply_float(
        binding_load_float(correction_magnitude), stock_float<0x42900000>);
    const auto weighted_gap = core::binding_multiply_float(
        binding_load_float(gap_magnitude), stock_float<0x40800000>);
    float gain;
    core::binding_store_float(&gain, weighted_speed + weighted_gap);
    core::binding_store_float(
        &gap, core::binding_multiply_float(clamp_stop_gain(gain, 5.0F), gap));
    float speed_gain;
    core::binding_store_float(
        &speed_gain,
        core::binding_multiply_float(binding_load_float(correction_magnitude),
                                     stock_float<0x42900000>));
    correction = core::binding_multiply_float(clamp_stop_gain(speed_gain, 6.0F),
                                              rounded_correction);
  }
  const auto speed_change =
      core::binding_multiply_float(correction, stock_float<0x3f8b61fe>);
  const auto position_change = core::binding_multiply_float(
      binding_load_float(gap), stock_float<0x3d9adea8>);
  const auto adjustment = core::binding_multiply_float(
      speed_change + position_change, stock_float<0x40400000>);
  core::binding_store_float(
      const_cast<float *>(out),
      core::binding_add_float(adjustment, field<float>(car, 0x1872)));
}

Byte *__thiscall stop_path_00527880(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}
Byte *__thiscall stop_path_00527890(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}
} // namespace

Word __thiscall zero_005291d0(Byte *) { return 0; }
Word __thiscall stop_kind_005291e0(Byte *, Word) { return 3; }
Byte __thiscall false_005291f0(Byte *, Word) { return 0; }
Word __thiscall identity_00529200(Byte *, Word value) { return value; }
Word __thiscall identity_00529210(Byte *, Word value) { return value; }
Word __thiscall identity_00529220(Byte *, Word value) { return value; }
Word __thiscall identity_00529230(Byte *, Word value) { return value; }

namespace {
Byte __thiscall false_00529240(Byte *) { return 0; }
long double __thiscall zero_00529250(Byte *, Word) { return 0.0L; }
long double __thiscall stop_limit_00529260(Byte *, Word) {
  return stock_float<0x412ccccd>;
}

#define NR2003_SERVER_STOP_METHOD_TAIL                                         \
  nr::platform::ptr_to_u32(&no_action_005291c0),                                 \
      nr::platform::ptr_to_u32(&zero_005291d0),                                  \
      nr::platform::ptr_to_u32(&path_forward_00526250),                          \
      nr::platform::ptr_to_u32(&path_forward_00526280),                          \
      nr::platform::ptr_to_u32(&path_forward_00526310),                          \
      nr::platform::ptr_to_u32(&stop_lateral_00527670),                          \
      nr::platform::ptr_to_u32(&zero_00527680),                                  \
      nr::platform::ptr_to_u32(&zero_00527690),                                  \
      nr::platform::ptr_to_u32(&no_action_005276a0),                             \
      nr::platform::ptr_to_u32(&stop_lateral_limits_005276b0),                   \
      nr::platform::ptr_to_u32(&stop_speed_005276e0),                            \
      nr::platform::ptr_to_u32(&false_00529240),                                 \
      nr::platform::ptr_to_u32(&zero_00529250),                                  \
      nr::platform::ptr_to_u32(&path_forward_005263d0),                          \
      nr::platform::ptr_to_u32(&path_forward_00526400),                          \
      nr::platform::ptr_to_u32(&path_forward_00526420),                          \
      nr::platform::ptr_to_u32(&stop_limit_00529260),                            \
      nr::platform::ptr_to_u32(&path_forward_00526440),                          \
      nr::platform::ptr_to_u32(&stop_path_00527880),                             \
      nr::platform::ptr_to_u32(&stop_path_00527890),                             \
      nr::platform::ptr_to_u32(&stop_kind_005291e0),                             \
      nr::platform::ptr_to_u32(&false_005291f0),                                 \
      nr::platform::ptr_to_u32(&identity_00529200),                              \
      nr::platform::ptr_to_u32(&identity_00529210),                              \
      nr::platform::ptr_to_u32(&identity_00529220),                              \
      nr::platform::ptr_to_u32(&identity_00529230), 0,

const Word vehicle_control_stop_methods_006f3ab0[28] = {
    nr::platform::ptr_to_u32(&begin_stop_00527630),
    NR2003_SERVER_STOP_METHOD_TAIL};
char vehicle_control_stop_name_0074abcc[] = "Stop";

const Word vehicle_control_pit_stall_methods_006f3b20[28] = {
    nr::platform::ptr_to_u32(&begin_pit_stall_005278a0),
    NR2003_SERVER_STOP_METHOD_TAIL};
char vehicle_control_pit_stall_name_0074abd4[] = "PitStall";

#undef NR2003_SERVER_STOP_METHOD_TAIL

// Server 00541110 writes both halves of each packed double separately.
void reset_garage_track_history(Byte *history) {
  field<Word>(history, 0) = 0xde7ad7e3;
  field<Word>(history, 4) = 0x71c33234;
  for (unsigned offset = 8; offset <= 0x18; offset += 4)
    field<Word>(history, offset) = 0;
  for (unsigned i = 0; i < 6; ++i) {
    auto *const entry = history + 0x1c + i * 0x19;
    field<Word>(entry, 0) = 0;
    field<Word>(entry, 4) = 0xbff00000;
    field<Word>(entry, 8) = 0;
    field<Word>(entry, 0xc) = 0x3ff00000;
  }
}

} // namespace

NR_ASSERT_LAYOUT_32((sizeof(void *) == sizeof(Word)), "");

void __thiscall no_action_005291c0(Byte *, Word) {
} // Stock RET 4; shared by the spline paths.

// Shared by InGarageSlow/InGarageFast (006E8870/006E88B8) and DoneForSession
// (006F3820).
long double __thiscall neighbor_priority_0051c990(void *, Byte *car,
                                                  Byte *neighbor) {
  if (neighbor == static_cast<void *const volatile &>(selected_model_0075fba8))
    return 0.0L;
  auto distance = longitudinal_distance(car, neighbor);
  if (binding_compare_float(distance, stock_float<0>) == X87Order::greater) {
    const auto speed = binding_load_float(field<float>(car, 0x1872));
    const auto speed_squared = speed * speed;
    const auto scale = binding_load_float(stock_float<0x4381999a>); // 006F3948
    const auto ratio = distance / (scale * speed_squared + distance);
    const auto neighbor_speed =
        binding_load_float(field<float>(neighbor, 0x1872));
    const auto positive_speed =
        binding_compare_float(neighbor_speed, stock_float<0>) ==
                X87Order::greater
            ? neighbor_speed
            : 0.0L;
    const auto lateral = binding_load_float(field<float>(car, 0x1886));
    const auto gap = __builtin_fabsl(
        binding_subtract_float(lateral, field<float>(neighbor, 0x1886)));
    const auto weight =
        binding_subtract_from_float(ratio, stock_float<0x3f800000>) /
        speed_squared;
    return ((positive_speed * positive_speed * weight) + ratio) * distance +
           gap;
  }
  if (binding_compare_float(distance, stock_float<0xc0e12179>) ==
      X87Order::less) {
    const auto excess =
        core::binding_add_float(distance, stock_float<0x40e12179>);
    distance += core::binding_multiply_float(excess, stock_float<0x40800000>);
  }
  const auto lateral = binding_load_float(field<float>(car, 0x1886));
  const auto gap = __builtin_fabsl(
      binding_subtract_float(lateral, field<float>(neighbor, 0x1886)));
  const auto speed = binding_load_float(field<float>(car, 0x1872));
  const auto difference =
      binding_subtract_float(speed, field<float>(neighbor, 0x1872));
  return (core::binding_multiply_float(difference, stock_float<0x42100000>) -
          distance) +
         gap;
}

void __thiscall report_neighbor_0051ca80(void *, Byte *car, Byte *neighbor) {
  const Word edge = neighbor_edge_code_005314d0(9, car, neighbor);
  publish_neighbor_00529d30(car, 6, edge, neighbor, 0);
}

void __thiscall classify_neighbor_0051cab0(void *, Byte *car, Byte *neighbor) {
  if (neighbor_speed_gate_0052a370(car, neighbor)) {
    const Word edge = neighbor_edge_code_005314d0(9, car, neighbor);
    publish_neighbor_00529d30(car, 6, edge, neighbor, 0);
    return;
  }
  // Server 0052A440 adds the float at 006E9474 before comparing speed.
  const auto speed = core::binding_add_float(
      binding_load_float(field<float>(neighbor, 0x1872)),
      stock_float<0x3ccb4aed>);
  if (binding_compare_float(speed, field<float>(car, 0x1872)) ==
      X87Order::less) {
    publish_neighbor_00529d30(car, 4, 0, neighbor, 0);
  } else if (binding_compare_float(longitudinal_distance(car, neighbor),
                                   stock_float<0x41c80000>) ==
             X87Order::greater) {
    publish_neighbor_00529d30(car, 3, 0, neighbor, 0);
  } else if (neighbor_distance_gate_00529f60(car, neighbor, nullptr, nullptr)) {
    publish_neighbor_00529d30(car, 4, 0, neighbor, 0);
  } else {
    const Word edge = beyond_neighbor(neighbor, car)
                          ? neighbor_edge_code_005314d0(9, car, neighbor)
                          : lateral_code(7, car, neighbor);
    publish_neighbor_00529d30(car, 4, edge, neighbor, 0);
  }
}

void __thiscall report_short_neighbor_0051cb90(void *, Byte *car,
                                               Byte *neighbor) {
  const Word edge =
      beyond_neighbor(car, neighbor) ? 0 : lateral_code(5, car, neighbor);
  publish_neighbor_00529d30(car, 1, edge, neighbor, 0);
}

void __thiscall report_neighbor_pair_0051cbe0(void *, Byte *car,
                                              Byte *neighbor) {
  publish_neighbor_00529d30(car, 2, 0, neighbor, 0);
}

void __thiscall mark_outputs_00408f50(void *, Word, Word, volatile Byte *first,
                                      volatile Byte *second) {
  *second = 1;
  *first = 1;
}

Byte __thiscall accept_0051cca0(void *, Word, Word, Word, volatile Byte *out) {
  if (out)
    *out = 0;
  return 1;
}

Byte __thiscall false_0051ccb0(void *, Word, Word, Word) { return 0; }
Byte __thiscall false_00408f70(void *) { return 0; }
Byte __thiscall false_00408f80(void *) { return 0; }

// Server 0052AFD0 clears the event fields but not the remaining bytes of each
// entry.
void __fastcall reset_garage_neighbor_events_0052afd0(Byte *car) {
  for (unsigned i = 0; i < 8; ++i) {
    auto *const entry = car + 0x13c3 + i * 0x5d;
    field<Byte>(entry, 0x48) = field<Byte>(entry, 0x48) & 0xefu;
    field<Word>(entry, 8) = 0;
    field<Word>(entry, 4) = 0;
    field<Word>(entry, 0) = 0;
    for (unsigned offset = 0xc; offset <= 0x24; offset += 4)
      field<Word>(entry, offset) = 0;
  }
  field<Word>(car, 0x16af) = 0;
  field<Word>(car, 0x16b3) = 0;
  field<Byte>(car, 0x16b7) = 0;
  field<Byte>(car, 0x16b8) = 1;
  field<Byte>(car, 0x16b9) = 0;
}

// Server 0052F2E0 resets the garage state and updates the live damage from a
// fresh snapshot.
Word __fastcall refresh_pace_car_garage_0052f2e0(Byte *car) {
  reset_garage_neighbor_events_0052afd0(car);
  const auto source_offset = field<Word>(field<Byte *>(car, 0x58a), 0x24);
  const auto random_offset =
      binding_subtract_float(garage_random_uniform(0), stock_float<0x3f000000>);
  const auto scaled =
      core::binding_multiply_float(random_offset, cell<float>(0x00bd6a34));
  const auto source = __builtin_bit_cast(float, source_offset);
  double protected_value;
  core::binding_store_double(&protected_value,
                             core::binding_add_float(scaled, source));
  write_garage_protected_double(car + 0x518, &protected_value);
  field<Word>(car, 0x544) = 0;
  field<Word>(car, 0x548) = 0xbff00000;

  for (unsigned i = 0; i < 4; ++i) {
    const unsigned offset = i * 4;
    field<Word>(car, 0x1cea + offset) = 0;
    field<Word>(car, 0x1cae + offset) = 0;
    field<Word>(car, 0x1cbe + offset) = 0;
    field<Word>(car, 0x1cce + offset) = 0x3c23d70a;
    if (race_mode_005094c0() != 5) {
      const auto factor =
          (field<Word>(race_configuration_00544700(), 0x50) & 3u) + 1u;
      const auto weighted = core::binding_multiply_float(
          static_cast<long double>(factor), field<float>(car, 0x1cce + offset));
      core::binding_store_float(car + 0x1cce + offset, weighted);
    }
    field<Word>(car, 0x1a86) = 0x3f6147ae;
  }
  field<Word>(car, 0x1ce6) = 0x3f800000;
  reset_garage_track_history(car + 0x1d9f);
  reset_garage_track_history(car + 0x1e51);
  reset_garage_track_history(car + 0x1f03);
  for (unsigned offset = 0x1fb5; offset <= 0x1fb9; ++offset)
    field<Byte>(car, offset) = 0;
  field<Word>(car, 0x1fba) = 0;

  constexpr auto minimum = stock_float<0x3f7dac38>;
  constexpr auto increment = stock_float<0x3c8253c8>;
  const auto factor =
      (field<Word>(race_configuration_00544700(), 0x50) & 3u) + 1u;
  const auto range = core::binding_add_float(
      core::binding_multiply_float(static_cast<long double>(factor), increment),
      stock_float<0x3f800000>);
  float span;
  core::binding_store_float(&span, binding_subtract_float(range, minimum));
  const auto first =
      core::binding_multiply_float(garage_random_uniform(0), span);
  core::binding_store_float(car + 0x21e0,
                            core::binding_add_float(first, minimum));
  const auto second =
      core::binding_multiply_float(garage_random_uniform(0), span);
  const auto index = field<std::int32_t>(car, 0x5b2);
  field<Word>(car, 0x21d4) = 0;
  field<Word>(car, 0x21d8) = 0;
  core::binding_store_float(car + 0x21e4,
                            core::binding_add_float(second, minimum));

  auto *const damage = snapshot_model_damage_00567140(index);
  reset_model_damage_packet_0054aed0(damage, static_cast<Word>(index));
  const auto live = nr::platform::ptr_to_u32(get_model_damage_00567120(index));
  apply_damage_conditions_0052dd80(car, nullptr, live, damage);
  return restore_model_damage_00567170(index);
}

// Server CRT slot 2253: 00525BF0 tail-jumps to the three stores at 00525C00.
void __cdecl cpp_initializer_00525bf0() {
  auto *const stop = stop_controller();
  field<char *>(stop, 4) = vehicle_control_stop_name_0074abcc;
  field<Word>(stop, 8) = 0;
  field<const Word *>(stop, 0) = vehicle_control_stop_methods_006f3ab0;
}

// Server CRT slot 2254: publish the PitStall table after the name and ID.
void __cdecl cpp_initializer_00525c20() {
  auto *const pit_stall =
      server_zero_state_00760000 + (0x00bd6994 - 0x00760000);
  field<char *>(pit_stall, 4) = vehicle_control_pit_stall_name_0074abd4;
  field<Word>(pit_stall, 8) = 1;
  field<const Word *>(pit_stall, 0) =
      vehicle_control_pit_stall_methods_006f3b20;
}

// Server 006E8870/006E88B8: two 0x48-byte method tables, with COFF relocations
// to the recovered bodies.
extern const Word vehicle_state_methods_006e8870[18] = {
    nr::platform::ptr_to_u32(&begin_garage_slow_00403720),
    nr::platform::ptr_to_u32(&advance_garage_slow_004037a0),
    nr::platform::ptr_to_u32(&finish_garage_slow_004037e0),
    nr::platform::ptr_to_u32(&no_action_00408f90),
    nr::platform::ptr_to_u32(&no_action_00408fa0),
    nr::platform::ptr_to_u32(&neighbor_priority_0051c990),
    nr::platform::ptr_to_u32(&report_neighbor_0051ca80),
    nr::platform::ptr_to_u32(&classify_neighbor_0051cab0),
    nr::platform::ptr_to_u32(&report_short_neighbor_0051cb90),
    nr::platform::ptr_to_u32(&report_neighbor_pair_0051cbe0),
    nr::platform::ptr_to_u32(&stop_status_0051cc00),
    nr::platform::ptr_to_u32(&is_stopped_0051cc40),
    nr::platform::ptr_to_u32(&false_00408fb0),
    nr::platform::ptr_to_u32(&mark_outputs_00408f50),
    nr::platform::ptr_to_u32(&accept_0051cca0),
    nr::platform::ptr_to_u32(&false_0051ccb0),
    nr::platform::ptr_to_u32(&false_00408f70),
    nr::platform::ptr_to_u32(&false_00408f80),
};

extern const Word vehicle_state_methods_006e88b8[18] = {
    nr::platform::ptr_to_u32(&begin_garage_fast_00403800),
    nr::platform::ptr_to_u32(&advance_garage_fast_00403870),
    nr::platform::ptr_to_u32(&finish_garage_fast_004038b0),
    nr::platform::ptr_to_u32(&no_action_00408fc0),
    nr::platform::ptr_to_u32(&no_action_00408fd0),
    nr::platform::ptr_to_u32(&neighbor_priority_0051c990),
    nr::platform::ptr_to_u32(&report_neighbor_0051ca80),
    nr::platform::ptr_to_u32(&classify_neighbor_0051cab0),
    nr::platform::ptr_to_u32(&report_short_neighbor_0051cb90),
    nr::platform::ptr_to_u32(&report_neighbor_pair_0051cbe0),
    nr::platform::ptr_to_u32(&stop_status_0051cc00),
    nr::platform::ptr_to_u32(&is_stopped_0051cc40),
    nr::platform::ptr_to_u32(&false_00408fe0),
    nr::platform::ptr_to_u32(&mark_outputs_00408f50),
    nr::platform::ptr_to_u32(&accept_0051cca0),
    nr::platform::ptr_to_u32(&false_0051ccb0),
    nr::platform::ptr_to_u32(&false_00408f70),
    nr::platform::ptr_to_u32(&false_00408f80),
};
} // namespace nr2003::server
