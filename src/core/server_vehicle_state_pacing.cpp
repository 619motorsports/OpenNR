#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error This unit requires the extended x87 compiler rule.
#endif

#if defined(NR2003_MAIN_VEHICLE_STATE_PACING)
#include "game_server_session_transition.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reactions.h"
#include "vehicle_state_startup.h"
#include "physics/coefficient_table.h"
#include "physics/track_fields.h"
#include "physics/track_frame.h"
#include "physics/track_path_geometry.h"
#include "physics/track_path_geometry_dependencies.h"
#include "physics/track_path_startup_state.h"
#include <cstdint>

namespace nr::physics {
extern std::uint8_t track_path_field_00bd78a0[0x1c];
extern std::uint8_t track_path_field_00bd78bc[0x1c];
extern std::uint8_t track_path_field_00bdbdd3[1];
extern std::uint8_t track_path_field_00bdbdd8[4];
extern std::uint8_t track_path_field_00bdbddc[4];
extern std::uint8_t track_path_field_00bdbde0[4];
extern std::uint8_t track_path_field_00bdbde4[4];
} // namespace nr::physics

namespace nr2003::core {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr::physics::coefficient_records_0074aa70;
using nr::physics::compare_track_path_range_0052f2c0;
using nr::physics::pit_lane_map_00bdbd98;
using nr::physics::track_constant_006ea478;
using nr::physics::track_field_three_006ea62c;
using nr::physics::track_half_006ea44c;
using nr::physics::track_length_00516e1a;
using nr::physics::track_one_006e97d8;
using nr::physics::track_path_field_00bd78a0;
using nr::physics::track_path_field_00bd78bc;
using nr::physics::track_path_field_00bdbdd3;
using nr::physics::track_path_field_00bdbdd4;
using nr::physics::track_path_field_00bdbdd8;
using nr::physics::track_path_field_00bdbddc;
using nr::physics::track_path_field_00bdbde0;
using nr::physics::track_path_field_00bdbde4;
using nr::physics::track_zero_006ea454;

extern Byte track_initial_rows_0074bb5c[8];
extern Byte main_zero_state_00761000[0x84f000];
extern Byte track_pair_default_00bd7954[0x34];
extern const Byte track_pair_scale_006e9810[4];
extern Byte track_notify_rows_00749378[4];
Byte __cdecl lateral_crosses_boundary_005164da(const void *, float, float);

// The native selection-speed and wrap helpers return their result in ST0.
long double __thiscall pit_exit_selection_speed(TrackPitSelection *) NR_MSVC_ALIAS(
    "?speed_004fff80@TrackPitSelection@core@nr2003@@QAENXZ");
nr::physics::PitLaneSegment *__thiscall
pit_exit_lane_segment(nr::physics::PitLaneMap *, std::int32_t) NR_MSVC_ALIAS(
    "?segment_00536260@PitLaneMap@physics@nr@@QAEPAUPitLaneSegment@23@H@Z");
long double __cdecl pacing_forward_wrap(Word, Word) NR_MSVC_ALIAS(
    "?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z");
long double __cdecl pacing_signed_wrap(Word, Word) NR_MSVC_ALIAS(
    "?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");

extern const float pit_transition_step_scale_006f5114 =
    __builtin_bit_cast(float, 0x4019999au);

namespace {
#ifdef _WIN32
template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
#else
template <class T> struct [[gnu::may_alias]] Packed {
#endif
  T value;
};

template <class T> volatile T &field(Byte *object, unsigned offset = 0) {
  return reinterpret_cast<volatile Packed<T> *>(object + offset)->value;
}

template <class T> T read_raw(const void *ptr) {
  return reinterpret_cast<const volatile Packed<T> *>(ptr)->value;
}

template <class F> F vmethod(Byte *receiver, unsigned offset) {
  return field<F>(field<Byte *>(receiver, 0), offset);
}
} // namespace

// Main [00527B10, 00527B15): return receiver and discard the car argument.
Byte *__thiscall pit_spline_reference_00527b10(Byte *self, Byte *) {
  return self;
}

namespace {
struct MainPitEnvelope {
  float high;
  float center;
  float low;
};

MainPitEnvelope sample_pit_envelope(Byte *path, Byte *car) {
  const Word row = field<Word>(car, 0x186e);
  Byte *const ref = pit_spline_reference_00527b10(path, car);
  const unsigned offset = row * 0x1cu + 0x14u;
  const float high = field<float>(field<Byte *>(ref, 0x10), offset);
  const float center = field<float>(field<Byte *>(ref, 0x0c), offset);
  const float low = field<float>(field<Byte *>(ref, 0x14), offset);
  return {high, center, low};
}

bool crosses_pit_envelope(Byte *car, const MainPitEnvelope &env) {
  const float lateral = field<float>(car, 0x1886);
  if (lateral > env.high &&
      lateral_crosses_boundary_005164da(field<Byte *>(car, 0x5ae), env.high,
                                        lateral) != 0) {
    return true;
  }
  return lateral < env.low &&
         lateral_crosses_boundary_005164da(field<Byte *>(car, 0x5ae), lateral,
                                           env.low) != 0;
}

long double score_pit_envelope(Byte *car, const MainPitEnvelope &env) {
  const float one = read_raw<float>(&track_one_006e97d8);
  const long double lateral =
      static_cast<long double>(field<float>(car, 0x1886));
  if (lateral > static_cast<long double>(env.high))
    return (lateral - static_cast<long double>(env.high)) +
           static_cast<long double>(one);
  if (lateral > static_cast<long double>(env.center)) {
    return (lateral - static_cast<long double>(env.center)) /
           (static_cast<long double>(env.high) -
            static_cast<long double>(env.center));
  }
  if (lateral > static_cast<long double>(env.low)) {
    return (static_cast<long double>(env.center) - lateral) /
           (static_cast<long double>(env.center) -
            static_cast<long double>(env.low));
  }
  return (static_cast<long double>(env.low) - lateral) +
         static_cast<long double>(one);
}
} // namespace

// Main [00526400, 00526740), paired with Server [00525F10, 00526250).
Byte *__cdecl select_pit_path_00526400(Byte *car) {
  if (field<Byte *>(car, 0x5ae) == nullptr) {
    const Word index = field<Word>(field<Byte *>(car, 0x21e8), 0);
    return reinterpret_cast<Byte *const *>(track_initial_rows_0074bb5c)[index];
  }

  if (compare_track_path_range_0052f2c0(field<float>(car, 0x186a),
                                        read_raw<float>(track_path_field_00bdbdd8),
                                        read_raw<float>(track_path_field_00bdbddc))) {
    return track_path_field_00bd78a0;
  }
  if (compare_track_path_range_0052f2c0(field<float>(car, 0x186a),
                                        read_raw<float>(track_path_field_00bdbde0),
                                        read_raw<float>(track_path_field_00bdbde4))) {
    return track_path_field_00bd78bc;
  }

  const Word kind = field<Word>(field<Byte *>(car, 0x5ae), 0x50);
  if (kind == 2 || kind == 4) {
    const float wrapped = static_cast<float>(pacing_forward_wrap(
        field<Word>(car, 0x186a), read_raw<Word>(&track_path_field_00bdbdd4)));
    const long double half_length =
        static_cast<long double>(track_length_00516e1a()) *
        static_cast<long double>(read_raw<float>(&track_half_006ea44c));
    return half_length > static_cast<long double>(wrapped)
               ? track_path_field_00bd78bc
               : track_path_field_00bd78a0;
  }

  const MainPitEnvelope first =
      sample_pit_envelope(track_path_field_00bd78bc, car);
  if (crosses_pit_envelope(car, first))
    return track_path_field_00bd78a0;

  const MainPitEnvelope second =
      sample_pit_envelope(track_path_field_00bd78a0, car);
  if (crosses_pit_envelope(car, second))
    return track_path_field_00bd78bc;

  const long double first_score = score_pit_envelope(car, first);
  const long double second_score = score_pit_envelope(car, second);
  return first_score < second_score ? track_path_field_00bd78bc
                                    : track_path_field_00bd78a0;
}

namespace {
NR_ASSERT_LAYOUT_32(pace_speed_limit_offset == 0x610, "32-bit pace speed limit offset");

// Main [005293B0, 005293B3).
void __thiscall begin_pacing_005293b0(Byte *, Byte *) {}

// Main [005293C0, 005293CA).
void __thiscall steer_pacing_005293c0(Byte *, Byte *car, float *lateral,
                                      float *heading, float *advance) {
  race_path_steering_00527680(track_pair_default_00bd7954, car, lateral,
                              heading, advance);
}

// Main [00529400, 00529447).
void __cdecl cap_pacing_speed_00529400(Byte *, float offset, float *target) {
  const float zero = read_raw<float>(&track_zero_006ea454);
  if (*target < zero)
    *target = 0.0f;

  const float pace_limit = read_raw<float>(
      reinterpret_cast<const Byte *>(coefficient_records_0074aa70) +
      pace_speed_limit_offset);
  const long double cap =
      static_cast<long double>(pace_limit) *
          static_cast<long double>(read_raw<float>(track_pair_scale_006e9810)) +
      static_cast<long double>(offset);
  if (cap > static_cast<long double>(zero) &&
      cap < static_cast<long double>(*target)) {
    *target = static_cast<float>(cap);
  }
}

// Main [005293D0, 005293F7).
void __thiscall speed_pacing_005293d0(Byte *, Byte *car, float *target) {
  race_path_speed_00527790(track_pair_default_00bd7954, car, target);
  cap_pacing_speed_00529400(car, 0.0f, target);
}

// Main [00529450, 00529458).
Byte *__thiscall pacing_path_00529450(Byte *, Byte *) {
  return track_pair_default_00bd7954;
}

// Main [00529460, 0052946F).
long double __thiscall pacing_segment_limit_00529460(Byte *, Byte *, Word) {
  const float pace_limit = read_raw<float>(
      reinterpret_cast<const Byte *>(coefficient_records_0074aa70) +
      pace_speed_limit_offset);
  return static_cast<long double>(pace_limit) *
         static_cast<long double>(read_raw<float>(track_pair_scale_006e9810));
}

// Main [00529470, 0052948C): use the receiver's live segment-limit slot.
long double __thiscall pacing_speed_ratio_00529470(Byte *self, Byte *car) {
  const long double limit =
      vmethod<long double(__thiscall *)(Byte *, Byte *, Word)>(self, 0x20)(
          self, car, field<Word>(car, 0x186e));
  return static_cast<long double>(field<float>(car, 0x1872)) / limit;
}

// Main [00529890, 00529893), distinct from the entry callback.
void __thiscall step_pacing_00529890(Byte *, Word) {}

const Word pacing_path_methods_006f4f10[] = {
    nr::platform::ptr_to_u32(&begin_pacing_005293b0),
    nr::platform::ptr_to_u32(&no_action_005296b0),
    nr::platform::ptr_to_u32(&zero_005296c0),
    nr::platform::ptr_to_u32(&forward_00526740),
    nr::platform::ptr_to_u32(&forward_00526770),
    nr::platform::ptr_to_u32(&forward_00526800),
    nr::platform::ptr_to_u32(&forward_00526830),
    nr::platform::ptr_to_u32(&forward_00526860),
    nr::platform::ptr_to_u32(&pacing_segment_limit_00529460),
    nr::platform::ptr_to_u32(&step_pacing_00529890),
    nr::platform::ptr_to_u32(&steer_pacing_005293c0),
    nr::platform::ptr_to_u32(&speed_pacing_005293d0),
    nr::platform::ptr_to_u32(&path_is_spline_00529760),
    nr::platform::ptr_to_u32(&pacing_speed_ratio_00529470),
    nr::platform::ptr_to_u32(&forward_005268c0),
    nr::platform::ptr_to_u32(&forward_005268f0),
    nr::platform::ptr_to_u32(&forward_00526910),
    nr::platform::ptr_to_u32(&stall_overlay_lookahead_00529770),
    nr::platform::ptr_to_u32(&forward_00526930),
    nr::platform::ptr_to_u32(&pacing_path_00529450),
    nr::platform::ptr_to_u32(&panic_spline_reference_00526960),
    nr::platform::ptr_to_u32(&stop_kind_005296d0),
    nr::platform::ptr_to_u32(&false_005296e0),
    nr::platform::ptr_to_u32(&identity_005296f0),
    nr::platform::ptr_to_u32(&identity_00529700),
    nr::platform::ptr_to_u32(&identity_00529710),
    nr::platform::ptr_to_u32(&identity_00529720),
    0,
};
NR_ASSERT_LAYOUT_32((sizeof(pacing_path_methods_006f4f10) == 0x70), "");
char pacing_path_name_0074bbd4[] = "Pacing";

enum : unsigned {
  pacing_receiver_offset = 0x00bd78ec - 0x00761000,
  pit_exit_receiver_offset = 0x00bd797c - 0x00761000,
  pit_exit_no_limit_receiver_offset = 0x00bd79a4 - 0x00761000,
  pace_pit_exit_receiver_offset = 0x00bd7904 - 0x00761000,
};

// Main [00526300, 0052631F): publish name, identifier, then methods.
void __cdecl write_pacing_00526300() {
  Byte *const object = main_zero_state_00761000 + pacing_receiver_offset;
  field<const char *>(object, 4) = pacing_path_name_0074bbd4;
  field<Word>(object, 8) = 10;
  field<const void *>(object, 0) = pacing_path_methods_006f4f10;
}
} // namespace

// Main CRT 2263 (0071D35C): [005262F0, 005262F5).
void __cdecl cpp_initializer_005262f0() { write_pacing_00526300(); }

namespace {
// Main [00528D40, 00528D91): the two path-selection branches publish the
// path and zero acceleration in opposite orders.
void __thiscall begin_pit_exit_00528d40(Byte *, Byte *car) {
  if (read_raw<Byte>(track_path_field_00bdbdd3) != 0) {
    field<Byte *>(car, 0x13bb) = select_pit_path_00526400(car);
    field<Word>(car, 0x1986) = 0;
  } else {
    const Word index = field<Word>(field<Byte *>(car, 0x21e8), 0);
    Byte *const path =
        reinterpret_cast<Byte *const *>(track_initial_rows_0074bb5c)[index];
    field<Word>(car, 0x1986) = 0;
    field<Byte *>(car, 0x13bb) = path;
  }
}

// Main [00528DA0, 00528DF7): switch from first to second pit path when within
// range of the transition point.
void __thiscall step_pit_exit_00528da0(Byte *, Byte *car) {
  if (read_raw<Byte>(track_path_field_00bdbdd3) == 0 ||
      field<Byte *>(car, 0x13bb) != track_path_field_00bd78bc) {
    return;
  }
  const float end = static_cast<float>(
      static_cast<long double>(read_raw<float>(&track_path_field_00bdbdd4)) +
      static_cast<long double>(read_raw<float>(&track_constant_006ea478)));
  const float start = read_raw<float>(&track_path_field_00bdbdd4);
  if (compare_track_path_range_0052f2c0(field<float>(car, 0x186a), start,
                                        end)) {
    field<Byte *>(car, 0x13bb) = track_path_field_00bd78a0;
  }
}

// Main [00528E00, 00528F2B): approach and exit caps modify the target before
// steering along the current path.
void __thiscall pit_exit_steering_00528e00(Byte *self, Byte *car,
                                           float *lateral, float *heading,
                                           float *advance) {
  float sample_scale = 0.0f;
  float sample_gain = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *)>(self, 0x38)(
      self, car, &sample_gain, &sample_scale);

  const long double delta_v =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(field<float>(car, 0x1972)) *
      static_cast<long double>(pit_transition_step_scale_006f5114);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  cap_stall_approach_speed_00528260(car, &capped_v, 0);
  cap_stall_exit_speed_005286c0(car, &capped_v);

  const long double accel =
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(read_raw<float>(&session_packet_third_006f49d0));
  field<float>(car, 0x1986) = static_cast<float>(accel);
  if (accel > static_cast<long double>(field<float>(car, 0x1b75)))
    field<Word>(car, 0x1986) = field<Word>(car, 0x1b75);

  Byte *const path = field<Byte *>(car, 0x13bb);
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *, float *)>(
      path, 0x28)(path, car, lateral, heading, advance);

  if (read_raw<Byte>(track_path_field_00bdbdd3) != 0 &&
      field<Byte *>(car, 0x13bb) != track_path_field_00bd78a0) {
    return;
  }

  auto *const segment = reinterpret_cast<Byte *>(pit_exit_lane_segment(
      &pit_lane_map_00bdbd98,
      static_cast<std::int32_t>(field<Word>(field<Byte *>(car, 0x21e8), 0))));
  const float zero = read_raw<float>(&track_zero_006ea454);
  if (pacing_signed_wrap(field<Word>(car, 0x186a), field<Word>(segment, 0xf)) >
          static_cast<long double>(zero) &&
      field<float>(car, 0x1872) > zero) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *advance =
        static_cast<float>(term / (v * v) + static_cast<long double>(*advance));
  }
}

// Main [00528F30, 00528F4F).
void __thiscall pit_exit_speed_00528f30(Byte *, Byte *car, float *output) {
  *output = static_cast<float>(
      static_cast<long double>(field<float>(car, 0x1986)) *
          static_cast<long double>(
              read_raw<float>(&track_field_three_006ea62c)) +
      static_cast<long double>(field<float>(car, 0x1872)));
}

// Main [00528F50, 00528F86): keep positive lane speed, otherwise fall back to
// the selected path's segment limit.
long double __thiscall pit_exit_segment_limit_00528f50(Byte *, Byte *car,
                                                       Word segment) {
  const long double lane_speed = pit_exit_selection_speed(
      reinterpret_cast<TrackPitSelection *>(field<Byte *>(car, 0x21e8)));
  if (lane_speed >
      static_cast<long double>(read_raw<float>(&track_zero_006ea454))) {
    return lane_speed;
  }
  Byte *const path = field<Byte *>(car, 0x13bb);
  return vmethod<long double(__thiscall *)(Byte *, Byte *, Word)>(path, 0x20)(
      path, car, segment);
}

// Main [00528F90, 00528F9D) and [00528FA0, 00528FAD) are separate slots.
Byte *__thiscall pit_exit_path_00528f90(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}

Byte *__thiscall pit_exit_reference_00528fa0(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}

// Main [00528FB0, 00528FCC): invoke the receiver's live slot 8.
long double __thiscall pit_exit_speed_ratio_00528fb0(Byte *self, Byte *car) {
  const long double limit =
      vmethod<long double(__thiscall *)(Byte *, Byte *, Word)>(self, 0x20)(
          self, car, field<Word>(car, 0x186e));
  return static_cast<long double>(field<float>(car, 0x1872)) / limit;
}

// Main [00528FD0, 005290D5): cap against the path speed limit without pit lane
// speed caps.
void __thiscall pit_exit_no_limit_steering_00528fd0(Byte *self, Byte *car,
                                                    float *lateral,
                                                    float *heading,
                                                    float *advance) {
  float sample_scale = 0.0f;
  float sample_gain = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *)>(self, 0x38)(
      self, car, &sample_gain, &sample_scale);

  const float zero = read_raw<float>(&track_zero_006ea454);
  const long double delta_v =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(field<float>(car, 0x1972)) *
      static_cast<long double>(pit_transition_step_scale_006f5114);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  if (target_v < static_cast<long double>(zero))
    capped_v = 0.0f;

  Byte *const query_path = field<Byte *>(car, 0x13bb);
  float path_limit = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *)>(query_path, 0x2c)(
      query_path, car, &path_limit);
  if (capped_v > path_limit)
    capped_v = path_limit;

  const long double accel =
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(read_raw<float>(&session_packet_third_006f49d0));
  field<float>(car, 0x1986) = static_cast<float>(accel);
  if (accel > static_cast<long double>(field<float>(car, 0x1b75)))
    field<Word>(car, 0x1986) = field<Word>(car, 0x1b75);

  Byte *const steer_path = field<Byte *>(car, 0x13bb);
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *, float *)>(
      steer_path, 0x28)(steer_path, car, lateral, heading, advance);

  if (field<float>(car, 0x1872) > zero) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *advance =
        static_cast<float>(term / (v * v) + static_cast<long double>(*advance));
  }
}

// Main [005290E0, 005290FD): read the live row descriptor at each call.
long double __thiscall pit_exit_no_limit_segment_limit_005290e0(Byte *, Byte *,
                                                                Word row) {
  Byte *const descriptor = read_raw<Byte *>(track_notify_rows_00749378);
  Byte *const rows = field<Byte *>(descriptor, 0xc);
  return static_cast<long double>(field<float>(rows + row * 0x1cu, 0x18));
}

// Main [00529100, 0052911C), a separate entry with the same code as 00528FB0.
long double __thiscall pit_exit_no_limit_speed_ratio_00529100(Byte *self,
                                                              Byte *car) {
  const long double limit =
      vmethod<long double(__thiscall *)(Byte *, Byte *, Word)>(self, 0x20)(
          self, car, field<Word>(car, 0x186e));
  return static_cast<long double>(field<float>(car, 0x1872)) / limit;
}

// Main [005295C0, 005295CA): forward to PitExit begin.
void __thiscall begin_pace_pit_exit_005295c0(Byte *, Byte *car) {
  begin_pit_exit_00528d40(main_zero_state_00761000 + pit_exit_receiver_offset,
                          car);
}

// Main [005295D0, 005296A6): cap with pacing speed limit and steer along the
// current path.
void __thiscall pace_pit_exit_steering_005295d0(Byte *self, Byte *car,
                                                float *lateral, float *heading,
                                                float *advance) {
  float sample_scale = 0.0f;
  float sample_gain = 0.0f;
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *)>(self, 0x38)(
      self, car, &sample_gain, &sample_scale);

  const long double delta_v =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(field<float>(car, 0x1972)) *
      static_cast<long double>(pit_transition_step_scale_006f5114);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  cap_pacing_speed_00529400(car, 0.0f, &capped_v);

  const long double accel =
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(read_raw<float>(&session_packet_third_006f49d0));
  field<float>(car, 0x1986) = static_cast<float>(accel);
  if (accel > static_cast<long double>(field<float>(car, 0x1b75)))
    field<Word>(car, 0x1986) = field<Word>(car, 0x1b75);

  Byte *const path = field<Byte *>(car, 0x13bb);
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *, float *)>(
      path, 0x28)(path, car, lateral, heading, advance);

  if (field<float>(car, 0x1872) > read_raw<float>(&track_zero_006ea454)) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *advance =
        static_cast<float>(term / (v * v) + static_cast<long double>(*advance));
  }
}

// Main [005298A0, 005298A3), distinct from the Pacing step.
void __thiscall step_pace_pit_exit_005298a0(Byte *, Byte *) {}

const Word pit_exit_methods_006f4ce0[] = {
    nr::platform::ptr_to_u32(&begin_pit_exit_00528d40),
    nr::platform::ptr_to_u32(&no_action_005296b0),
    nr::platform::ptr_to_u32(&zero_005296c0),
    nr::platform::ptr_to_u32(&forward_00526740),
    nr::platform::ptr_to_u32(&forward_00526770),
    nr::platform::ptr_to_u32(&forward_00526800),
    nr::platform::ptr_to_u32(&forward_00526830),
    nr::platform::ptr_to_u32(&forward_00526860),
    nr::platform::ptr_to_u32(&pit_exit_segment_limit_00528f50),
    nr::platform::ptr_to_u32(&step_pit_exit_00528da0),
    nr::platform::ptr_to_u32(&pit_exit_steering_00528e00),
    nr::platform::ptr_to_u32(&pit_exit_speed_00528f30),
    nr::platform::ptr_to_u32(&path_is_spline_00529760),
    nr::platform::ptr_to_u32(&pit_exit_speed_ratio_00528fb0),
    nr::platform::ptr_to_u32(&forward_005268c0),
    nr::platform::ptr_to_u32(&forward_005268f0),
    nr::platform::ptr_to_u32(&forward_00526910),
    nr::platform::ptr_to_u32(&stall_overlay_lookahead_00529770),
    nr::platform::ptr_to_u32(&forward_00526930),
    nr::platform::ptr_to_u32(&pit_exit_path_00528f90),
    nr::platform::ptr_to_u32(&pit_exit_reference_00528fa0),
    nr::platform::ptr_to_u32(&stop_kind_005296d0),
    nr::platform::ptr_to_u32(&false_005296e0),
    nr::platform::ptr_to_u32(&identity_005296f0),
    nr::platform::ptr_to_u32(&identity_00529700),
    nr::platform::ptr_to_u32(&identity_00529710),
    nr::platform::ptr_to_u32(&identity_00529720),
    0,
};
NR_ASSERT_LAYOUT_32((sizeof(pit_exit_methods_006f4ce0) == 0x70), "");
char pit_exit_name_0074bba4[] = "PitExit";

const Word pit_exit_no_limit_methods_006f4d50[] = {
    nr::platform::ptr_to_u32(&begin_pit_exit_00528d40),
    nr::platform::ptr_to_u32(&no_action_005296b0),
    nr::platform::ptr_to_u32(&zero_005296c0),
    nr::platform::ptr_to_u32(&forward_00526740),
    nr::platform::ptr_to_u32(&forward_00526770),
    nr::platform::ptr_to_u32(&forward_00526800),
    nr::platform::ptr_to_u32(&forward_00526830),
    nr::platform::ptr_to_u32(&forward_00526860),
    nr::platform::ptr_to_u32(&pit_exit_no_limit_segment_limit_005290e0),
    nr::platform::ptr_to_u32(&step_pit_exit_00528da0),
    nr::platform::ptr_to_u32(&pit_exit_no_limit_steering_00528fd0),
    nr::platform::ptr_to_u32(&pit_exit_speed_00528f30),
    nr::platform::ptr_to_u32(&path_is_spline_00529760),
    nr::platform::ptr_to_u32(&pit_exit_no_limit_speed_ratio_00529100),
    nr::platform::ptr_to_u32(&forward_005268c0),
    nr::platform::ptr_to_u32(&forward_005268f0),
    nr::platform::ptr_to_u32(&forward_00526910),
    nr::platform::ptr_to_u32(&stall_overlay_lookahead_00529770),
    nr::platform::ptr_to_u32(&forward_00526930),
    nr::platform::ptr_to_u32(&pit_exit_path_00528f90),
    nr::platform::ptr_to_u32(&pit_exit_reference_00528fa0),
    nr::platform::ptr_to_u32(&stop_kind_005296d0),
    nr::platform::ptr_to_u32(&false_005296e0),
    nr::platform::ptr_to_u32(&identity_005296f0),
    nr::platform::ptr_to_u32(&identity_00529700),
    nr::platform::ptr_to_u32(&identity_00529710),
    nr::platform::ptr_to_u32(&identity_00529720),
    0,
};
NR_ASSERT_LAYOUT_32((sizeof(pit_exit_no_limit_methods_006f4d50) == 0x70), "");
char pit_exit_no_limit_name_0074bbac[] = "PitExitNoLimit";

const Word pace_pit_exit_methods_006f4ff0[] = {
    nr::platform::ptr_to_u32(&begin_pace_pit_exit_005295c0),
    nr::platform::ptr_to_u32(&no_action_005296b0),
    nr::platform::ptr_to_u32(&zero_005296c0),
    nr::platform::ptr_to_u32(&forward_00526740),
    nr::platform::ptr_to_u32(&forward_00526770),
    nr::platform::ptr_to_u32(&forward_00526800),
    nr::platform::ptr_to_u32(&forward_00526830),
    nr::platform::ptr_to_u32(&forward_00526860),
    nr::platform::ptr_to_u32(&pit_exit_segment_limit_00528f50),
    nr::platform::ptr_to_u32(&step_pace_pit_exit_005298a0),
    nr::platform::ptr_to_u32(&pace_pit_exit_steering_005295d0),
    nr::platform::ptr_to_u32(&pit_exit_speed_00528f30),
    nr::platform::ptr_to_u32(&path_is_spline_00529760),
    nr::platform::ptr_to_u32(&pit_exit_speed_ratio_00528fb0),
    nr::platform::ptr_to_u32(&forward_005268c0),
    nr::platform::ptr_to_u32(&forward_005268f0),
    nr::platform::ptr_to_u32(&forward_00526910),
    nr::platform::ptr_to_u32(&stall_overlay_lookahead_00529770),
    nr::platform::ptr_to_u32(&forward_00526930),
    nr::platform::ptr_to_u32(&pit_exit_path_00528f90),
    nr::platform::ptr_to_u32(&pit_exit_reference_00528fa0),
    nr::platform::ptr_to_u32(&stop_kind_005296d0),
    nr::platform::ptr_to_u32(&false_005296e0),
    nr::platform::ptr_to_u32(&identity_005296f0),
    nr::platform::ptr_to_u32(&identity_00529700),
    nr::platform::ptr_to_u32(&identity_00529710),
    nr::platform::ptr_to_u32(&identity_00529720),
    0,
};
NR_ASSERT_LAYOUT_32((sizeof(pace_pit_exit_methods_006f4ff0) == 0x70), "");
char pace_pit_exit_name_0074bbec[] = "PacePitExit";

// Each Main writer publishes name, identifier, then methods.
// [005261E0, 005261FF)
void __cdecl write_pit_exit_005261e0() {
  Byte *const object = main_zero_state_00761000 + pit_exit_receiver_offset;
  field<const char *>(object, 4) = pit_exit_name_0074bba4;
  field<Word>(object, 8) = 5;
  field<const void *>(object, 0) = pit_exit_methods_006f4ce0;
}

// [00526210, 0052622F)
void __cdecl write_pit_exit_no_limit_00526210() {
  Byte *const object =
      main_zero_state_00761000 + pit_exit_no_limit_receiver_offset;
  field<const char *>(object, 4) = pit_exit_no_limit_name_0074bbac;
  field<Word>(object, 8) = 6;
  field<const void *>(object, 0) = pit_exit_no_limit_methods_006f4d50;
}

// [00526360, 0052637F)
void __cdecl write_pace_pit_exit_00526360() {
  Byte *const object =
      main_zero_state_00761000 + pace_pit_exit_receiver_offset;
  field<const char *>(object, 4) = pace_pit_exit_name_0074bbec;
  field<Word>(object, 8) = 12;
  field<const void *>(object, 0) = pace_pit_exit_methods_006f4ff0;
}
} // namespace

// Main CRT 2258 (0071D348): [005261D0, 005261D5).
void __cdecl cpp_initializer_005261d0() { write_pit_exit_005261e0(); }

// Main CRT 2259 (0071D34C): [00526200, 00526205).
void __cdecl cpp_initializer_00526200() { write_pit_exit_no_limit_00526210(); }

// Main CRT 2265 (0071D364): [00526350, 00526355).
void __cdecl cpp_initializer_00526350() { write_pace_pit_exit_00526360(); }
} // namespace nr2003::core

#else

#include "game_server_track_wrap.h"
#include "server_pit_stall.h"
#include "x87_trig.h"
#include <cstdint>

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {
using Byte = std::uint8_t;
using Word = std::uint32_t;

extern Byte server_zero_state_00760000[0x84f000];
extern Byte track_range_directory_00bdae08[0xC]; // Header before the lane rows.
extern const Word session_zero_006e9454;
extern float track_length_00bac988;
extern Byte *volatile track_notify_rows_007483e0;
extern volatile float pit_speed_units_per_second_0074a0e8;
bool __cdecl compare_track_path_range_0052edd0(float, float, float);
bool __cdecl lateral_crosses_boundary(const void *, float, float);
Byte *__thiscall pit_lane_record_00535d70(Byte *, Word);
long double __thiscall pit_lane_speed_004ffa90(Byte *);
void __cdecl cap_pit_exit_speed_00527d70(Byte *, float *, Byte);
void __cdecl audit_pit_exit_speed_005281d0(Byte *, float *);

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

#ifdef _WIN32
template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
#else
template <class T> struct [[gnu::may_alias]] Packed {
#endif
  T value;
};

template <class T> volatile T &field(Byte *object, unsigned offset = 0) {
  return reinterpret_cast<volatile Packed<T> *>(object + offset)->value;
}

template <Word Address>
constexpr auto *state = server_zero_state_00760000 + (Address - 0x00760000);

constexpr float speed_conversion =
    __builtin_bit_cast(float, 0x3c4b4aedu); // 006E8810
constexpr float zero = 0.0f;                // 006E9454
constexpr float one = 1.0f;                 // 006E87D8
constexpr float half = 0.5f;
constexpr float speed_step = 3.0f; // 006E962C

constexpr float pit_exit_range_006e9478 =
    __builtin_bit_cast(float, 0x41200000u);
constexpr float pit_step_scale_006f4114 =
    __builtin_bit_cast(float, 0x4019999au);
constexpr float pit_acceleration_scale_006f39d0 =
    __builtin_bit_cast(float, 0x3eaaaaabu);
constexpr float pace_pit_enter_response_scale_006eeb28 =
    __builtin_bit_cast(float, 0x3f4ccccdu);

enum : Word {
  pit_enter_receiver_offset = 0x00bd69ac - 0x00760000,
  pace_exit_receiver_offset = 0x00bd69ec - 0x00760000,
  first_pit_path_offset = 0x00bd692c - 0x00760000,
  second_pit_path_offset = 0x00bd6910 - 0x00760000,
  pit_exit_switch_offset = 0x00bdae43 - 0x00760000,
  pit_exit_position_offset = 0x00bdae44 - 0x00760000,
};

template <unsigned Offset, class Method> Method path_method(Byte *path) {
  return reinterpret_cast<Method>(
      field<const Word *>(path)[Offset / sizeof(Word)]);
}

float round_float(long double value) {
  float result;
  binding_store_float(&result, value);
  return result;
}

long double pace_speed_limit() {
  return binding_multiply_float(
      binding_load_float(pit_speed_units_per_second_0074a0e8),
      speed_conversion);
}

// Server 00528F10.
void __cdecl cap_pace_speed_00528f10(Byte *, float offset, float *target) {
  if (*target < zero)
    *target = 0.0f;
  const long double cap =
      static_cast<long double>(pit_speed_units_per_second_0074a0e8) *
          static_cast<long double>(speed_conversion) +
      static_cast<long double>(offset);
  if (cap > static_cast<long double>(zero) &&
      cap < static_cast<long double>(*target)) {
    *target = static_cast<float>(cap);
  }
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
  const auto limit = reinterpret_cast<SegmentLimit>(table[0x20 / sizeof(Word)])(
      overlay, car, index);
  return static_cast<long double>(field<float>(car, 0x1872)) / limit;
}

Byte *indexed_pit_path(Byte *car) {
  return stop_paths_0074abc4[field<Word>(field<Byte *>(car, 0x21e8))];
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

} // namespace

__declspec(noinline) Byte *__cdecl select_pit_path_00525f10(Byte *car) {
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
  return first_distance < second_distance ? pit0 : pit1;
}

namespace {
using SegmentLimit = long double(__thiscall *)(Byte *, Byte *, Word);
using PathAdvance = void(__thiscall *)(Byte *, Byte *, float *, float *,
                                       float *);
using Lookahead = void(__thiscall *)(Byte *, Byte *, float *, float *);
using PathSpeedLimit = void(__thiscall *)(Byte *, Byte *, float *);

// Server 00528FA0.
void __thiscall begin_pace_pit_enter_00528fa0(Byte *, Byte *car) {
  begin_pit_enter_005283c0(
      server_zero_state_00760000 + pit_enter_receiver_offset, car);
}

// Server 00528FB0.
void __thiscall step_pace_pit_enter_00528fb0(Byte *, Byte *car) {
  step_pit_enter_00528410(
      server_zero_state_00760000 + pit_enter_receiver_offset, car);
}

// Server 00528FC0.
void __thiscall steer_pace_pit_enter_00528fc0(Byte *overlay, Byte *car,
                                              float *lateral, float *heading,
                                              float *advance) {
  float sample_gain = 0.0f;
  float sample_scale = 0.0f;
  path_method<0x38, Lookahead>(overlay)(overlay, car, &sample_gain,
                                        &sample_scale);

  const long double accel = pit_approach_acceleration_00527cb0(car);
  const long double delta_v =
      accel * static_cast<long double>(sample_scale) *
      static_cast<long double>(pit_step_scale_006f4114);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  cap_pace_speed_00528f10(car, __builtin_bit_cast(float, 0x3d7e1da8u),
                          &capped_v);

  const long double response =
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(pit_acceleration_scale_006f39d0);
  const float response_f = static_cast<float>(response);
  field<float>(car, 0x1986) = response_f;

  const long double limit =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(field<float>(car, 0x1972)) *
      static_cast<long double>(pace_pit_enter_response_scale_006eeb28);
  if (static_cast<long double>(response_f) > limit) {
    field<float>(car, 0x1986) = static_cast<float>(limit);
  } else if (static_cast<long double>(response_f) < -limit) {
    field<float>(car, 0x1986) = static_cast<float>(-limit);
  }

  Byte *const path = field<Byte *>(car, 0x13bb);
  path_method<0x28, PathAdvance>(path)(path, car, lateral, heading, advance);
  if (field<float>(car, 0x1872) > zero) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *advance =
        static_cast<float>(term / (v * v) + static_cast<long double>(*advance));
  }
}

void __thiscall begin_pit_exit_00528850(Byte *, Byte *car) {
  if (field<Byte>(state<0x00bdae43>)) {
    field<Byte *>(car, 0x13bb) = select_pit_path_00525f10(car);
    field<Word>(car, 0x1986) = 0;
  } else {
    auto *const path = indexed_pit_path(car);
    field<Word>(car, 0x1986) = 0;
    field<Byte *>(car, 0x13bb) = path;
  }
}

// Server 005290D0: forward to PitExit begin.
void __thiscall begin_pace_pit_exit_005290d0(Byte *, Byte *car) {
  begin_pit_exit_00528850(
      server_zero_state_00760000 + pace_exit_receiver_offset, car);
}

// Server 005288B0.
void __thiscall pit_exit_no_limit_step_005288b0(Byte *, Byte *car) {
  Byte *const first_path = server_zero_state_00760000 + first_pit_path_offset;
  if (field<Byte>(server_zero_state_00760000, pit_exit_switch_offset) == 0 ||
      field<Byte *>(car, 0x13bb) != first_path) {
    return;
  }
  const float end = static_cast<float>(
      static_cast<long double>(
          field<float>(server_zero_state_00760000, pit_exit_position_offset)) +
      static_cast<long double>(pit_exit_range_006e9478));
  const float start =
      field<float>(server_zero_state_00760000, pit_exit_position_offset);
  if (compare_track_path_range_0052edd0(field<float>(car, 0x186a), start,
                                        end)) {
    field<Byte *>(car, 0x13bb) =
        server_zero_state_00760000 + second_pit_path_offset;
  }
}

// Server 00528A60.
long double __thiscall pit_exit_segment_limit_00528a60(Byte *, Byte *car,
                                                       Word segment) {
  const long double lane_speed =
      pit_lane_speed_004ffa90(field<Byte *>(car, 0x21e8));
  if (lane_speed > static_cast<long double>(zero))
    return lane_speed;
  Byte *const path = field<Byte *>(car, 0x13bb);
  return path_method<0x20, SegmentLimit>(path)(path, car, segment);
}

long double __thiscall pit_exit_no_limit_segment_limit_00528bf0(Byte *, Byte *,
                                                                Word row) {
  auto *const descriptor = track_notify_rows_007483e0;
  auto *const rows = field<Byte *>(descriptor, 0xc);
  const auto address = nr::platform::ptr_to_u32(rows) + (28u * row + 0x18u);
  return binding_load_float(field<float>(reinterpret_cast<Byte *>(address)));
}

void __thiscall pace_pit_exit_step_005293b0(Byte *, Word) {} // Stock RET 4.

void __thiscall pace_pit_exit_steering_005290e0(Byte *overlay, Byte *car,
                                                float *lateral, float *heading,
                                                float *advance) {
  float scale, speed_factor;
  path_method<0x38, Lookahead>(overlay)(overlay, car, &scale, &speed_factor);

  const auto scaled_step = binding_multiply_float(
      binding_multiply_float(binding_load_float(speed_factor),
                             field<float>(car, 0x1972)),
      pit_step_scale_006f4114);
  float step, baseline, target;
  binding_copy_float(&step, scaled_step);
  const auto projected =
      binding_add_float(scaled_step, field<float>(car, 0x1872));
  binding_copy_float(&baseline, projected);
  binding_store_float(&target, projected);
  cap_pace_speed_00528f10(car, zero, &target);

  const auto acceleration = binding_multiply_float(
      binding_subtract_float(
          binding_add_float(binding_load_float(target), step), baseline),
      pit_acceleration_scale_006f39d0);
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

// Server 00528910.
void __thiscall pit_exit_steering_00528910(Byte *overlay, Byte *car,
                                           float *lateral, float *heading,
                                           float *advance) {
  float sample_gain = 0.0f;
  float sample_scale = 0.0f;
  path_method<0x38, Lookahead>(overlay)(overlay, car, &sample_gain,
                                        &sample_scale);

  const long double delta_v =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(field<float>(car, 0x1972)) *
      static_cast<long double>(pit_step_scale_006f4114);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  cap_pit_exit_speed_00527d70(car, &capped_v, 0);
  audit_pit_exit_speed_005281d0(car, &capped_v);

  const long double accel =
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(pit_acceleration_scale_006f39d0);
  field<float>(car, 0x1986) = static_cast<float>(accel);
  if (accel > static_cast<long double>(field<float>(car, 0x1b75)))
    field<Word>(car, 0x1986) = field<Word>(car, 0x1b75);

  Byte *const path = field<Byte *>(car, 0x13bb);
  path_method<0x28, PathAdvance>(path)(path, car, lateral, heading, advance);

  Byte *const second_path = server_zero_state_00760000 + second_pit_path_offset;
  if (field<Byte>(server_zero_state_00760000, pit_exit_switch_offset) != 0 &&
      field<Byte *>(car, 0x13bb) != second_path) {
    return;
  }

  Byte *const record = pit_lane_record_00535d70(
      track_range_directory_00bdae08, field<Word>(field<Byte *>(car, 0x21e8)));
  if (track_pair_wrap_0051684a(field<Word>(car, 0x186a),
                               field<Word>(record, 0xf)) >
          static_cast<long double>(zero) &&
      field<float>(car, 0x1872) > zero) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *advance =
        static_cast<float>(term / (v * v) + static_cast<long double>(*advance));
  }
}

// Server 00528AE0.
void __thiscall pit_exit_no_limit_steering_00528ae0(Byte *overlay, Byte *car,
                                                    float *lateral,
                                                    float *heading,
                                                    float *advance) {
  float sample_gain = 0.0f;
  float sample_scale = 0.0f;
  path_method<0x38, Lookahead>(overlay)(overlay, car, &sample_gain,
                                        &sample_scale);

  const long double delta_v =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(field<float>(car, 0x1972)) *
      static_cast<long double>(pit_step_scale_006f4114);
  const float delta_v_f = static_cast<float>(delta_v);
  const long double target_v =
      delta_v + static_cast<long double>(field<float>(car, 0x1872));
  float capped_v = static_cast<float>(target_v);
  const float original_v = static_cast<float>(target_v);
  if (target_v < static_cast<long double>(zero))
    capped_v = 0.0f;

  Byte *const query_path = field<Byte *>(car, 0x13bb);
  float path_limit = 0.0f;
  path_method<0x2c, PathSpeedLimit>(query_path)(query_path, car, &path_limit);
  if (capped_v > path_limit)
    capped_v = path_limit;

  const long double accel =
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(pit_acceleration_scale_006f39d0);
  field<float>(car, 0x1986) = static_cast<float>(accel);
  if (accel > static_cast<long double>(field<float>(car, 0x1b75)))
    field<Word>(car, 0x1986) = field<Word>(car, 0x1b75);

  Byte *const steer_path = field<Byte *>(car, 0x13bb);
  path_method<0x28, PathAdvance>(steer_path)(steer_path, car, lateral, heading,
                                             advance);
  if (field<float>(car, 0x1872) > zero) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *advance =
        static_cast<float>(term / (v * v) + static_cast<long double>(*advance));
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

[[gnu::always_inline]] inline long double pit_exit_speed_ratio(Byte *overlay,
                                                               Byte *car) {
  const auto *const table = field<const volatile Word *>(overlay);
  const auto row = field<Word>(car, 0x186e);
  const auto limit = reinterpret_cast<SegmentLimit>(table[0x20 / sizeof(Word)])(
      overlay, car, row);
  return static_cast<long double>(field<float>(car, 0x1872)) / limit;
}

// Identical native bodies, but separate table entries at 00528AC0/00528C10.
long double __thiscall pit_exit_speed_ratio_00528ac0(Byte *overlay, Byte *car) {
  return pit_exit_speed_ratio(overlay, car);
}
long double __thiscall pit_exit_no_limit_speed_ratio_00528c10(Byte *overlay,
                                                              Byte *car) {
  return pit_exit_speed_ratio(overlay, car);
}

Byte *__thiscall pit_exit_path_00528aa0(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}
Byte *__thiscall pit_exit_reference_00528ab0(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}

NR_ASSERT_LAYOUT_32((sizeof(Word) == sizeof(void *)), "");
const Word pacing_path_methods_006f3f10[28] = {
    nr::platform::ptr_to_u32(&begin_pacing_00528ec0),
    nr::platform::ptr_to_u32(&no_action_005291c0),
    nr::platform::ptr_to_u32(&zero_005291d0),
    nr::platform::ptr_to_u32(&path_forward_00526250),
    nr::platform::ptr_to_u32(&path_forward_00526280),
    nr::platform::ptr_to_u32(&path_forward_00526310),
    nr::platform::ptr_to_u32(&path_forward_00526340),
    nr::platform::ptr_to_u32(&path_forward_00526370),
    nr::platform::ptr_to_u32(&pacing_segment_limit_00528f70),
    nr::platform::ptr_to_u32(&pacing_step_005293a0),
    nr::platform::ptr_to_u32(&pacing_steering_00528ed0),
    nr::platform::ptr_to_u32(&pacing_speed_00528ee0),
    nr::platform::ptr_to_u32(&path_is_spline_00529270),
    nr::platform::ptr_to_u32(&pacing_speed_ratio_00528f80),
    nr::platform::ptr_to_u32(&path_forward_005263d0),
    nr::platform::ptr_to_u32(&path_forward_00526400),
    nr::platform::ptr_to_u32(&path_forward_00526420),
    nr::platform::ptr_to_u32(&path_overlay_lookahead_00529280),
    nr::platform::ptr_to_u32(&path_forward_00526440),
    nr::platform::ptr_to_u32(&pacing_path_00528f60),
    nr::platform::ptr_to_u32(&path_reference_00526470),
    nr::platform::ptr_to_u32(&stop_kind_005291e0),
    nr::platform::ptr_to_u32(&false_005291f0),
    nr::platform::ptr_to_u32(&identity_00529200),
    nr::platform::ptr_to_u32(&identity_00529210),
    nr::platform::ptr_to_u32(&identity_00529220),
    nr::platform::ptr_to_u32(&identity_00529230),
    0,
};
char pacing_path_name_0074ac3c[] = "Pacing";

const Word pace_pit_enter_methods_006f3f80[28] = {
    nr::platform::ptr_to_u32(&begin_pace_pit_enter_00528fa0),
    nr::platform::ptr_to_u32(&no_action_005291c0),
    nr::platform::ptr_to_u32(&zero_005291d0),
    nr::platform::ptr_to_u32(&path_forward_00526250),
    nr::platform::ptr_to_u32(&path_forward_00526280),
    nr::platform::ptr_to_u32(&path_forward_00526310),
    nr::platform::ptr_to_u32(&path_forward_00526340),
    nr::platform::ptr_to_u32(&path_forward_00526370),
    nr::platform::ptr_to_u32(&pit_enter_segment_limit_005287d0),
    nr::platform::ptr_to_u32(&step_pace_pit_enter_00528fb0),
    nr::platform::ptr_to_u32(&steer_pace_pit_enter_00528fc0),
    nr::platform::ptr_to_u32(&speed_pit_enter_005287b0),
    nr::platform::ptr_to_u32(&path_is_spline_00529270),
    nr::platform::ptr_to_u32(&pit_enter_speed_ratio_00528830),
    nr::platform::ptr_to_u32(&path_forward_005263d0),
    nr::platform::ptr_to_u32(&path_forward_00526400),
    nr::platform::ptr_to_u32(&path_forward_00526420),
    nr::platform::ptr_to_u32(&path_overlay_lookahead_00529280),
    nr::platform::ptr_to_u32(&path_forward_00526440),
    nr::platform::ptr_to_u32(&pit_enter_path_00528810),
    nr::platform::ptr_to_u32(&pit_enter_reference_00528820),
    nr::platform::ptr_to_u32(&stop_kind_005291e0),
    nr::platform::ptr_to_u32(&false_005291f0),
    nr::platform::ptr_to_u32(&identity_00529200),
    nr::platform::ptr_to_u32(&identity_00529210),
    nr::platform::ptr_to_u32(&identity_00529220),
    nr::platform::ptr_to_u32(&identity_00529230),
    0,
};
char pace_pit_enter_name_0074ac44[] = "PacePitEnter";

const Word pace_pit_exit_methods_006f3ff0[28] = {
    nr::platform::ptr_to_u32(&begin_pace_pit_exit_005290d0),
    nr::platform::ptr_to_u32(&no_action_005291c0),
    nr::platform::ptr_to_u32(&zero_005291d0),
    nr::platform::ptr_to_u32(&path_forward_00526250),
    nr::platform::ptr_to_u32(&path_forward_00526280),
    nr::platform::ptr_to_u32(&path_forward_00526310),
    nr::platform::ptr_to_u32(&path_forward_00526340),
    nr::platform::ptr_to_u32(&path_forward_00526370),
    nr::platform::ptr_to_u32(&pit_exit_segment_limit_00528a60),
    nr::platform::ptr_to_u32(&pace_pit_exit_step_005293b0),
    nr::platform::ptr_to_u32(&pace_pit_exit_steering_005290e0),
    nr::platform::ptr_to_u32(&pit_exit_speed_00528a40),
    nr::platform::ptr_to_u32(&path_is_spline_00529270),
    nr::platform::ptr_to_u32(&pit_exit_speed_ratio_00528ac0),
    nr::platform::ptr_to_u32(&path_forward_005263d0),
    nr::platform::ptr_to_u32(&path_forward_00526400),
    nr::platform::ptr_to_u32(&path_forward_00526420),
    nr::platform::ptr_to_u32(&path_overlay_lookahead_00529280),
    nr::platform::ptr_to_u32(&path_forward_00526440),
    nr::platform::ptr_to_u32(&pit_exit_path_00528aa0),
    nr::platform::ptr_to_u32(&pit_exit_reference_00528ab0),
    nr::platform::ptr_to_u32(&stop_kind_005291e0),
    nr::platform::ptr_to_u32(&false_005291f0),
    nr::platform::ptr_to_u32(&identity_00529200),
    nr::platform::ptr_to_u32(&identity_00529210),
    nr::platform::ptr_to_u32(&identity_00529220),
    nr::platform::ptr_to_u32(&identity_00529230),
    0,
};
char pace_pit_exit_name_0074ac54[] = "PacePitExit";

const Word pit_enter_methods_006f3c70[28] = {
    nr::platform::ptr_to_u32(&begin_pit_enter_005283c0),
    nr::platform::ptr_to_u32(&no_action_005291c0),
    nr::platform::ptr_to_u32(&zero_005291d0),
    nr::platform::ptr_to_u32(&path_forward_00526250),
    nr::platform::ptr_to_u32(&path_forward_00526280),
    nr::platform::ptr_to_u32(&path_forward_00526310),
    nr::platform::ptr_to_u32(&path_forward_00526340),
    nr::platform::ptr_to_u32(&path_forward_00526370),
    nr::platform::ptr_to_u32(&pit_enter_segment_limit_005287d0),
    nr::platform::ptr_to_u32(&step_pit_enter_00528410),
    nr::platform::ptr_to_u32(&steer_pit_enter_00528650),
    nr::platform::ptr_to_u32(&speed_pit_enter_005287b0),
    nr::platform::ptr_to_u32(&path_is_spline_00529270),
    nr::platform::ptr_to_u32(&pit_enter_speed_ratio_00528830),
    nr::platform::ptr_to_u32(&path_forward_005263d0),
    nr::platform::ptr_to_u32(&path_forward_00526400),
    nr::platform::ptr_to_u32(&path_forward_00526420),
    nr::platform::ptr_to_u32(&path_overlay_lookahead_00529280),
    nr::platform::ptr_to_u32(&path_forward_00526440),
    nr::platform::ptr_to_u32(&pit_enter_path_00528810),
    nr::platform::ptr_to_u32(&pit_enter_reference_00528820),
    nr::platform::ptr_to_u32(&stop_kind_005291e0),
    nr::platform::ptr_to_u32(&false_005291f0),
    nr::platform::ptr_to_u32(&identity_00529200),
    nr::platform::ptr_to_u32(&identity_00529210),
    nr::platform::ptr_to_u32(&identity_00529220),
    nr::platform::ptr_to_u32(&identity_00529230),
    0,
};
char pit_enter_name_0074ac00[] = "PitEnter";

const Word pit_exit_methods_006f3ce0[28] = {
    nr::platform::ptr_to_u32(&begin_pit_exit_00528850),
    nr::platform::ptr_to_u32(&no_action_005291c0),
    nr::platform::ptr_to_u32(&zero_005291d0),
    nr::platform::ptr_to_u32(&path_forward_00526250),
    nr::platform::ptr_to_u32(&path_forward_00526280),
    nr::platform::ptr_to_u32(&path_forward_00526310),
    nr::platform::ptr_to_u32(&path_forward_00526340),
    nr::platform::ptr_to_u32(&path_forward_00526370),
    nr::platform::ptr_to_u32(&pit_exit_segment_limit_00528a60),
    nr::platform::ptr_to_u32(&pit_exit_no_limit_step_005288b0),
    nr::platform::ptr_to_u32(&pit_exit_steering_00528910),
    nr::platform::ptr_to_u32(&pit_exit_speed_00528a40),
    nr::platform::ptr_to_u32(&path_is_spline_00529270),
    nr::platform::ptr_to_u32(&pit_exit_speed_ratio_00528ac0),
    nr::platform::ptr_to_u32(&path_forward_005263d0),
    nr::platform::ptr_to_u32(&path_forward_00526400),
    nr::platform::ptr_to_u32(&path_forward_00526420),
    nr::platform::ptr_to_u32(&path_overlay_lookahead_00529280),
    nr::platform::ptr_to_u32(&path_forward_00526440),
    nr::platform::ptr_to_u32(&pit_exit_path_00528aa0),
    nr::platform::ptr_to_u32(&pit_exit_reference_00528ab0),
    nr::platform::ptr_to_u32(&stop_kind_005291e0),
    nr::platform::ptr_to_u32(&false_005291f0),
    nr::platform::ptr_to_u32(&identity_00529200),
    nr::platform::ptr_to_u32(&identity_00529210),
    nr::platform::ptr_to_u32(&identity_00529220),
    nr::platform::ptr_to_u32(&identity_00529230),
    0,
};
char pit_exit_name_0074ac0c[] = "PitExit";

const Word pit_exit_no_limit_methods_006f3d50[28] = {
    nr::platform::ptr_to_u32(&begin_pit_exit_00528850),
    nr::platform::ptr_to_u32(&no_action_005291c0),
    nr::platform::ptr_to_u32(&zero_005291d0),
    nr::platform::ptr_to_u32(&path_forward_00526250),
    nr::platform::ptr_to_u32(&path_forward_00526280),
    nr::platform::ptr_to_u32(&path_forward_00526310),
    nr::platform::ptr_to_u32(&path_forward_00526340),
    nr::platform::ptr_to_u32(&path_forward_00526370),
    nr::platform::ptr_to_u32(&pit_exit_no_limit_segment_limit_00528bf0),
    nr::platform::ptr_to_u32(&pit_exit_no_limit_step_005288b0),
    nr::platform::ptr_to_u32(&pit_exit_no_limit_steering_00528ae0),
    nr::platform::ptr_to_u32(&pit_exit_speed_00528a40),
    nr::platform::ptr_to_u32(&path_is_spline_00529270),
    nr::platform::ptr_to_u32(&pit_exit_no_limit_speed_ratio_00528c10),
    nr::platform::ptr_to_u32(&path_forward_005263d0),
    nr::platform::ptr_to_u32(&path_forward_00526400),
    nr::platform::ptr_to_u32(&path_forward_00526420),
    nr::platform::ptr_to_u32(&path_overlay_lookahead_00529280),
    nr::platform::ptr_to_u32(&path_forward_00526440),
    nr::platform::ptr_to_u32(&pit_exit_path_00528aa0),
    nr::platform::ptr_to_u32(&pit_exit_reference_00528ab0),
    nr::platform::ptr_to_u32(&stop_kind_005291e0),
    nr::platform::ptr_to_u32(&false_005291f0),
    nr::platform::ptr_to_u32(&identity_00529200),
    nr::platform::ptr_to_u32(&identity_00529210),
    nr::platform::ptr_to_u32(&identity_00529220),
    nr::platform::ptr_to_u32(&identity_00529230),
    0,
};
char pit_exit_no_limit_name_0074ac14[] = "PitExitNoLimit";

const Word pit_stall_exit_methods_006f3c00[28] = {
    nr::platform::ptr_to_u32(&begin_pit_stall_exit_00527f80),
    nr::platform::ptr_to_u32(&no_action_005291c0),
    nr::platform::ptr_to_u32(&zero_005291d0),
    nr::platform::ptr_to_u32(&path_forward_00526250),
    nr::platform::ptr_to_u32(&path_forward_00526280),
    nr::platform::ptr_to_u32(&path_forward_00526310),
    nr::platform::ptr_to_u32(&path_forward_00526340),
    nr::platform::ptr_to_u32(&path_forward_00526370),
    nr::platform::ptr_to_u32(&stall_segment_speed_00526390),
    nr::platform::ptr_to_u32(&step_pit_stall_exit_00528080),
    nr::platform::ptr_to_u32(&steer_pit_stall_exit_00528100),
    nr::platform::ptr_to_u32(&speed_pit_stall_exit_005283a0),
    nr::platform::ptr_to_u32(&path_is_spline_00529270),
    nr::platform::ptr_to_u32(&stall_speed_ratio_005263b0),
    nr::platform::ptr_to_u32(&stall_cubic_direction_005265f0),
    nr::platform::ptr_to_u32(&path_forward_00526400),
    nr::platform::ptr_to_u32(&path_forward_00526420),
    nr::platform::ptr_to_u32(&path_overlay_lookahead_00529280),
    nr::platform::ptr_to_u32(&path_forward_00526440),
    nr::platform::ptr_to_u32(&stall_path_00526660),
    nr::platform::ptr_to_u32(&stall_path_00526670),
    nr::platform::ptr_to_u32(&stop_kind_005291e0),
    nr::platform::ptr_to_u32(&false_005291f0),
    nr::platform::ptr_to_u32(&identity_00529200),
    nr::platform::ptr_to_u32(&identity_00529210),
    nr::platform::ptr_to_u32(&identity_00529220),
    nr::platform::ptr_to_u32(&identity_00529230),
    0,
};
char pit_stall_enter_name_0074abe0[] = "PitStallEnter";
char pit_stall_exit_name_0074abf0[] = "PitStallExit";
} // namespace

const PitStallEnterMethods pit_stall_enter_methods_006f3b90{
    {
        nr::platform::ptr_to_u32(&begin_pit_stall_enter_005279d0),
        nr::platform::ptr_to_u32(&no_action_005291c0),
        nr::platform::ptr_to_u32(&zero_005291d0),
        nr::platform::ptr_to_u32(&path_forward_00526250),
        nr::platform::ptr_to_u32(&path_forward_00526280),
        nr::platform::ptr_to_u32(&path_forward_00526310),
        nr::platform::ptr_to_u32(&path_forward_00526340),
        nr::platform::ptr_to_u32(&path_forward_00526370),
        nr::platform::ptr_to_u32(&stall_segment_speed_00526390),
        nr::platform::ptr_to_u32(&step_pit_stall_enter_00527ac0),
        nr::platform::ptr_to_u32(&steer_pit_stall_enter_00527bf0),
        nr::platform::ptr_to_u32(&speed_pit_stall_enter_00527f60),
        nr::platform::ptr_to_u32(&path_is_spline_00529270),
        nr::platform::ptr_to_u32(&stall_speed_ratio_005263b0),
        nr::platform::ptr_to_u32(&stall_cubic_direction_005265f0),
        nr::platform::ptr_to_u32(&path_forward_00526400),
        nr::platform::ptr_to_u32(&path_forward_00526420),
        nr::platform::ptr_to_u32(&path_overlay_lookahead_00529280),
        nr::platform::ptr_to_u32(&path_forward_00526440),
        nr::platform::ptr_to_u32(&stall_path_00526660),
        nr::platform::ptr_to_u32(&stall_path_00526670),
        nr::platform::ptr_to_u32(&stop_kind_005291e0),
        nr::platform::ptr_to_u32(&false_005291f0),
        nr::platform::ptr_to_u32(&identity_00529200),
        nr::platform::ptr_to_u32(&identity_00529210),
        nr::platform::ptr_to_u32(&identity_00529220),
        nr::platform::ptr_to_u32(&identity_00529230),
    },
    __builtin_bit_cast(float, 0x42accccdu),
};

// Server CRT 2255 (0071C33C): 00525C50 tail-calls 00525C60.
void __cdecl cpp_initializer_00525c50() {
  auto *const path = state<0x00bd69e0>;
  field<char *>(path, 4) = pit_stall_enter_name_0074abe0;
  field<Word>(path, 8) = 2;
  field<const Word *>(path) = pit_stall_enter_methods_006f3b90.callbacks;
}

// Server CRT 2256 (0071C340): 00525C80 tail-calls 00525C90.
void __cdecl cpp_initializer_00525c80() {
  auto *const path = state<0x00bd6904>;
  field<char *>(path, 4) = pit_stall_exit_name_0074abf0;
  field<Word>(path, 8) = 3;
  field<const Word *>(path) = pit_stall_exit_methods_006f3c00;
}

// Server CRT 2257 (0071C344): 00525CB0 tail-calls 00525CC0.
void __cdecl cpp_initializer_00525cb0() {
  auto *const path = state<0x00bd69ac>;
  field<char *>(path, 4) = pit_enter_name_0074ac00;
  field<Word>(path, 8) = 4;
  field<const Word *>(path) = pit_enter_methods_006f3c70;
}

// Server CRT 2258 (0071C348): 00525CE0 tail-calls 00525CF0.
void __cdecl cpp_initializer_00525ce0() {
  auto *const path = state<0x00bd69ec>;
  field<char *>(path, 4) = pit_exit_name_0074ac0c;
  field<Word>(path, 8) = 5;
  field<const Word *>(path) = pit_exit_methods_006f3ce0;
}

// Server CRT 2259: 00525D10 tail-calls 00525D20.
void __cdecl cpp_initializer_00525d10() {
  auto *const path = state<0x00bd6a14>;
  field<char *>(path, 4) = pit_exit_no_limit_name_0074ac14;
  field<Word>(path, 8) = 6;
  field<const Word *>(path) = pit_exit_no_limit_methods_006f3d50;
}

// Server CRT 2263: 00525E00 tail-calls 00525E10.
void __cdecl cpp_initializer_00525e00() {
  auto *const pacing = state<0x00bd695c>;
  field<char *>(pacing, 4) = pacing_path_name_0074ac3c;
  field<Word>(pacing, 8) = 10;
  field<const Word *>(pacing) = pacing_path_methods_006f3f10;
}

// Server CRT 2264 (0071C360): 00525E30 tail-calls 00525E40.
void __cdecl cpp_initializer_00525e30() {
  auto *const path = state<0x00bd694c>;
  field<char *>(path, 4) = pace_pit_enter_name_0074ac44;
  field<Word>(path, 8) = 11;
  field<const Word *>(path) = pace_pit_enter_methods_006f3f80;
}

// Server CRT 2265: 00525E60 tail-calls 00525E70.
void __cdecl cpp_initializer_00525e60() {
  auto *const path = state<0x00bd6974>;
  field<char *>(path, 4) = pace_pit_exit_name_0074ac54;
  field<Word>(path, 8) = 12;
  field<const Word *>(path) = pace_pit_exit_methods_006f3ff0;
}
} // namespace nr2003::server
#endif
