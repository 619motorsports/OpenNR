#include "../platform/msvc_alias.h"
#if !defined(NR2003_EXTENDED_X87)
#error This unit requires the extended x87 compiler rule.
#endif

#include "x87_integer.h"
#include "x87_trig.h"

#if defined(NR2003_MAIN_VEHICLE_STATE_PIT_STALL_TRANSITIONS)
#include "../menus/lap_time_menu.h"
#include "../menus/sound_curves.h"
#include "../physics/model_wear.h"
#include "../physics/track_fields.h"
#include "../physics/track_path_geometry_dependencies.h"
#include "game_server_phase_service.h"
#include "game_server_session_transition.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reactions.h"
#include "task_scheduler.h"
#include "vehicle_state_startup.h"

#pragma STDC FENV_ACCESS ON

namespace nr::physics {
extern std::uint8_t track_path_field_00bd7914[4];
extern std::uint8_t track_path_field_00bdbdd3[1];
} // namespace nr::physics

namespace nr2003::menus {
extern const std::uint8_t lap_time_view_006ea4b8[8];
} // namespace nr2003::menus

namespace nr2003::core {
using menus::audio_fade_step_006ea4cc;
using menus::audio_percent_scale_006ea4a4;
using menus::exponential_curve_negative_one_006ea4a8;
using menus::lap_time_view_006ea4b8;
using nr::physics::coefficient_records_0074aa70;
using nr::physics::pit_lane_map_00bdbd98;
using nr::physics::race_interface_00538ae0;
using nr::physics::selected_model_00760b38;
using nr::physics::surface_quarter_006ea50c;
using nr::physics::track_constant_006ea4b0;
using nr::physics::track_field_three_006ea62c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_path_field_00bd7914;
using nr::physics::track_path_field_00bdbdd3;
using nr::physics::track_zero_006ea454;

extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t track_initial_rows_0074bb5c[8];
extern const std::uint8_t track_pair_scale_006e9810[4];
extern const std::uint8_t track_child_forward_scale_006f410c[4];
extern const std::uint8_t model_prepare_numerator_006e9818[4];

std::uint8_t __thiscall pit_exit_direction_allowed_0052e780(std::uint8_t *);

// Use the native members directly; speed and wrap helpers return in ST0.
long double __thiscall stall_selection_speed(TrackPitSelection *) NR_MSVC_ALIAS(
    "?speed_004fff80@TrackPitSelection@core@nr2003@@QAENXZ");
nr::physics::PitLaneSegment *__thiscall
stall_lane_segment(nr::physics::PitLaneMap *, std::int32_t) NR_MSVC_ALIAS(
    "?segment_00536260@PitLaneMap@physics@nr@@QAEPAUPitLaneSegment@23@H@Z");
long double __cdecl stall_forward_wrap(std::uint32_t, std::uint32_t) NR_MSVC_ALIAS(
    "?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z");
long double __cdecl stall_signed_wrap(std::uint32_t, std::uint32_t) NR_MSVC_ALIAS(
    "?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");

extern const float stall_approach_distance_floor_006f5104 =
    __builtin_bit_cast(float, 0xc1a00000u);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
  T value;
};

template <class T> volatile T &field(Byte *object, unsigned offset) {
  return reinterpret_cast<volatile Packed<T> *>(object + offset)->value;
}

template <class T> T read_raw(const void *ptr) {
  return reinterpret_cast<const volatile Packed<T> *>(ptr)->value;
}

template <class F> F vmethod(Byte *receiver, unsigned offset) {
  return field<F>(field<Byte *>(receiver, 0), offset);
}

enum : Word {
  pit_stall_receiver_offset = 0x00bd7924 - 0x00761000,
  pit_exit_receiver_offset = 0x00bd797c - 0x00761000,
};
constexpr float stall_approach_blend_scale_006f50f8 =
    __builtin_bit_cast(float, 0x44043d7au);
constexpr float stall_approach_lower_acceleration_006f50fc =
    __builtin_bit_cast(float, 0xbb94accbu);
constexpr float stall_approach_upper_acceleration_006f5100 =
    __builtin_bit_cast(float, 0xbb2d7442u);
constexpr float stall_exit_step_scale_006f5108 =
    __builtin_bit_cast(float, 0x3c821731u);
constexpr float stall_exit_cap_threshold_006f510c =
    __builtin_bit_cast(float, 0x3b94accbu);
constexpr float stall_exit_wrap_threshold_006f5110 =
    __builtin_bit_cast(float, 0xbf7d70a4u);

// Main [005281A0, 0052825E): returns the approach acceleration in ST0.
long double __cdecl pit_approach_acceleration_005281a0(Byte *car) {
  const float speed = field<float>(car, 0x1862);
  const float distance = field<float>(car, 0x1ca2);
  float max_decel = field<float>(car, 0x1972);
  if (pit_exit_direction_allowed_0052e780(car) != 0)
    max_decel = __builtin_bit_cast(float, 0x3b94accbu);

  if (!(distance > read_raw<float>(&audio_fade_step_006ea4cc)) &&
      !(distance < stall_approach_distance_floor_006f5104)) {
    return -static_cast<long double>(speed);
  }

  const long double decel =
      -(static_cast<long double>(speed) * static_cast<long double>(speed)) /
      (static_cast<long double>(distance) +
       static_cast<long double>(distance));
  if (decel > static_cast<long double>(stall_approach_upper_acceleration_006f5100))
    return static_cast<long double>(max_decel);
  if (decel < static_cast<long double>(stall_approach_lower_acceleration_006f50fc))
    return decel;
  return static_cast<long double>(max_decel) -
         ((static_cast<long double>(stall_approach_lower_acceleration_006f50fc) -
           static_cast<long double>(max_decel)) *
          (decel - static_cast<long double>(
                       stall_approach_upper_acceleration_006f5100)) *
          static_cast<long double>(stall_approach_blend_scale_006f50f8));
}
} // namespace

// Main [00528260, 0052844E): cap approach speed against lane, path, and
// braking limits.
void __cdecl cap_stall_approach_speed_00528260(Byte *car, float *target,
                                               Byte sample_mode) {
  const float pair_scale = read_raw<float>(track_pair_scale_006e9810);
  const float zero = read_raw<float>(&track_zero_006ea454);
  const float one = read_raw<float>(&track_one_006e97d8);
  float lane_limit = static_cast<float>(
      stall_selection_speed(
          reinterpret_cast<TrackPitSelection *>(field<Byte *>(car, 0x21e8))) -
      static_cast<long double>(pair_scale));
  auto *const segment = reinterpret_cast<Byte *>(stall_lane_segment(
      &pit_lane_map_00bdbd98,
      static_cast<std::int32_t>(field<Word>(field<Byte *>(car, 0x21e8), 0))));
  const float lane_pos = field<float>(segment, 0xb);
  if (lane_limit <= zero)
    lane_limit = __builtin_bit_cast(float, 0x4146872bu);

  if (*target < zero)
    *target = 0.0f;

  Byte *const path = field<Byte *>(car, 0x13bb);
  float path_speed = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *)>(path, 0x2c)(
      path, car, &path_speed);
  if (*target > path_speed)
    *target = path_speed;

  if (pit_exit_direction_allowed_0052e780(car) != 0) {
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
      static_cast<long double>(read_raw<float>(track_path_field_00bd7914)) *
      static_cast<long double>(lane_pos));
  Word sample_idx = 0;
  binding_store_rounded_integer(sample_idx,
                                static_cast<long double>(scaled_pos));

  Byte *const ctrl = field<Byte *>(car, 0x13b3);
  Byte *const active_path =
      vmethod<Byte *(__thiscall *)(Byte *, Byte *)>(ctrl, 0x4c)(ctrl, car);
  Byte *const rows = field<Byte *>(active_path, 0xc);
  const long double cos_heading = binding_cos(binding_atan(
      static_cast<long double>(field<float>(rows + sample_idx * 0x1cu, 0xc)),
      1.0L));
  lane_limit =
      static_cast<float>(cos_heading * static_cast<long double>(lane_limit));

  long double dist = stall_forward_wrap(field<Word>(car, 0x186a),
                                        __builtin_bit_cast(Word, lane_pos));
  if (dist < static_cast<long double>(one))
    dist = static_cast<long double>(one);

  const long double rate =
      ((static_cast<long double>(lane_limit) +
        static_cast<long double>(field<float>(car, 0x1872))) *
       (static_cast<long double>(lane_limit) -
        static_cast<long double>(field<float>(car, 0x1872)))) /
      (dist + dist);
  const float rate_f = static_cast<float>(rate);
  if (!(rate < static_cast<long double>(zero)))
    return;

  Byte *const race_if = reinterpret_cast<Byte *>(race_interface_00538ae0());
  const Word is_race =
      vmethod<Word(__thiscall *)(Byte *)>(race_if, 0x38)(race_if);
  const float gain = is_race != 0 ? read_raw<float>(&surface_quarter_006ea50c)
                                  : __builtin_bit_cast(float, 0x3ee66666u);
  const long double neg_limit =
      -(static_cast<long double>(gain) *
        static_cast<long double>(field<float>(car, 0x1972)));
  if (!(neg_limit > static_cast<long double>(rate_f)))
    return;

  const long double capped =
      (static_cast<long double>(field<float>(car, 0x1846)) +
       static_cast<long double>(field<float>(car, 0x1b8d)) +
       static_cast<long double>(read_raw<float>(&track_field_three_006ea62c))) *
          static_cast<long double>(rate_f) +
      static_cast<long double>(field<float>(car, 0x1872));
  if (capped < static_cast<long double>(*target))
    *target = static_cast<float>(capped);
}

// Main [005286C0, 00528886): use the live per-lane timer and pace limit.
void __cdecl cap_stall_exit_speed_005286c0(Byte *car, float *target) {
  if (!in_server_005f8890())
    return;

  const Word lane = field<Word>(field<Byte *>(car, 0x21e8), 0);
  Byte *const timer =
      reinterpret_cast<Byte *>(race_interface_00538ae0()) + lane * 12u + 0x85;
  long double remaining;
  if (field<Word>(timer, 4) == 0 && field<Word>(timer, 8) == 0xbff00000u) {
    remaining =
        static_cast<long double>(read_raw<double>(lap_time_view_006ea4b8));
  } else {
    const long double now =
        vmethod<long double(__thiscall *)(Byte *)>(timer, 0)(timer);
    if (now > static_cast<long double>(field<double>(timer, 4))) {
      remaining =
          static_cast<long double>(read_raw<double>(&track_constant_006ea4b0));
    } else {
      remaining = static_cast<long double>(field<double>(timer, 4)) -
                  vmethod<long double(__thiscall *)(Byte *)>(timer, 0)(timer);
    }
  }
  const float remaining_f = static_cast<float>(remaining);
  if (remaining ==
      static_cast<long double>(
          read_raw<float>(&exponential_curve_negative_one_006ea4a8)))
    return;

  auto *const segment = reinterpret_cast<Byte *>(stall_lane_segment(
      &pit_lane_map_00bdbd98,
      static_cast<std::int32_t>(field<Word>(field<Byte *>(car, 0x21e8), 0))));
  const float one = read_raw<float>(&track_one_006e97d8);
  const float percent = read_raw<float>(&audio_percent_scale_006ea4a4);
  const long double raw_distance =
      stall_signed_wrap(field<Word>(car, 0x186a), field<Word>(segment, 0xf)) -
      static_cast<long double>(one);
  float distance = static_cast<float>(raw_distance);
  if (raw_distance < static_cast<long double>(percent) &&
      distance > stall_exit_wrap_threshold_006f5110) {
    distance = __builtin_bit_cast(float, 0x3c23d70au);
  } else if (!(distance >= percent)) {
    return;
  }

  const float pair_scale = read_raw<float>(track_pair_scale_006e9810);
  long double pit_speed =
      stall_selection_speed(
          reinterpret_cast<TrackPitSelection *>(field<Byte *>(car, 0x21e8))) -
      static_cast<long double>(pair_scale);
  if (pit_speed <
      static_cast<long double>(read_raw<float>(&server_phase_margin_006f3fe8))) {
    const float pace_limit = read_raw<float>(
        reinterpret_cast<const Byte *>(coefficient_records_0074aa70) +
        pace_speed_limit_offset);
    pit_speed = static_cast<long double>(pace_limit) *
                static_cast<long double>(pair_scale);
  }

  const long double travel_time =
      static_cast<long double>(distance) / pit_speed +
      static_cast<long double>(one);
  const long double scaled_remaining =
      static_cast<long double>(remaining_f) *
      static_cast<long double>(
          read_raw<float>(track_child_forward_scale_006f410c));
  if (!(scaled_remaining < travel_time))
    return;

  long double rate =
      (static_cast<long double>(field<float>(car, 0x1872)) *
       static_cast<long double>(field<float>(car, 0x1872))) /
      static_cast<long double>(distance);
  bool apply = false;
  if (distance < read_raw<float>(&audio_fade_step_006ea4cc)) {
    rate = static_cast<long double>(
        read_raw<float>(model_prepare_numerator_006e9818));
    apply = true;
  } else if (rate >
             static_cast<long double>(stall_exit_cap_threshold_006f510c)) {
    apply = true;
  }

  if (apply) {
    const float zero = read_raw<float>(&track_zero_006ea454);
    long double new_speed =
        static_cast<long double>(field<float>(car, 0x1872)) -
        rate * static_cast<long double>(
                   read_raw<float>(&track_field_three_006ea62c));
    if (new_speed < static_cast<long double>(zero))
      new_speed = static_cast<long double>(zero);
    if (new_speed < static_cast<long double>(*target))
      *target = static_cast<float>(new_speed);
  }
  field<Word>(car, 0x1b2e) = 0;
}

namespace {
// Main [0052BEC0, 0052BEE0): clear the selected bit in the live car mask.
void __thiscall clear_pit_exit_flag_0052bec0(Byte *car, Word bit) {
  field<Word>(car, 0x16ba) &= ~(1u << (bit & 31u));
}
} // namespace

// Main [00527EC0, 00527FA9): build the stall-entry cubic from the geometry
// callback's sampled target point.
void __thiscall begin_pit_stall_enter_00527ec0(Byte *self, Byte *car) {
  if (read_raw<Byte>(track_path_field_00bdbdd3) != 0) {
    field<Byte *>(car, 0x13bb) = select_pit_path_00526400(car);
  } else {
    const Word index = field<Word>(field<Byte *>(car, 0x21e8), 0);
    field<Byte *>(car, 0x13bb) =
        reinterpret_cast<Byte *const *>(track_initial_rows_0074bb5c)[index];
  }

  Byte *const path = field<Byte *>(car, 0x13bb);
  field<Byte *>(car, 0x13bf) =
      vmethod<Byte *(__thiscall *)(Byte *)>(path, 8)(path);

  Word end_pos = 0;
  Word end_lat = 0;
  Word end_slope = 0;
  Byte *const geom = field<Byte *>(car, 0x13a3);
  vmethod<void(__thiscall *)(Byte *, Byte *, Word *, Word *, Word *)>(
      geom, 0x14)(geom, car, &end_pos, &end_lat, &end_slope);

  const float start_slope = static_cast<float>(
      static_cast<long double>(field<float>(car, 0x188a)) /
      static_cast<long double>(field<float>(car, 0x1872)));
  build_stall_cubic_00526970(self, car, field<Word>(car, 0x186a),
                             field<Word>(car, 0x1886),
                             __builtin_bit_cast(Word, start_slope), end_pos,
                             end_lat, end_slope);

  field<float>(car, 0x1b3c) = static_cast<float>(
      stall_forward_wrap(field<Word>(car, 0x186a), end_pos));
  field<Word>(car, 0x1b54) = field<Word>(car, 0x186a);
  field<Word>(car, 0x1b50) = field<Word>(car, 0x1886);
  field<Word>(car, 0x1b5c) = 0;
  field<Word>(car, 0x1986) = 0;
}

// Main [00527FB0, 00528035): advance the stall-entry cubic and transition to
// PitStall once progress reaches the entry threshold.
void __thiscall step_pit_stall_enter_00527fb0(Byte *self, Byte *car) {
  advance_stall_cubic_005269e0(self, car);
  update_stall_distance_00528040(car);
  const bool ready = field<float>(car, 0x1b5c) >= stall_entry_progress_006efac8;
  field<Word>(car, 0x1b1e) = 0x24u;
  if (!ready)
    return;

  field<Byte>(car, 0x1b60) =
      static_cast<Byte>(car != reinterpret_cast<Byte *>(selected_model_00760b38));
  Byte *const receiver = main_zero_state_00761000 + pit_stall_receiver_offset;
  if (field<Byte *>(car, 0x13b7) == nullptr) {
    field<Byte *>(car, 0x1b91) = receiver;
    field<Byte *>(car, 0x13b7) = receiver;
    field<Byte *>(car, 0x13b3) = receiver;
    vmethod<void(__thiscall *)(Byte *, Byte *)>(receiver, 0)(receiver, car);
  } else {
    field<Byte *>(car, 0x13b7) = receiver;
    field<Byte>(car, 0x16b9) = 1;
  }
}

// Main [005280E0, 0052819D): compute capped stall-entry acceleration and
// evaluate the cubic steering outputs.
void __thiscall steer_pit_stall_enter_005280e0(Byte *self, Byte *car,
                                               float *out0, float *out1,
                                               float *out2) {
  float sample_scale = 0.0f;
  float sample_gain = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *)>(self, 0x38)(
      self, car, &sample_gain, &sample_scale);

  const long double accel = pit_approach_acceleration_005281a0(car);
  const long double delta_v =
      accel * static_cast<long double>(sample_scale) *
      static_cast<long double>(read_raw<float>(&track_field_three_006ea62c));
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  cap_stall_approach_speed_00528260(car, &capped_v, 1);

  field<float>(car, 0x1986) = static_cast<float>(
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(read_raw<float>(&session_packet_third_006f49d0)));
  evaluate_stall_cubic_00526a40(self, car, out0, out1, out2);

  if (field<float>(car, 0x1872) > read_raw<float>(&track_zero_006ea454)) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *out2 = static_cast<float>(term / (v * v) + static_cast<long double>(*out2));
  }
}

// Main [00528450, 0052846F).
void __thiscall speed_pit_stall_enter_00528450(Byte *, Byte *car,
                                               float *output) {
  *output = static_cast<float>(
      static_cast<long double>(field<float>(car, 0x1986)) *
          static_cast<long double>(
              read_raw<float>(&track_field_three_006ea62c)) +
      static_cast<long double>(field<float>(car, 0x1872)));
}

// Main [00528470, 0052856D): prepare the cubic with the rounded row index,
// then store progress span using the signed wrap.
void __thiscall begin_pit_stall_exit_00528470(Byte *self, Byte *car) {
  if (read_raw<Byte>(track_path_field_00bdbdd3) != 0) {
    field<Byte *>(car, 0x13bb) = select_pit_path_00526400(car);
  } else {
    const Word index = field<Word>(field<Byte *>(car, 0x21e8), 0);
    field<Byte *>(car, 0x13bb) =
        reinterpret_cast<Byte *const *>(track_initial_rows_0074bb5c)[index];
  }

  Byte *const path = field<Byte *>(car, 0x13bb);
  Byte *const rows = vmethod<Byte *(__thiscall *)(Byte *)>(path, 8)(path);
  field<Byte *>(car, 0x13bf) = rows;

  const Word end_pos = field<Word>(car, 0x1c86);
  const Word end_lat = field<Word>(car, 0x1c8a);
  const float scaled = static_cast<float>(
      static_cast<long double>(read_raw<float>(track_path_field_00bd7914)) *
      static_cast<long double>(__builtin_bit_cast(float, end_pos)));
  Word sample_idx = 0;
  binding_store_rounded_integer(sample_idx, static_cast<long double>(scaled));
  const float end_slope = field<float>(rows + sample_idx * 0x1cu, 0xc);

  build_stall_cubic_00526970(self, car, field<Word>(car, 0x186a),
                             field<Word>(car, 0x1886), field<Word>(car, 0x18a6),
                             end_pos, end_lat,
                             __builtin_bit_cast(Word, end_slope));

  field<float>(car, 0x1b3c) = static_cast<float>(
      stall_signed_wrap(field<Word>(car, 0x186a), end_pos));
  field<Word>(car, 0x1b54) = field<Word>(car, 0x186a);
  field<Word>(car, 0x1b50) = field<Word>(car, 0x1886);
  field<Word>(car, 0x1b5c) = 0;
  field<Word>(car, 0x1986) = 0;
}

// Main [00528570, 005285E9): publish the distinct PitExit receiver after the
// cubic completes.
void __thiscall step_pit_stall_exit_00528570(Byte *self, Byte *car) {
  advance_stall_cubic_005269e0(self, car);
  if (!(field<float>(car, 0x1b5c) >= read_raw<float>(&track_one_006e97d8)))
    return;

  clear_pit_exit_flag_0052bec0(car, 4);
  Byte *const receiver = main_zero_state_00761000 + pit_exit_receiver_offset;
  if (field<Byte *>(car, 0x13b7) == nullptr) {
    field<Byte *>(car, 0x1b91) = receiver;
    field<Byte *>(car, 0x13b7) = receiver;
    field<Byte *>(car, 0x13b3) = receiver;
    vmethod<void(__thiscall *)(Byte *, Byte *)>(receiver, 0)(receiver, car);
    field<Byte>(car, 0x16b9) = 1;
  } else {
    field<Byte>(car, 0x16b9) = 1;
    field<Byte *>(car, 0x13b7) = receiver;
    field<Byte>(car, 0x16b9) = 1;
  }
}

// Main [005285F0, 005286B2): approach and exit caps update the target before
// evaluating the stall cubic.
void __thiscall steer_pit_stall_exit_005285f0(Byte *self, Byte *car,
                                              float *out0, float *out1,
                                              float *out2) {
  float sample_scale = 0.0f;
  float sample_gain = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *)>(self, 0x38)(
      self, car, &sample_gain, &sample_scale);

  const long double delta_v =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(stall_exit_step_scale_006f5108);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  cap_stall_approach_speed_00528260(car, &capped_v, 1);
  cap_stall_exit_speed_005286c0(car, &capped_v);

  field<float>(car, 0x1986) = static_cast<float>(
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(read_raw<float>(&session_packet_third_006f49d0)));
  evaluate_stall_cubic_00526a40(self, car, out0, out1, out2);

  if (field<float>(car, 0x1872) > read_raw<float>(&track_zero_006ea454)) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *out2 = static_cast<float>(term / (v * v) + static_cast<long double>(*out2));
  }
}

// Main [00528890, 005288AF).
void __thiscall speed_pit_stall_exit_00528890(Byte *, Byte *car,
                                              float *output) {
  *output = static_cast<float>(
      static_cast<long double>(field<float>(car, 0x1986)) *
          static_cast<long double>(
              read_raw<float>(&track_field_three_006ea62c)) +
      static_cast<long double>(field<float>(car, 0x1872)));
}

// Main [00529770, 00529779): slot 17 reads the Enter table's final float.
long double __thiscall stall_overlay_lookahead_00529770(Byte *, Word) {
  return static_cast<long double>(read_raw<float>(
      reinterpret_cast<const Byte *>(&pit_stall_enter_methods_006f4b90) +
      0x6c));
}

// Main 006F4B90: 27 callbacks followed by the shared lookahead.
const MainPitStallEnterMethods pit_stall_enter_methods_006f4b90{
    {reinterpret_cast<std::uint32_t>(&begin_pit_stall_enter_00527ec0),
     reinterpret_cast<std::uint32_t>(&no_action_005296b0),
     reinterpret_cast<std::uint32_t>(&zero_005296c0),
     reinterpret_cast<std::uint32_t>(&forward_00526740),
     reinterpret_cast<std::uint32_t>(&forward_00526770),
     reinterpret_cast<std::uint32_t>(&forward_00526800),
     reinterpret_cast<std::uint32_t>(&forward_00526830),
     reinterpret_cast<std::uint32_t>(&forward_00526860),
     reinterpret_cast<std::uint32_t>(&stall_segment_speed_00526880),
     reinterpret_cast<std::uint32_t>(&step_pit_stall_enter_00527fb0),
     reinterpret_cast<std::uint32_t>(&steer_pit_stall_enter_005280e0),
     reinterpret_cast<std::uint32_t>(&speed_pit_stall_enter_00528450),
     reinterpret_cast<std::uint32_t>(&path_is_spline_00529760),
     reinterpret_cast<std::uint32_t>(&stall_speed_ratio_005268a0),
     reinterpret_cast<std::uint32_t>(&stall_cubic_direction_00526ae0),
     reinterpret_cast<std::uint32_t>(&forward_005268f0),
     reinterpret_cast<std::uint32_t>(&forward_00526910),
     reinterpret_cast<std::uint32_t>(&stall_overlay_lookahead_00529770),
     reinterpret_cast<std::uint32_t>(&forward_00526930),
     reinterpret_cast<std::uint32_t>(&stall_path_00526b50),
     reinterpret_cast<std::uint32_t>(&stall_path_00526b60),
     reinterpret_cast<std::uint32_t>(&stop_kind_005296d0),
     reinterpret_cast<std::uint32_t>(&false_005296e0),
     reinterpret_cast<std::uint32_t>(&identity_005296f0),
     reinterpret_cast<std::uint32_t>(&identity_00529700),
     reinterpret_cast<std::uint32_t>(&identity_00529710),
     reinterpret_cast<std::uint32_t>(&identity_00529720)},
    __builtin_bit_cast(float, 0x42accccdu)};

// Main [006F4C00, 006F4C70): slot 17 still reads the Enter table's tail.
extern const std::uint32_t pit_stall_exit_methods_006f4c00[28] = {
    reinterpret_cast<std::uint32_t>(&begin_pit_stall_exit_00528470),
    reinterpret_cast<std::uint32_t>(&no_action_005296b0),
    reinterpret_cast<std::uint32_t>(&zero_005296c0),
    reinterpret_cast<std::uint32_t>(&forward_00526740),
    reinterpret_cast<std::uint32_t>(&forward_00526770),
    reinterpret_cast<std::uint32_t>(&forward_00526800),
    reinterpret_cast<std::uint32_t>(&forward_00526830),
    reinterpret_cast<std::uint32_t>(&forward_00526860),
    reinterpret_cast<std::uint32_t>(&stall_segment_speed_00526880),
    reinterpret_cast<std::uint32_t>(&step_pit_stall_exit_00528570),
    reinterpret_cast<std::uint32_t>(&steer_pit_stall_exit_005285f0),
    reinterpret_cast<std::uint32_t>(&speed_pit_stall_exit_00528890),
    reinterpret_cast<std::uint32_t>(&path_is_spline_00529760),
    reinterpret_cast<std::uint32_t>(&stall_speed_ratio_005268a0),
    reinterpret_cast<std::uint32_t>(&stall_cubic_direction_00526ae0),
    reinterpret_cast<std::uint32_t>(&forward_005268f0),
    reinterpret_cast<std::uint32_t>(&forward_00526910),
    reinterpret_cast<std::uint32_t>(&stall_overlay_lookahead_00529770),
    reinterpret_cast<std::uint32_t>(&forward_00526930),
    reinterpret_cast<std::uint32_t>(&stall_path_00526b50),
    reinterpret_cast<std::uint32_t>(&stall_path_00526b60),
    reinterpret_cast<std::uint32_t>(&stop_kind_005296d0),
    reinterpret_cast<std::uint32_t>(&false_005296e0),
    reinterpret_cast<std::uint32_t>(&identity_005296f0),
    reinterpret_cast<std::uint32_t>(&identity_00529700),
    reinterpret_cast<std::uint32_t>(&identity_00529710),
    reinterpret_cast<std::uint32_t>(&identity_00529720),
    0};

namespace {
char pit_stall_enter_name_0074bb78[] = "PitStallEnter";
char pit_stall_exit_name_0074bb88[] = "PitStallExit";
enum : Word {
  pit_stall_enter_offset = 0x00bd7970 - 0x00761000,
  pit_stall_exit_offset = 0x00bd7894 - 0x00761000,
};

// Main [00526150, 0052616F): name, ID, then table; no other stores.
void __cdecl write_pit_stall_enter_00526150() {
  Byte *const object = main_zero_state_00761000 + pit_stall_enter_offset;
  field<const char *>(object, 4) = pit_stall_enter_name_0074bb78;
  field<Word>(object, 8) = 2;
  field<const void *>(object, 0) = &pit_stall_enter_methods_006f4b90;
}

// Main [00526180, 0052619F): name, ID, then table.
void __cdecl write_pit_stall_exit_00526180() {
  Byte *const object = main_zero_state_00761000 + pit_stall_exit_offset;
  field<const char *>(object, 4) = pit_stall_exit_name_0074bb88;
  field<Word>(object, 8) = 3;
  field<const void *>(object, 0) = pit_stall_exit_methods_006f4c00;
}
} // namespace

// Main CRT2255: 0071D33C -> 00526140 -> 00526150.
void __cdecl cpp_initializer_00526140() { write_pit_stall_enter_00526150(); }

// Main CRT2256: [00526170, 00526175), 0071D340 -> 00526170 -> 00526180.
void __cdecl cpp_initializer_00526170() { write_pit_stall_exit_00526180(); }
} // namespace nr2003::core

#else
#include "server_pit_stall.h"

#include "game_server_track_wrap.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {
extern Byte server_zero_state_00760000[0x84f000];
extern void *selected_model_0075fba8;
extern const Word session_one_006e87d8;
extern const Word session_zero_006e9454;

void __cdecl cap_pit_exit_speed_00527d70(Byte *, float *, Byte);
void __cdecl audit_pit_exit_speed_005281d0(Byte *, float *);

namespace {
template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
  T value;
};

template <class T> volatile T &field(Byte *object, unsigned offset) {
  return reinterpret_cast<volatile Packed<T> *>(object + offset)->value;
}

template <class F> F vmethod(Byte *receiver, unsigned offset) {
  return field<F>(field<Byte *>(receiver, 0), offset);
}

enum : Word {
  pit_stall_receiver_offset = 0x00bd6994 - 0x00760000,
  pit_exit_receiver_offset = 0x00bd69ec - 0x00760000,
  pit_path_switch_offset = 0x00bdae43 - 0x00760000,
  pit_sample_scale_offset = 0x00bd6984 - 0x00760000,
};

constexpr float stall_entry_progress_006eeac8 =
    __builtin_bit_cast(float, 0x3f7ae148u);
constexpr float stall_acceleration_scale_006f39d0 =
    __builtin_bit_cast(float, 0x3eaaaaabu);
constexpr float stall_exit_speed_step_006f4108 =
    __builtin_bit_cast(float, 0x3c821731u);

// Server 0052B9D0.
Byte *__thiscall clear_stall_flag_0052b9d0(Byte *car, Word bit) {
  field<Word>(car, 0x16ba) &= ~(1u << (bit & 31u));
  return car;
}
} // namespace

// Server 005279D0: build the stall-entry cubic from the geometry callback.
void __thiscall begin_pit_stall_enter_005279d0(Byte *self, Byte *car) {
  if (field<Byte>(server_zero_state_00760000, pit_path_switch_offset) != 0) {
    field<Byte *>(car, 0x13bb) = select_pit_path_00525f10(car);
  } else {
    const Word index = field<Word>(field<Byte *>(car, 0x21e8), 0);
    field<Byte *>(car, 0x13bb) = stop_paths_0074abc4[index];
  }

  Byte *const path = field<Byte *>(car, 0x13bb);
  field<Byte *>(car, 0x13bf) =
      vmethod<Byte *(__thiscall *)(Byte *)>(path, 8)(path);

  Word end_pos = 0;
  Word end_lat = 0;
  Word end_slope = 0;
  Byte *const geom = field<Byte *>(car, 0x13a3);
  vmethod<void(__thiscall *)(Byte *, Byte *, Word *, Word *, Word *)>(
      geom, 0x14)(geom, car, &end_pos, &end_lat, &end_slope);

  const float start_slope = static_cast<float>(
      static_cast<long double>(field<float>(car, 0x188a)) /
      static_cast<long double>(field<float>(car, 0x1872)));
  build_stall_cubic_00526480(self, car, field<Word>(car, 0x186a),
                             field<Word>(car, 0x1886),
                             __builtin_bit_cast(Word, start_slope), end_pos,
                             end_lat, end_slope);

  field<float>(car, 0x1b3c) = static_cast<float>(
      track_pair_forward_wrap_005168ba(field<Word>(car, 0x186a), end_pos));
  field<Word>(car, 0x1b54) = field<Word>(car, 0x186a);
  field<Word>(car, 0x1b50) = field<Word>(car, 0x1886);
  field<Word>(car, 0x1b5c) = 0;
  field<Word>(car, 0x1986) = 0;
}

// Server 00527AC0: publish to the PitStall arena receiver once progress
// reaches the entry threshold.
void __thiscall step_pit_stall_enter_00527ac0(Byte *self, Byte *car) {
  advance_stall_cubic_005264f0(self, car);
  update_stall_distance_00527b50(car);
  const bool ready = field<float>(car, 0x1b5c) >= stall_entry_progress_006eeac8;
  field<Word>(car, 0x1b1e) = 0x24u;
  if (!ready)
    return;

  field<Byte>(car, 0x1b60) =
      static_cast<Byte>(car != reinterpret_cast<Byte *>(selected_model_0075fba8));
  Byte *const receiver = server_zero_state_00760000 + pit_stall_receiver_offset;
  if (field<Byte *>(car, 0x13b7) == nullptr) {
    field<Byte *>(car, 0x1b91) = receiver;
    field<Byte *>(car, 0x13b7) = receiver;
    field<Byte *>(car, 0x13b3) = receiver;
    vmethod<void(__thiscall *)(Byte *, Byte *)>(receiver, 0)(receiver, car);
  } else {
    field<Byte *>(car, 0x13b7) = receiver;
    field<Byte>(car, 0x16b9) = 1;
  }
}

// Server 00527BF0: compute capped stall-entry acceleration and evaluate the
// cubic steering outputs.
void __thiscall steer_pit_stall_enter_00527bf0(Byte *self, Byte *car,
                                               float *out0, float *out1,
                                               float *out2) {
  float sample_scale = 0.0f;
  float sample_gain = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *)>(self, 0x38)(
      self, car, &sample_gain, &sample_scale);

  const long double accel = pit_approach_acceleration_00527cb0(car);
  const long double delta_v =
      accel * static_cast<long double>(sample_scale) *
      static_cast<long double>(pit_speed_step_006e962c);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  cap_pit_exit_speed_00527d70(car, &capped_v, 1);

  field<float>(car, 0x1986) = static_cast<float>(
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(stall_acceleration_scale_006f39d0));
  evaluate_stall_cubic_00526550(self, car, out0, out1, out2);

  if (field<float>(car, 0x1872) >
      __builtin_bit_cast(float, session_zero_006e9454)) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *out2 = static_cast<float>(term / (v * v) + static_cast<long double>(*out2));
  }
}

// Server 00527F60.
void __thiscall speed_pit_stall_enter_00527f60(Byte *, Byte *car,
                                               float *output) {
  *output = static_cast<float>(
      static_cast<long double>(field<float>(car, 0x1986)) *
          static_cast<long double>(pit_speed_step_006e962c) +
      static_cast<long double>(field<float>(car, 0x1872)));
}

// Server 00527F80: prepare the exit cubic with the rounded row index.
void __thiscall begin_pit_stall_exit_00527f80(Byte *self, Byte *car) {
  if (field<Byte>(server_zero_state_00760000, pit_path_switch_offset) != 0) {
    field<Byte *>(car, 0x13bb) = select_pit_path_00525f10(car);
  } else {
    const Word index = field<Word>(field<Byte *>(car, 0x21e8), 0);
    field<Byte *>(car, 0x13bb) = stop_paths_0074abc4[index];
  }

  Byte *const path = field<Byte *>(car, 0x13bb);
  Byte *const rows = vmethod<Byte *(__thiscall *)(Byte *)>(path, 8)(path);
  field<Byte *>(car, 0x13bf) = rows;

  const Word end_pos = field<Word>(car, 0x1c86);
  const Word end_lat = field<Word>(car, 0x1c8a);
  const float scaled = static_cast<float>(
      static_cast<long double>(
          field<float>(server_zero_state_00760000, pit_sample_scale_offset)) *
      static_cast<long double>(__builtin_bit_cast(float, end_pos)));
  Word sample_idx = 0;
  core::binding_store_rounded_integer(sample_idx,
                                      static_cast<long double>(scaled));
  const float end_slope = field<float>(rows + sample_idx * 0x1cu, 0xc);

  build_stall_cubic_00526480(self, car, field<Word>(car, 0x186a),
                             field<Word>(car, 0x1886), field<Word>(car, 0x18a6),
                             end_pos, end_lat,
                             __builtin_bit_cast(Word, end_slope));

  field<float>(car, 0x1b3c) = static_cast<float>(
      track_pair_wrap_0051684a(field<Word>(car, 0x186a), end_pos));
  field<Word>(car, 0x1b54) = field<Word>(car, 0x186a);
  field<Word>(car, 0x1b50) = field<Word>(car, 0x1886);
  field<Word>(car, 0x1b5c) = 0;
  field<Word>(car, 0x1986) = 0;
}

// Server 00528080: complete the exit into the live ordinary PitExit receiver.
void __thiscall step_pit_stall_exit_00528080(Byte *self, Byte *car) {
  advance_stall_cubic_005264f0(self, car);
  if (!(field<float>(car, 0x1b5c) >=
        __builtin_bit_cast(float, session_one_006e87d8)))
    return;

  clear_stall_flag_0052b9d0(car, 4);
  Byte *const receiver = server_zero_state_00760000 + pit_exit_receiver_offset;
  if (field<Byte *>(car, 0x13b7) == nullptr) {
    field<Byte *>(car, 0x1b91) = receiver;
    field<Byte *>(car, 0x13b7) = receiver;
    field<Byte *>(car, 0x13b3) = receiver;
    vmethod<void(__thiscall *)(Byte *, Byte *)>(receiver, 0)(receiver, car);
    field<Byte>(car, 0x16b9) = 1;
  } else {
    field<Byte>(car, 0x16b9) = 1;
    field<Byte *>(car, 0x13b7) = receiver;
    field<Byte>(car, 0x16b9) = 1;
  }
}

// Server 00528100: fixed exit speed factor followed by exit cap and audit.
void __thiscall steer_pit_stall_exit_00528100(Byte *self, Byte *car,
                                              float *out0, float *out1,
                                              float *out2) {
  float sample_scale = 0.0f;
  float sample_gain = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *)>(self, 0x38)(
      self, car, &sample_gain, &sample_scale);

  const long double delta_v =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(stall_exit_speed_step_006f4108);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  cap_pit_exit_speed_00527d70(car, &capped_v, 1);
  audit_pit_exit_speed_005281d0(car, &capped_v);

  field<float>(car, 0x1986) = static_cast<float>(
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(stall_acceleration_scale_006f39d0));
  evaluate_stall_cubic_00526550(self, car, out0, out1, out2);

  if (field<float>(car, 0x1872) >
      __builtin_bit_cast(float, session_zero_006e9454)) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *out2 = static_cast<float>(term / (v * v) + static_cast<long double>(*out2));
  }
}

// Server 005283A0.
void __thiscall speed_pit_stall_exit_005283a0(Byte *, Byte *car,
                                              float *output) {
  *output = static_cast<float>(
      static_cast<long double>(field<float>(car, 0x1986)) *
          static_cast<long double>(pit_speed_step_006e962c) +
      static_cast<long double>(field<float>(car, 0x1872)));
}
} // namespace nr2003::server
#endif
