#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error This unit requires the extended x87 compiler rule.
#endif

#include "x87_integer.h"
#include "x87_trig.h"
#include <cstdint>

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
#include "game_server_session_transition.h"
#include "game_server_track_notify_gates.h"
#include "game_server_track_reactions.h"
#include "physics/track_fields.h"
#include "physics/track_path_startup_state.h"
#include "vehicle_state_startup.h"

namespace nr::physics {
// MS inline asm needs a complete type, even for an address-only operand.
extern std::uint8_t track_path_field_00bd7878[1];
extern std::uint8_t track_path_field_00bd7914[4];
} // namespace nr::physics

namespace nr2003::core {
extern const std::uint8_t track_child_forward_scale_006f410c[4];
extern const std::uint8_t track_pair_two_006ea450[4];

// This binding has a void-decorated name but returns in ST0.
long double __cdecl pit_path_wrap_0051700a(std::uint32_t) NR_MSVC_ALIAS(
    "?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");

using nr::physics::track_field_three_006ea62c;
using nr::physics::track_five_006ea514;
using nr::physics::track_one_006e97d8;
using nr::physics::track_path_field_00bd7878;
using nr::physics::track_path_field_00bd7914;

extern const float stall_entry_progress_006efac8 =
    __builtin_bit_cast(float, 0x3f7ae148u);

namespace {
#ifdef _WIN32
template <class T> struct [[gnu::packed, gnu::may_alias]] MainPacked {
#else
template <class T> struct [[gnu::may_alias]] MainPacked {
#endif
  T value;
};

template <class T> volatile T &mfield(std::uint8_t *base, unsigned offset) {
  return reinterpret_cast<volatile MainPacked<T> *>(base + offset)->value;
}

float read_raw_float(const void *ptr) {
  return reinterpret_cast<const volatile MainPacked<float> *>(ptr)->value;
}
} // namespace

// Main [00527680, 00527789): reload the row index after the first output,
// and round the wrapped sample through a float home before FISTP.
void __thiscall race_path_steering_00527680(std::uint8_t *self,
                                            std::uint8_t *car, float *out0,
                                            float *out1, float *out2) {
  const float x = static_cast<float>(
      static_cast<long double>(mfield<float>(car, 0x184e)) +
      static_cast<long double>(mfield<float>(car, 0x1bad)));
  const float y = static_cast<float>(
      static_cast<long double>(mfield<float>(car, 0x1852)) +
      static_cast<long double>(mfield<float>(car, 0x1bb1)));

  {
    const std::uint32_t idx = mfield<std::uint32_t>(car, 0x186e);
    std::uint8_t *const geom = mfield<std::uint8_t *>(self, 0x18) + (idx << 6);
    std::uint8_t *const rows = mfield<std::uint8_t *>(self, 0xc);
    *out0 = static_cast<float>(
        (static_cast<long double>(mfield<float>(geom, 0xc)) *
             static_cast<long double>(y) +
         static_cast<long double>(mfield<float>(geom, 4)) *
             static_cast<long double>(x)) +
        static_cast<long double>(mfield<float>(rows + idx * 0x1cu, 0x14)));
  }

  {
    const std::uint32_t idx = mfield<std::uint32_t>(car, 0x186e);
    std::uint8_t *const geom = mfield<std::uint8_t *>(self, 0x18) + (idx << 6);
    std::uint8_t *const rows = mfield<std::uint8_t *>(self, 0xc);
    *out1 = static_cast<float>(
        (static_cast<long double>(mfield<float>(geom, 0x18)) *
             static_cast<long double>(y) +
         static_cast<long double>(mfield<float>(geom, 0x14)) *
             static_cast<long double>(x)) +
        static_cast<long double>(mfield<float>(rows + idx * 0x1cu, 0xc)));
  }

  const float projected = static_cast<float>(
      (static_cast<long double>(mfield<float>(car, 0x184a)) +
       static_cast<long double>(read_raw_float(&track_five_006ea514))) *
          static_cast<long double>(mfield<float>(car, 0x1872)) +
      static_cast<long double>(mfield<float>(car, 0x186a)));
  const long double wrapped =
      pit_path_wrap_0051700a(__builtin_bit_cast(std::uint32_t, projected));
  const float scaled = static_cast<float>(
      static_cast<long double>(read_raw_float(track_path_field_00bd7914)) *
      wrapped);
  std::uint32_t sample_idx = 0;
  binding_store_rounded_integer(sample_idx, static_cast<long double>(scaled));

  std::uint8_t *const geom =
      mfield<std::uint8_t *>(self, 0x18) + (sample_idx << 6);
  std::uint8_t *const rows = mfield<std::uint8_t *>(self, 0xc);
  *out2 = static_cast<float>(
      (static_cast<long double>(mfield<float>(geom, 0x20)) *
           static_cast<long double>(y) +
       static_cast<long double>(mfield<float>(geom, 0x1c)) *
           static_cast<long double>(x)) +
      static_cast<long double>(mfield<float>(rows + sample_idx * 0x1cu, 0x10)));
}

// Main [00527790, 00527967): compare the extended second candidate with
// the first candidate already rounded in *target. The later square root
// stays live in ST0 through the output store for the acceleration calculation.
void __thiscall race_path_speed_00527790(std::uint8_t *self, std::uint8_t *car,
                                         float *target) {
  const float x = static_cast<float>(
      static_cast<long double>(mfield<float>(car, 0x184e)) +
      static_cast<long double>(mfield<float>(car, 0x1bad)));
  const float y = static_cast<float>(
      static_cast<long double>(mfield<float>(car, 0x1852)) +
      static_cast<long double>(mfield<float>(car, 0x1bb1)));

  auto evaluate_candidate = [&](long double lookahead_time) -> long double {
    const float projected = static_cast<float>(
        lookahead_time * static_cast<long double>(mfield<float>(car, 0x1872)) +
        static_cast<long double>(mfield<float>(car, 0x186a)));
    const long double wrapped =
        pit_path_wrap_0051700a(__builtin_bit_cast(std::uint32_t, projected));
    const float scaled = static_cast<float>(
        static_cast<long double>(read_raw_float(track_path_field_00bd7914)) *
        wrapped);
    std::uint32_t idx = 0;
    binding_store_rounded_integer(idx, static_cast<long double>(scaled));
    std::uint8_t *const rows = mfield<std::uint8_t *>(self, 0xc);
    std::uint8_t *const geom = mfield<std::uint8_t *>(self, 0x18) + (idx << 6);
    const long double base_speed =
        static_cast<long double>(mfield<float>(rows + idx * 0x1cu, 8));
    return (static_cast<long double>(mfield<float>(geom, 0x28)) *
                static_cast<long double>(y) +
            static_cast<long double>(mfield<float>(geom, 0x24)) *
                static_cast<long double>(x)) +
           base_speed * base_speed;
  };

  const long double time1 =
      static_cast<long double>(mfield<float>(car, 0x1846)) +
      static_cast<long double>(mfield<float>(car, 0x1b8d)) +
      static_cast<long double>(read_raw_float(&track_field_three_006ea62c));
  *target = static_cast<float>(evaluate_candidate(time1));

  if (mfield<float>(car, 0x187a) < stall_entry_progress_006efac8) {
    const long double delay =
        static_cast<long double>(read_raw_float(&track_one_006e97d8)) -
        static_cast<long double>(mfield<float>(car, 0x187a));
    const long double time2 =
        delay *
            static_cast<long double>(
                read_raw_float(track_child_forward_scale_006f410c)) +
        static_cast<long double>(mfield<float>(car, 0x1b8d)) +
        static_cast<long double>(mfield<float>(car, 0x1846)) +
        static_cast<long double>(read_raw_float(&track_field_three_006ea62c));
    const long double candidate2 = evaluate_candidate(time2);
    if (candidate2 < static_cast<long double>(*target))
      *target = static_cast<float>(candidate2);
  }

  if (*target < read_raw_float(track_pair_two_006ea450))
    *target = __builtin_bit_cast(float, 0x3d7e1da8u);

  const long double speed = __builtin_elementwise_sqrt(
      static_cast<long double>(mfield<float>(car, 0x187a)) *
      static_cast<long double>(*target));
  *target = static_cast<float>(speed);

  long double change =
      (speed - static_cast<long double>(mfield<float>(car, 0x1872))) *
          static_cast<long double>(read_raw_float(&session_packet_third_006f49d0)) -
      static_cast<long double>(mfield<float>(car, 0x1aca));
  if (change > static_cast<long double>(mfield<float>(car, 0x1972)))
    change = static_cast<long double>(mfield<float>(car, 0x1972));
  mfield<float>(car, 0x189a) = static_cast<float>(change);

  const long double projected_cap =
      static_cast<long double>(mfield<float>(car, 0x1b75)) *
          static_cast<long double>(read_raw_float(&track_field_three_006ea62c)) +
      static_cast<long double>(mfield<float>(car, 0x1872));
  if (projected_cap < static_cast<long double>(*target))
    *target = static_cast<float>(projected_cap);
}

// Main [00526960, 0052696A): replace only the receiver before the identity.
std::uint8_t *__thiscall
panic_spline_reference_00526960(std::uint8_t *, std::uint8_t *car) {
  return pit_spline_reference_00527b10(track_path_field_00bd7878, car);
}

// Main [00529760, 00529763).
std::uint8_t __thiscall path_is_spline_00529760(std::uint8_t *) { return 1; }

namespace {
#else
#include "server_pit_stall.h"

namespace nr2003::network {
extern const std::uint8_t recorded_rank_missing_006e94b8[8];
}

namespace nr2003::server {
#endif
using Byte = std::uint8_t;
using Word = std::uint32_t;

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
extern Byte server_zero_state_00760000[0x84f000];
extern Byte track_range_directory_00bdae08[0xC]; // Header before the lane rows.
extern const Word session_one_006e87d8;
extern const Word session_zero_006e9454;
extern const Word session_percent_006e94a4;
extern const double game_expiration_threshold_006e94b0;
namespace model_bank_property_detail {
extern const float bank_negative_one_006e94a8;
}

struct StartupTrackRules;
StartupTrackRules *__cdecl race_interface_005385f0();
bool __cdecl in_server_005f83a0();
long double __cdecl track_pair_wrap_0051684a(Word, Word);
long double __cdecl track_pair_forward_wrap_005168ba(Word, Word);
Byte __thiscall pit_exit_direction_allowed_0052e290(Byte *);
long double __cdecl track_position_wrap_00516b1a(Word);
void __thiscall no_action_005291c0(Byte *, Word);

volatile float pit_speed_units_per_second_0074a0e8 = 60.0f;
extern const float pit_speed_step_006e962c = 3.0f;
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

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
constexpr auto *path_sample_scale = nr::physics::track_path_field_00bd7914;
constexpr auto *path_sample_count = track_frame_row_00b8faa0;
constexpr auto *panic_path = nr::physics::track_path_field_00bd7878;
constexpr auto wrap_position = pit_path_wrap_0051700a;

#else
template <Word Address>
constexpr auto *state = server_zero_state_00760000 + (Address - 0x00760000);

enum : Word { pit_sample_scale_offset = 0x00bd6984 - 0x00760000 };
constexpr auto *path_sample_scale =
    server_zero_state_00760000 + pit_sample_scale_offset;
constexpr auto *path_sample_count = state<0x00b8eb10>;
constexpr auto *panic_path = state<0x00bd68e8>;
constexpr auto wrap_position = track_position_wrap_00516b1a;
constexpr auto path_no_action = no_action_005291c0;
#endif

using core::binding_add_float;
using core::binding_compare_float;
using core::binding_load_float;
using core::binding_multiply_float;
using core::binding_store_float;
using core::binding_subtract_float;
using core::binding_subtract_from_float;
using core::X87Order;

template <Word Bits>
constexpr float stock_float = __builtin_bit_cast(float, Bits);

constexpr auto minimum_speed = stock_float<0x3d7e1da8>; // 006E9450
#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
constexpr auto &path_lookahead_scale =
    pit_stall_enter_methods_006f3b90.lookahead;
#endif

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
using model_bank_property_detail::bank_negative_one_006e94a8;
using network::recorded_rank_missing_006e94b8;

const float pit_speed_conversion_006e8810 = stock_float<0x3c4b4aed>;
const float pit_audit_close_rate_006e8818 = stock_float<0x3bf7caa7>;
const float pit_audit_close_distance_006e94cc = stock_float<0x3dcccccd>;
const float pit_approach_close_distance_006f4104 = stock_float<0xc1a00000>;
const float pit_approach_light_decel_006f4100 = stock_float<0xbb2d7442>;
const float pit_approach_heavy_decel_006f40fc = stock_float<0xbb94accb>;
const float pit_approach_decel_scale_006f40f8 = stock_float<0x44043d7a>;
const float pit_cap_race_factor_006e950c = stock_float<0x3e800000>;
const float pit_audit_speed_floor_006f2fe8 = stock_float<0x38d1b717>;
const float pit_audit_time_scale_006f310c = stock_float<0x42100000>;
const float pit_audit_rate_limit_006f410c = stock_float<0x3b94accb>;
const float pit_audit_wrap_threshold_006f4110 = stock_float<0xbf7d70a4>;
#endif

Byte *path_row(Byte *path, unsigned member, Word index) {
  return field<Byte *>(path, member) + index * 0x1cu;
}

Byte *geometry_row(Byte *path, Word index) {
  return field<Byte *>(path, 0x18) + index * 0x40u;
}

Word rounded_path_index(long double scaled) {
  float sample;
  binding_store_float(&sample, scaled);
  Word index;
  core::binding_store_rounded_integer(index, binding_load_float(sample));
  return index;
}

Word sample_path(long double distance) {
  float position;
  binding_store_float(&position, distance);
  const auto wrapped = wrap_position(__builtin_bit_cast(Word, position));
  return rounded_path_index(
      binding_multiply_float(wrapped, field<float>(path_sample_scale, 0)));
}

// 00526E00: the left and right limits subtract the offset in opposite
// directions.
void __thiscall path_lateral_limits_00526e00(Byte *path, Byte *, float *first,
                                             float *second, Word index,
                                             float offset) {
  auto *const left = path_row(path, 0x10, index);
  binding_store_float(
      first, binding_subtract_float(
                 binding_load_float(field<float>(left, 0x14)), offset));
  auto *const right = path_row(path, 0x14, index);
  binding_store_float(
      second, binding_subtract_from_float(
                  binding_load_float(field<float>(right, 0x14)), offset));
}

void __thiscall path_lateral_weights_00526e40(Byte *path, Byte *, float *first,
                                              float *second, Word index,
                                              float offset) {
  auto *const center = path_row(path, 0xc, index);
  const auto difference = binding_subtract_from_float(
      binding_load_float(field<float>(center, 0x14)), offset);
  if (binding_compare_float(difference, stock_float<0>) == X87Order::greater) {
    field<Word>(reinterpret_cast<Byte *>(first), 0) = 0;
    const auto factor =
        binding_load_float(field<float>(geometry_row(path, index), 0x10));
    binding_store_float(second, factor * difference);
  } else {
    field<Word>(reinterpret_cast<Byte *>(second), 0) = 0;
    const auto factor =
        binding_load_float(field<float>(geometry_row(path, index), 8));
    binding_store_float(first, factor * difference);
  }
}

long double path_forward_delta(Byte *rows, Word destination, Word origin) {
  auto delta = binding_subtract_float(
      binding_load_float(field<float>(rows, destination * 0x1cu)),
      field<float>(rows, origin * 0x1cu));
  if (binding_compare_float(delta, stock_float<0>) == X87Order::less) {
    const auto count = field<Word>(path_sample_count, 0);
    delta = binding_add_float(delta, field<float>(rows, count * 0x1cu));
  }
  return delta;
}

void __thiscall path_forward_distances_00526eb0(Byte *path, Byte *car,
                                                float position, float *first,
                                                float *second, float *third) {
  const auto scale = binding_load_float(field<float>(path_sample_scale, 0));
  const auto destination =
      rounded_path_index(binding_multiply_float(scale, position)) + 1u;
  auto *const first_rows = field<Byte *>(path, 0x10);
  const auto first_origin = field<Word>(car, 0x186e) + 1u;
  binding_store_float(
      first, path_forward_delta(first_rows, destination, first_origin));
  const auto second_origin = field<Word>(car, 0x186e) + 1u;
  auto *const second_rows = field<Byte *>(path, 0xc);
  binding_store_float(
      second, path_forward_delta(second_rows, destination, second_origin));
  const auto third_origin = field<Word>(car, 0x186e) + 1u;
  auto *const third_rows = field<Byte *>(path, 0x14);
  binding_store_float(
      third, path_forward_delta(third_rows, destination, third_origin));
}

long double __thiscall path_lateral_00526fb0(Byte *path, Byte *, Word index,
                                             float first_weight,
                                             float second_weight) {
  auto *const geometry = geometry_row(path, index);
  auto *const center = path_row(path, 0xc, index);
  const auto base = binding_load_float(field<float>(center, 0x14));
  const auto first = binding_multiply_float(
      binding_load_float(field<float>(geometry, 4)), first_weight);
  const auto partial = base + first;
  const auto second = binding_multiply_float(
      binding_load_float(field<float>(geometry, 0xc)), second_weight);
  const auto lateral = partial + second;
  if (binding_compare_float(lateral, stock_float<0x447a0000>) ==
      X87Order::greater)
    return stock_float<0x447a0000>;
  if (binding_compare_float(lateral, stock_float<0xc47a0000>) == X87Order::less)
    return stock_float<0xc47a0000>;
  return lateral;
}

long double __thiscall path_yaw_rate_00527020(Byte *path, Byte *car,
                                              Word index) {
  auto *const geometry = geometry_row(path, index);
  const auto y =
      binding_multiply_float(binding_load_float(field<float>(geometry, 0x18)),
                             field<float>(car, 0x1bb1));
  const auto x =
      binding_multiply_float(binding_load_float(field<float>(geometry, 0x14)),
                             field<float>(car, 0x1bad));
  auto *const center = path_row(path, 0xc, index);
  return binding_multiply_float(
      binding_add_float(y + x, field<float>(center, 0xc)),
      field<float>(car, 0x1872));
}

long double projected_position(Byte *car, long double time) {
  return binding_add_float(
      binding_multiply_float(time, field<float>(car, 0x1872)),
      field<float>(car, 0x186a));
}

long double weighted_offsets(Byte *row, unsigned x_member, unsigned y_member,
                             const float &x, const float &y) {
  const auto y_weight = binding_multiply_float(
      binding_load_float(field<float>(row, y_member)), y);
  const auto x_weight = binding_multiply_float(
      binding_load_float(field<float>(row, x_member)), x);
  return y_weight + x_weight;
}

} // namespace

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
void __thiscall path_steering_00527190(Byte *path, Byte *car, float *lateral,
                                       float *heading, float *advance) {
  float x, y;
  const auto sum_x = binding_add_float(
      binding_load_float(field<float>(car, 0x184e)), field<float>(car, 0x1bad));
  auto index = field<Word>(car, 0x186e);
  auto *geometry = geometry_row(path, index);
  binding_store_float(&x, sum_x);
  binding_store_float(
      &y, binding_add_float(binding_load_float(field<float>(car, 0x1852)),
                            field<float>(car, 0x1bb1)));
  const auto lateral_offset = weighted_offsets(geometry, 4, 0xc, x, y);
  binding_store_float(
      lateral,
      binding_add_float(lateral_offset,
                        field<float>(path_row(path, 0xc, index), 0x14)));

  index = field<Word>(car, 0x186e);
  geometry = geometry_row(path, index);
  const auto yaw = weighted_offsets(geometry, 0x14, 0x18, x, y);
  binding_store_float(
      heading,
      binding_add_float(yaw, field<float>(path_row(path, 0xc, index), 0xc)));

  const auto time = binding_add_float(
      binding_load_float(field<float>(car, 0x184a)), stock_float<0x40a00000>);
  index = sample_path(projected_position(car, time));
  geometry = geometry_row(path, index);
  auto *const center = path_row(path, 0xc, index);
  const auto lookahead = weighted_offsets(geometry, 0x1c, 0x20, x, y);
  binding_store_float(advance,
                      binding_add_float(lookahead, field<float>(center, 0x10)));
}
#endif

namespace {

long double adjusted_path_speed(Byte *path, Word index, const float &x,
                                const float &y) {
  const auto base =
      binding_load_float(field<float>(path_row(path, 0xc, index), 8));
  const auto modifiers =
      weighted_offsets(geometry_row(path, index), 0x24, 0x28, x, y);
  return modifiers + base * base;
}

// The three speed callbacks share this suffix; Panic/Limp scale the square
// root.
template <bool ReducedSpeed> void finish_path_speed(Byte *car, float *target) {
  auto *const target_bytes = reinterpret_cast<Byte *>(target);
  auto speed =
      binding_multiply_float(binding_load_float(field<float>(car, 0x187a)),
                             field<float>(target_bytes, 0));
  speed = __builtin_elementwise_sqrt(speed);
  if constexpr (ReducedSpeed)
    speed = binding_multiply_float(speed, stock_float<0x3f733333>); // 006EF53C
  core::binding_copy_float(target, speed);
  const auto difference =
      binding_subtract_float(speed, field<float>(car, 0x1872));
  auto change = binding_subtract_float(
      binding_multiply_float(difference, stock_float<0x3eaaaaab>),
      field<float>(car, 0x1aca));
  if (binding_compare_float(change, field<float>(car, 0x1972)) ==
      X87Order::greater)
    change = binding_load_float(field<float>(car, 0x1972));
  binding_store_float(car + 0x189a, change);
  const auto projected = binding_add_float(
      binding_multiply_float(binding_load_float(field<float>(car, 0x1b75)),
                             stock_float<0x40400000>),
      field<float>(car, 0x1872));
  if (binding_compare_float(projected, field<float>(target_bytes, 0)) ==
      X87Order::less)
    binding_store_float(target, projected);
}

} // namespace

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
void __thiscall path_speed_005272a0(Byte *path, Byte *car, float *target) {
  float x, y;
  binding_store_float(
      &x, binding_add_float(binding_load_float(field<float>(car, 0x184e)),
                            field<float>(car, 0x1bad)));
  binding_store_float(
      &y, binding_add_float(binding_load_float(field<float>(car, 0x1852)),
                            field<float>(car, 0x1bb1)));
  auto time = binding_add_float(binding_load_float(field<float>(car, 0x1846)),
                                field<float>(car, 0x1b8d));
  time = binding_add_float(time, stock_float<0x40400000>);
  const auto index = sample_path(projected_position(car, time));
  binding_store_float(target, adjusted_path_speed(path, index, x, y));

  auto *const target_bytes = reinterpret_cast<Byte *>(target);
  if (binding_compare_float(binding_load_float(field<float>(car, 0x187a)),
                            stock_float<0x3f7ae148>) == X87Order::less) {
    const auto base_time = binding_load_float(field<float>(car, 0x1846));
    const auto delay = binding_subtract_float(1.0L, field<float>(car, 0x187a));
    auto extended_time = binding_add_float(
        binding_multiply_float(delay, stock_float<0x42100000>),
        field<float>(car, 0x1b8d));
    extended_time =
        binding_add_float(extended_time + base_time, stock_float<0x40400000>);
    const auto next = sample_path(projected_position(car, extended_time));
    const auto adjusted = adjusted_path_speed(path, next, x, y);
    if (binding_compare_float(adjusted, field<float>(target_bytes, 0)) ==
        X87Order::less)
      binding_store_float(target, adjusted);
  }
  if (binding_compare_float(binding_load_float(field<float>(target_bytes, 0)),
                            minimum_speed) == X87Order::less)
    field<Word>(target_bytes, 0) = 0x3d7e1da8;

  finish_path_speed<false>(car, target);
}
#endif

namespace {

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
// Main has separate speed entries without an extra call.
__attribute__((always_inline)) inline
#endif
    void reduced_path_speed(Byte *path, Byte *car, float *target) {
  float x, y;
  binding_store_float(
      &x, binding_add_float(binding_load_float(field<float>(car, 0x184e)),
                            field<float>(car, 0x1bad)));
  binding_store_float(
      &y, binding_add_float(binding_load_float(field<float>(car, 0x1852)),
                            field<float>(car, 0x1bb1)));
  const auto time = binding_add_float(
      binding_load_float(field<float>(car, 0x1846)), stock_float<0x40400000>);
  const auto index = sample_path(projected_position(car, time));
  const auto adjusted = adjusted_path_speed(path, index, x, y);
  core::binding_copy_float(target, adjusted);
  if (binding_compare_float(adjusted, minimum_speed) == X87Order::less)
    field<Word>(reinterpret_cast<Byte *>(target), 0) = 0x3d7e1da8;
  finish_path_speed<true>(car, target);
}

void __thiscall panic_path_speed_00528c50(Byte *path, Byte *car,
                                          float *target) {
  reduced_path_speed(path, car, target);
}

// Main 00529280 / Server 00528D90 use the same speed body as Panic.
void __thiscall limp_path_speed_00528d90(Byte *path, Byte *car, float *target) {
  reduced_path_speed(path, car, target);
}

void __thiscall path_heading_axes_005274b0(Byte *path, Byte *car, float *sine,
                                           float *cosine) {
  const auto index = field<Word>(car, 0x186e);
  const auto slope =
      binding_load_float(field<float>(path_row(path, 0xc, index), 0xc));
  float angle, rounded_cosine, rounded_sine;
  binding_store_float(&angle, core::binding_atan(slope, 1.0L));
  core::binding_sincos(angle, rounded_cosine, rounded_sine);
  binding_store_float(sine, binding_load_float(rounded_sine));
  binding_store_float(cosine, binding_load_float(rounded_cosine));
}

// The position samples use truncation, unlike the controller's nearest-row
// lookups.
long double interpolate_path_distance(Byte *path, Word position,
                                      Byte **rows_out) {
  const auto wrapped = wrap_position(position);
  const auto scaled =
      binding_multiply_float(wrapped, field<float>(path_sample_scale, 0));
  const auto index =
      static_cast<std::int32_t>(core::binding_truncate_integer(scaled));
  auto *const rows = field<Byte *>(path, 0xc);
  *rows_out = rows;
  auto *const row = rows + static_cast<Word>(index) * 0x1cu;
  const auto delta = binding_subtract_float(
      binding_load_float(field<float>(row, 0x3c)), field<float>(row, 0x20));
  const auto fraction = scaled - static_cast<long double>(index);
  return binding_add_float(delta * fraction, field<float>(row, 0x20));
}

long double __thiscall path_signed_distance_00527500(Byte *path, Byte *car,
                                                     Word destination) {
  Byte *rows;
  float origin;
  binding_store_float(&origin, interpolate_path_distance(
                                   path, field<Word>(car, 0x186a), &rows));
  const auto delta = binding_subtract_float(
      interpolate_path_distance(path, destination, &rows), origin);
  const auto half = binding_multiply_float(
      binding_load_float(field<float>(rows, 4)), stock_float<0x3f000000>);
  if (delta > half)
    return binding_subtract_float(delta, field<float>(rows, 4));
  if (delta < -half)
    return binding_add_float(delta, field<float>(rows, 4));
  return delta;
}

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
long double __thiscall path_lookahead_00527ac0(Byte *, Byte *car) {
  return static_cast<long double>(field<float>(car, 0x1ba9)) *
         static_cast<long double>(read_raw_float(
             reinterpret_cast<const Byte *>(&pit_stall_enter_methods_006f4b90) +
             0x6c));
}
#else
long double __thiscall path_lookahead_005275d0(Byte *, Byte *car) {
  return binding_multiply_float(binding_load_float(field<float>(car, 0x1ba9)),
                                path_lookahead_scale);
}
#endif

void __thiscall path_geometry_axes_005275f0(Byte *path, Byte *, Word index,
                                            float *first, float *second) {
  binding_store_float(
      first, binding_load_float(field<float>(geometry_row(path, index), 0xc)));
  binding_store_float(
      second, binding_load_float(field<float>(geometry_row(path, index), 4)));
}

// Main 00529120 / Server 00528C30 both return with RET 4.
void __thiscall begin_race_path_00528c30(Byte *, Byte *) {}
void __thiscall begin_pit_path_005293c0(Byte *, Byte *) {}   // Stock RET 4.
void __thiscall begin_panic_path_00528c40(Byte *, Byte *) {} // Stock RET 4.
void __thiscall begin_limp_path_00528d80(Byte *, Byte *) {}  // Stock RET 4.
Byte *__thiscall path_center_rows_00529290(Byte *path) {
  return field<Byte *>(path, 0xc);
}
void __thiscall path_step_005292a0(Byte *, Word) {} // Stock RET 4.
long double __thiscall path_geometry_value_005292b0(Byte *path, Byte *,
                                                    Word index) {
  return binding_load_float(field<float>(geometry_row(path, index), 0));
}
Word __thiscall path_geometry_kind_005292c0(Byte *path, Word index) {
  return field<Word>(geometry_row(path, index), 0x3c) & 3u;
}
Word __thiscall path_geometry_flag_005292e0(Byte *path, Word index) {
  return (field<Word>(geometry_row(path, index), 0x3c) & 4u) != 0;
}
template <unsigned Member>
std::int32_t __thiscall path_geometry_index(Byte *path, Word index) {
  return field<std::int16_t>(geometry_row(path, index), Member);
}
} // namespace

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
// Server 00526470 rebinds ECX to Panic before the identity tail.
Byte *__thiscall path_reference_00526470(Byte *, Byte *) { return panic_path; }
Byte __thiscall path_is_spline_00529270(Byte *) { return 1; }
long double __thiscall path_overlay_lookahead_00529280(Byte *, Word) {
  return binding_load_float(path_lookahead_scale);
}
#endif

long double __thiscall path_segment_speed_00527070(Byte *path, Byte *,
                                                   Word index) {
  return binding_load_float(field<float>(path_row(path, 0xc, index), 0x18));
}

long double __thiscall path_speed_ratio_00527480(Byte *path, Byte *car) {
  const auto index = field<Word>(car, 0x186e);
  const auto limit =
      binding_load_float(field<float>(path_row(path, 0xc, index), 0x18));
  return static_cast<long double>(field<float>(car, 0x1872)) / limit;
}

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
Byte *__thiscall path_identity_00527620(Byte *path, Byte *) { return path; }
#endif

namespace {
NR_ASSERT_LAYOUT_32((sizeof(Word) == sizeof(void *)), "");

long double __thiscall panic_path_lookahead_00529380(Byte *, Byte *);
long double __thiscall limp_path_lookahead_00529390(Byte *, Byte *);

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
#define PATH_SPLINE_ENTRY(main, server) main
constexpr auto path_no_action = no_action_005296b0;
#else
#define PATH_SPLINE_ENTRY(main, server) server
#endif
#define RACE_PATH_SPEED                                                        \
  PATH_SPLINE_ENTRY(race_path_speed_00527790, path_speed_005272a0)
#define RACE_PATH_LOOKAHEAD                                                    \
  PATH_SPLINE_ENTRY(path_lookahead_00527ac0, path_lookahead_005275d0)

// Race/Pit and Panic/Limp share 24 of their 27 native entries.
#define PATH_SPLINE_METHODS(begin, speed, lookahead)                           \
  nr::platform::ptr_to_u32(&begin), nr::platform::ptr_to_u32(path_no_action),      \
      nr::platform::ptr_to_u32(&path_center_rows_00529290),                      \
      nr::platform::ptr_to_u32(&path_lateral_limits_00526e00),                   \
      nr::platform::ptr_to_u32(&path_lateral_weights_00526e40),                  \
      nr::platform::ptr_to_u32(&path_forward_distances_00526eb0),                \
      nr::platform::ptr_to_u32(&path_lateral_00526fb0),                          \
      nr::platform::ptr_to_u32(&path_yaw_rate_00527020),                         \
      nr::platform::ptr_to_u32(&path_segment_speed_00527070),                    \
      nr::platform::ptr_to_u32(&path_step_005292a0),                             \
      nr::platform::ptr_to_u32(&PATH_SPLINE_ENTRY(race_path_steering_00527680,   \
                                                path_steering_00527190)),      \
      nr::platform::ptr_to_u32(&speed),                                          \
      nr::platform::ptr_to_u32(&PATH_SPLINE_ENTRY(path_is_spline_00529760,       \
                                                path_is_spline_00529270)),     \
      nr::platform::ptr_to_u32(&path_speed_ratio_00527480),                      \
      nr::platform::ptr_to_u32(&path_heading_axes_005274b0),                     \
      nr::platform::ptr_to_u32(&path_signed_distance_00527500),                  \
      nr::platform::ptr_to_u32(&path_geometry_value_005292b0),                   \
      nr::platform::ptr_to_u32(&lookahead),                                      \
      nr::platform::ptr_to_u32(&path_geometry_axes_005275f0),                    \
      nr::platform::ptr_to_u32(&PATH_SPLINE_ENTRY(pit_spline_reference_00527b10, \
                                                path_identity_00527620)),      \
      nr::platform::ptr_to_u32(&PATH_SPLINE_ENTRY(                               \
          panic_spline_reference_00526960, path_reference_00526470)),          \
      nr::platform::ptr_to_u32(&path_geometry_kind_005292c0),                    \
      nr::platform::ptr_to_u32(&path_geometry_flag_005292e0),                    \
      nr::platform::ptr_to_u32(&path_geometry_index<0x34>), /* 00529300 */       \
      nr::platform::ptr_to_u32(&path_geometry_index<0x36>), /* 00529320 */       \
      nr::platform::ptr_to_u32(&path_geometry_index<0x38>), /* 00529340 */       \
      nr::platform::ptr_to_u32(&path_geometry_index<0x3a>)  /* 00529360 */

// Main 006F4DC0 / Server 006F3DC0: only slot 0 differs from Pit.
const Word race_path_methods_006f3dc0[28] = {
    PATH_SPLINE_METHODS(begin_race_path_00528c30, RACE_PATH_SPEED,
                        RACE_PATH_LOOKAHEAD),
    0};

struct PanicPathTable {
  Word methods[27];
  float lookahead;
};
NR_ASSERT_LAYOUT_32((sizeof(PanicPathTable) == 0x70), "");

// Main 006F4E30 / Server 006F3E30: 27 methods followed by lookahead data.
const PanicPathTable panic_path_methods_006f3e30 = {
    {PATH_SPLINE_METHODS(begin_panic_path_00528c40, panic_path_speed_00528c50,
                         panic_path_lookahead_00529380)},
    stock_float<0x42819999>};

// Main 006F4EA0 / Server 006F3EA0: Limp uses Panic's lookahead value.
const Word limp_path_methods_006f3ea0[28] = {
    PATH_SPLINE_METHODS(begin_limp_path_00528d80, limp_path_speed_00528d90,
                        limp_path_lookahead_00529390),
    0};

// Main 006F5060 / Server 006F4060: shared by the two Pit receivers.
const Word pit_path_methods_006f4060[28] = {
    PATH_SPLINE_METHODS(begin_pit_path_005293c0, RACE_PATH_SPEED,
                        RACE_PATH_LOOKAHEAD),
    0};
#undef PATH_SPLINE_METHODS
#undef RACE_PATH_SPEED
#undef RACE_PATH_LOOKAHEAD
#undef PATH_SPLINE_ENTRY

long double __thiscall panic_path_lookahead_00529380(Byte *, Byte *) {
  return binding_load_float(panic_path_methods_006f3e30.lookahead);
}

long double __thiscall limp_path_lookahead_00529390(Byte *, Byte *) {
  return binding_load_float(panic_path_methods_006f3e30.lookahead);
}

char race_path_name_0074ac24[] = "Race";
char limp_path_name_0074ac34[] = "Limp";

char panic_path_name_0074ac2c[] = "Panic";
char pit0_path_name_0074ac60[] = "Pit0";
char pit1_path_name_0074ac68[] = "Pit1";

void initialize_path(Byte *path, char *name, Word id, const Word *methods) {
  field<char *>(path, 4) = name;
  field<Word>(path, 8) = id;
  field<Word>(path, 0x18) = 0;
  field<const Word *>(path, 0) = methods;
}
} // namespace

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
} // namespace

// Main 00526240 installs Race on the track loader's live spline receiver.
void __cdecl cpp_initializer_00526230() {
  initialize_path(track_pair_default_00bd7954, race_path_name_0074ac24, 7,
                  race_path_methods_006f3dc0);
}

// Slot 20 of the Pit table returns this receiver; the track loader builds its
// rows.
void __cdecl cpp_initializer_00526270() {
  initialize_path(panic_path, panic_path_name_0074ac2c, 8,
                  panic_path_methods_006f3e30.methods);
}

// Main 005262C0 installs Limp on the track loader's live spline receiver.
void __cdecl cpp_initializer_005262b0() {
  initialize_path(nr::physics::track_path_field_00bd7988,
                  limp_path_name_0074ac34, 9, limp_path_methods_006f3ea0);
}

void __cdecl cpp_initializer_00526380() {
  initialize_path(nr::physics::track_path_field_00bd78bc,
                  pit0_path_name_0074ac60, 0, pit_path_methods_006f4060);
}

void __cdecl cpp_initializer_005263c0() {
  initialize_path(nr::physics::track_path_field_00bd78a0,
                  pit1_path_name_0074ac68, 0, pit_path_methods_006f4060);
}
} // namespace nr2003::core
#else
__declspec(noinline)
Byte *__thiscall pit_lane_record_00535d70(Byte *directory, Word index) {
  return reinterpret_cast<Byte *>(nr::platform::ptr_to_u32(directory) + 0xcu +
                                  0x394u * index);
}

__declspec(noinline) long double __thiscall
pit_lane_speed_004ffa90(Byte *lane) {
  const auto index = field<Word>(lane, 0);
  auto *const record =
      pit_lane_record_00535d70(track_range_directory_00bdae08, index);
  return binding_multiply_float(binding_load_float(field<float>(record, 0x2b)),
                                pit_speed_conversion_006e8810);
}

namespace {
template <class F> F vmethod(Byte *receiver, unsigned offset) {
  return field<F>(field<Byte *>(receiver, 0), offset);
}
} // namespace

// Server 00527CB0: returns the approach acceleration in ST0.
long double __cdecl pit_approach_acceleration_00527cb0(Byte *car) {
  const float speed = field<float>(car, 0x1862);
  const float distance = field<float>(car, 0x1ca2);
  float max_decel = field<float>(car, 0x1972);
  if (pit_exit_direction_allowed_0052e290(car) != 0)
    max_decel = __builtin_bit_cast(float, 0x3b94accbu);

  if (!(distance > pit_audit_close_distance_006e94cc) &&
      !(distance < pit_approach_close_distance_006f4104)) {
    return -static_cast<long double>(speed);
  }

  const long double decel =
      -(static_cast<long double>(speed) * static_cast<long double>(speed)) /
      (static_cast<long double>(distance) +
       static_cast<long double>(distance));
  if (decel > static_cast<long double>(pit_approach_light_decel_006f4100))
    return static_cast<long double>(max_decel);
  if (decel < static_cast<long double>(pit_approach_heavy_decel_006f40fc))
    return decel;
  return static_cast<long double>(max_decel) -
         ((static_cast<long double>(pit_approach_heavy_decel_006f40fc) -
           static_cast<long double>(max_decel)) *
          (decel - static_cast<long double>(pit_approach_light_decel_006f4100)) *
          static_cast<long double>(pit_approach_decel_scale_006f40f8));
}

// Server 00527D70: cap target pit-exit speed against lane, path, and approach
// limits.
void __cdecl cap_pit_exit_speed_00527d70(Byte *car, float *target,
                                         Byte sample_mode) {
  float lane_limit = static_cast<float>(
      pit_lane_speed_004ffa90(field<Byte *>(car, 0x21e8)) -
      static_cast<long double>(pit_speed_conversion_006e8810));
  Byte *const record = pit_lane_record_00535d70(
      track_range_directory_00bdae08, field<Word>(field<Byte *>(car, 0x21e8), 0));
  const float lane_pos = field<float>(record, 0xb);
  if (lane_limit <= session_zero_006e9454)
    lane_limit = __builtin_bit_cast(float, 0x4146872bu);

  if (*target < session_zero_006e9454)
    *target = 0.0f;

  Byte *const path = field<Byte *>(car, 0x13bb);
  float path_speed = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *)>(path, 0x2c)(
      path, car, &path_speed);
  if (*target > path_speed)
    *target = path_speed;

  if (pit_exit_direction_allowed_0052e290(car) != 0) {
    Byte *const ctrl = field<Byte *>(car, 0x13b3);
    Byte *const active_path =
        vmethod<Byte *(__thiscall *)(Byte *, Byte *)>(ctrl, 0x4c)(ctrl, car);
    float sample_scale = 0.0f;
    float sample_gain = 0.0f;
    vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *)>(
        active_path, 0x38)(active_path, car, &sample_gain, &sample_scale);
    const long double scaled_limit =
        static_cast<long double>(sample_scale) *
        static_cast<long double>(lane_limit);
    if (scaled_limit < static_cast<long double>(*target))
      *target = static_cast<float>(scaled_limit);
    return;
  }

  if (sample_mode == 0)
    return;

  const float scaled_pos = static_cast<float>(
      static_cast<long double>(
          field<float>(server_zero_state_00760000, pit_sample_scale_offset)) *
      static_cast<long double>(lane_pos));
  Word sample_idx = 0;
  core::binding_store_rounded_integer(sample_idx,
                                      static_cast<long double>(scaled_pos));

  Byte *const ctrl = field<Byte *>(car, 0x13b3);
  Byte *const active_path =
      vmethod<Byte *(__thiscall *)(Byte *, Byte *)>(ctrl, 0x4c)(ctrl, car);
  Byte *const rows = field<Byte *>(active_path, 0xc);
  const long double cos_heading = core::binding_cos(core::binding_atan(
      static_cast<long double>(field<float>(rows + sample_idx * 0x1cu, 0xc)),
      1.0L));
  lane_limit =
      static_cast<float>(cos_heading * static_cast<long double>(lane_limit));

  long double dist = track_pair_forward_wrap_005168ba(
      field<Word>(car, 0x186a), __builtin_bit_cast(Word, lane_pos));
  const float one_f = __builtin_bit_cast(float, session_one_006e87d8);
  if (dist < static_cast<long double>(one_f))
    dist = static_cast<long double>(one_f);

  const long double rate =
      ((static_cast<long double>(lane_limit) +
        static_cast<long double>(field<float>(car, 0x1872))) *
       (static_cast<long double>(lane_limit) -
        static_cast<long double>(field<float>(car, 0x1872)))) /
      (dist + dist);
  const float rate_f = static_cast<float>(rate);
  if (!(rate < static_cast<long double>(session_zero_006e9454)))
    return;

  Byte *const race_if = reinterpret_cast<Byte *>(race_interface_005385f0());
  const Word is_race =
      vmethod<Word(__thiscall *)(Byte *)>(race_if, 0x38)(race_if);
  const float factor = is_race != 0 ? pit_cap_race_factor_006e950c
                                    : __builtin_bit_cast(float, 0x3ee66666u);
  const long double neg_limit =
      -(static_cast<long double>(factor) *
        static_cast<long double>(field<float>(car, 0x1972)));
  if (!(neg_limit > static_cast<long double>(rate_f)))
    return;

  const long double capped =
      (static_cast<long double>(field<float>(car, 0x1846)) +
       static_cast<long double>(field<float>(car, 0x1b8d)) +
       static_cast<long double>(pit_speed_step_006e962c)) *
          static_cast<long double>(rate_f) +
      static_cast<long double>(field<float>(car, 0x1872));
  if (capped < static_cast<long double>(*target))
    *target = static_cast<float>(capped);
}

// Server 005281D0: check Server mode before reading car.
void __cdecl audit_pit_exit_speed_005281d0(Byte *car, float *target) {
  if (!in_server_005f83a0())
    return;

  const Word lane = field<Word>(field<Byte *>(car, 0x21e8), 0);
  Byte *const timer =
      reinterpret_cast<Byte *>(race_interface_005385f0()) + lane * 12u + 0x85;
  long double remaining;
  if (field<Word>(timer, 4) == 0 && field<Word>(timer, 8) == 0xbff00000u) {
    remaining = static_cast<long double>(
        *reinterpret_cast<const double *>(network::recorded_rank_missing_006e94b8));
  } else {
    const long double now =
        vmethod<long double(__thiscall *)(Byte *)>(timer, 0)(timer);
    if (now > static_cast<long double>(field<double>(timer, 4))) {
      remaining = static_cast<long double>(game_expiration_threshold_006e94b0);
    } else {
      remaining = static_cast<long double>(field<double>(timer, 4)) -
                  vmethod<long double(__thiscall *)(Byte *)>(timer, 0)(timer);
    }
  }
  const float remaining_f = static_cast<float>(remaining);
  if (remaining == static_cast<long double>(bank_negative_one_006e94a8))
    return;

  Byte *const record = pit_lane_record_00535d70(
      track_range_directory_00bdae08, field<Word>(field<Byte *>(car, 0x21e8), 0));
  const float one_f = __builtin_bit_cast(float, session_one_006e87d8);
  const float percent_f = __builtin_bit_cast(float, session_percent_006e94a4);
  const long double raw_distance =
      track_pair_wrap_0051684a(field<Word>(car, 0x186a),
                               field<Word>(record, 0xf)) -
      static_cast<long double>(one_f);
  float distance = static_cast<float>(raw_distance);
  if (raw_distance < static_cast<long double>(percent_f) &&
      distance > pit_audit_wrap_threshold_006f4110) {
    distance = __builtin_bit_cast(float, 0x3c23d70au);
  } else if (!(distance >= percent_f)) {
    return;
  }

  long double pit_speed =
      pit_lane_speed_004ffa90(field<Byte *>(car, 0x21e8)) -
      static_cast<long double>(pit_speed_conversion_006e8810);
  if (pit_speed < static_cast<long double>(pit_audit_speed_floor_006f2fe8)) {
    pit_speed = static_cast<long double>(pit_speed_units_per_second_0074a0e8) *
                static_cast<long double>(pit_speed_conversion_006e8810);
  }

  const long double travel_time =
      static_cast<long double>(distance) / pit_speed +
      static_cast<long double>(one_f);
  const long double scaled_remaining =
      static_cast<long double>(remaining_f) *
      static_cast<long double>(pit_audit_time_scale_006f310c);
  if (!(scaled_remaining < travel_time))
    return;

  long double rate =
      (static_cast<long double>(field<float>(car, 0x1872)) *
       static_cast<long double>(field<float>(car, 0x1872))) /
      static_cast<long double>(distance);
  bool apply = false;
  if (distance < pit_audit_close_distance_006e94cc) {
    rate = static_cast<long double>(pit_audit_close_rate_006e8818);
    apply = true;
  } else if (rate > static_cast<long double>(pit_audit_rate_limit_006f410c)) {
    apply = true;
  }

  if (apply) {
    long double new_speed =
        static_cast<long double>(field<float>(car, 0x1872)) -
        rate * static_cast<long double>(pit_speed_step_006e962c);
    if (new_speed < static_cast<long double>(session_zero_006e9454))
      new_speed = static_cast<long double>(session_zero_006e9454);
    if (new_speed < static_cast<long double>(*target))
      *target = static_cast<float>(new_speed);
  }
  field<Word>(car, 0x1b2e) = 0;
}

// Server CRT 2260–2262 and 2266–2267. The objects remain in live Server state.
void __cdecl cpp_initializer_00525d40() {
  initialize_path(state<0x00bd69c4>, race_path_name_0074ac24, 7,
                  race_path_methods_006f3dc0);
}

void __cdecl cpp_initializer_00525d80() {
  initialize_path(state<0x00bd68e8>, panic_path_name_0074ac2c, 8,
                  panic_path_methods_006f3e30.methods);
}

void __cdecl cpp_initializer_00525dc0() {
  initialize_path(state<0x00bd69f8>, limp_path_name_0074ac34, 9,
                  limp_path_methods_006f3ea0);
}

void __cdecl cpp_initializer_00525e90() {
  initialize_path(state<0x00bd692c>, pit0_path_name_0074ac60, 0,
                  pit_path_methods_006f4060);
}

void __cdecl cpp_initializer_00525ed0() {
  initialize_path(state<0x00bd6910>, pit1_path_name_0074ac68, 0,
                  pit_path_methods_006f4060);
}
} // namespace nr2003::server
#endif
