#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error This unit requires the extended x87 compiler rule.
#endif

#include "server_pit_stall.h"

#include "game_server_track_wrap.h"
#include "session_model_geometry.h"

namespace nr2003::server {
extern Byte track_range_directory_00bdae08[0xc];
extern void *selected_model_0075fba8;

bool __cdecl compare_track_path_range_0052edd0(float, float, float);
float __cdecl track_length_0051692a();
long double __cdecl track_position_wrap_00516b1a(Word);
Byte *__thiscall pit_lane_record_00535d70(Byte *, Word);
long double __thiscall pit_lane_speed_004ffa90(Byte *);
void __cdecl cap_pit_exit_speed_00527d70(Byte *, float *, Byte);

namespace {
enum : Word {
  pit_path_switch_offset = 0x00bdae43 - 0x00760000,
  pit_path_position_offset = 0x00bdae44 - 0x00760000,
  first_pit_path_offset = 0x00bd692c - 0x00760000,
  second_pit_path_offset = 0x00bd6910 - 0x00760000,
  pit_completion_receiver_offset = 0x00bd69e0 - 0x00760000,
};

constexpr float pit_enter_range_006e9478 = __builtin_bit_cast(float, 0x41200000u);
constexpr float pit_enter_acceleration_scale_006f39d0 =
    __builtin_bit_cast(float, 0x3eaaaaabu);
constexpr float pit_enter_response_floor_006ec020 =
    __builtin_bit_cast(float, 0x3f666666u);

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

// Server 00528610: sample target position via +0x14 and evaluate path +0x3C.
void __cdecl update_pit_enter_distance_00528610(Byte *car) {
  Word position = 0;
  Word unused1 = 0;
  Word unused2 = 0;
  Byte *const geom = field<Byte *>(car, 0x13a3);
  vmethod<void(__thiscall *)(Byte *, Byte *, Word *, Word *, Word *)>(
      geom, 0x14)(geom, car, &position, &unused1, &unused2);
  Byte *const path = field<Byte *>(car, 0x13bb);
  const long double distance =
      vmethod<long double(__thiscall *)(Byte *, Byte *, Word)>(path, 0x3c)(
          path, car, position);
  field<float>(car, 0x1ca2) = static_cast<float>(distance);
}

// Server 0052B9B0.
Byte *__thiscall set_pit_enter_flag_0052b9b0(Byte *car, Word bit) {
  field<Word>(car, 0x16ba) |= (1u << (bit & 31u));
  return car;
}
} // namespace

// Server 005283C0.
void __thiscall begin_pit_enter_005283c0(Byte *self, Byte *car) {
  if (field<Byte>(server_zero_state_00760000, pit_path_switch_offset) != 0) {
    field<Byte *>(car, 0x13bb) = select_pit_path_00525f10(car);
  } else {
    const Word index = field<Word>(field<Byte *>(car, 0x21e8), 0);
    field<Byte *>(car, 0x13bb) = stop_paths_0074abc4[index];
  }
  field<Word>(car, 0x1986) = 0;
  vmethod<void(__thiscall *)(Byte *, Byte *)>(self, 0x24)(self, car);
}

// Server 00528410: both range tests use fresh position loads.
void __thiscall step_pit_enter_00528410(Byte *, Byte *car) {
  Byte *const first_path = server_zero_state_00760000 + first_pit_path_offset;
  Byte *const second_path = server_zero_state_00760000 + second_pit_path_offset;
  Byte *const completion_receiver =
      server_zero_state_00760000 + pit_completion_receiver_offset;

  if (field<Byte>(server_zero_state_00760000, pit_path_switch_offset) != 0 &&
      field<Byte *>(car, 0x13bb) == first_path) {
    const float pit_pos =
        field<float>(server_zero_state_00760000, pit_path_position_offset);
    const float upper =
        static_cast<float>(static_cast<long double>(pit_pos) +
                           static_cast<long double>(pit_enter_range_006e9478));
    if (compare_track_path_range_0052edd0(field<float>(car, 0x186a), pit_pos,
                                          upper)) {
      field<Byte *>(car, 0x13bb) = second_path;
    }
  }

  update_pit_enter_distance_00528610(car);

  if (field<Byte>(server_zero_state_00760000, pit_path_switch_offset) != 0 &&
      field<Byte *>(car, 0x13bb) == first_path) {
    float target_pos = 0.0f;
    Word unused1 = 0;
    Word unused2 = 0;
    Byte *const geom = field<Byte *>(car, 0x13a3);
    vmethod<void(__thiscall *)(Byte *, Byte *, float *, Word *, Word *)>(
        geom, 0x14)(geom, car, &target_pos, &unused1, &unused2);
    const float pit_pos =
        field<float>(server_zero_state_00760000, pit_path_position_offset);
    const float delta =
        static_cast<float>(static_cast<long double>(target_pos) -
                           static_cast<long double>(pit_pos));
    const float wrapped = static_cast<float>(
        track_position_wrap_00516b1a(__builtin_bit_cast(Word, delta)));
    const long double half_length =
        static_cast<long double>(track_length_0051692a()) *
        static_cast<long double>(__builtin_bit_cast(float, session_half_006e944c));
    if (half_length > static_cast<long double>(wrapped)) {
      const float fresh_pit_pos =
          field<float>(server_zero_state_00760000, pit_path_position_offset);
      if (compare_track_path_range_0052edd0(field<float>(car, 0x186a),
                                            fresh_pit_pos, target_pos) ||
          field<float>(car, 0x1ca2) < session_zero_006e9454) {
        field<float>(car, 0x1ca2) = static_cast<float>(
            static_cast<long double>(track_length_0051692a()) +
            static_cast<long double>(field<float>(car, 0x1ca2)));
      }
    }
  }

  Byte *const lane_info = field<Byte *>(car, 0x21e8);
  const long double lane_limit = static_cast<long double>(
      car == selected_model_0075fba8 ? field<float>(lane_info, 0x10)
                                     : field<float>(lane_info, 8));
  if (!(field<float>(car, 0x1ca2) > session_zero_006e9454))
    return;
  if (!(lane_limit > static_cast<long double>(field<float>(car, 0x1ca2))))
    return;

  const Byte flag = pit_lane_flag_004ffab0(lane_info);
  Byte *const fresh_lane = field<Byte *>(car, 0x21e8);
  const float lane_value = field<float>(fresh_lane, 0x3c);
  if (flag != 0)
    field<float>(car, 0x1b85) = lane_value;
  else
    field<float>(car, 0x1b89) = lane_value;

  const long double completion_limit = static_cast<long double>(
      car == selected_model_0075fba8 ? field<float>(fresh_lane, 0x0c)
                                     : field<float>(fresh_lane, 4));
  if (completion_limit > static_cast<long double>(field<float>(car, 0x1ca2))) {
    if (field<Byte *>(car, 0x13b7) == nullptr) {
      field<Byte *>(car, 0x1b91) = completion_receiver;
      field<Byte *>(car, 0x13b7) = completion_receiver;
      field<Byte *>(car, 0x13b3) = completion_receiver;
      vmethod<void(__thiscall *)(Byte *, Byte *)>(completion_receiver, 0)(
          completion_receiver, car);
    } else {
      field<Byte *>(car, 0x13b7) = completion_receiver;
      field<Byte>(car, 0x16b9) = 1;
    }
  }
  set_pit_enter_flag_0052b9b0(car, 4);
}

// Server 00528650: preserve binary32 rounding points and lane rereads after the
// steering callback.
void __thiscall steer_pit_enter_00528650(Byte *self, Byte *car, float *out0,
                                         float *out1, float *out2) {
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

  const long double response =
      ((static_cast<long double>(capped_v) +
        static_cast<long double>(delta_v_f)) -
       static_cast<long double>(original_v)) *
      static_cast<long double>(pit_enter_acceleration_scale_006f39d0);
  field<float>(car, 0x1986) = static_cast<float>(response);
  if (response > static_cast<long double>(field<float>(car, 0x1b75))) {
    field<Word>(car, 0x1986) = field<Word>(car, 0x1b75);
  }

  const long double floor_val =
      static_cast<long double>(sample_scale) *
      static_cast<long double>(field<float>(car, 0x1972)) *
      static_cast<long double>(pit_enter_response_floor_006ec020);
  if (floor_val < static_cast<long double>(field<float>(car, 0x1986))) {
    field<float>(car, 0x1986) = static_cast<float>(floor_val);
  } else if (-floor_val > static_cast<long double>(field<float>(car, 0x1986))) {
    field<float>(car, 0x1986) = static_cast<float>(-floor_val);
  }

  Byte *const path = field<Byte *>(car, 0x13bb);
  vmethod<void(__thiscall *)(Byte *, Byte *, float *, float *, float *)>(
      path, 0x28)(path, car, out0, out1, out2);

  Byte *const first_path = server_zero_state_00760000 + first_pit_path_offset;
  if (field<Byte>(server_zero_state_00760000, pit_path_switch_offset) != 0 &&
      field<Byte *>(car, 0x13bb) != first_path) {
    return;
  }

  Byte *const record = pit_lane_record_00535d70(
      track_range_directory_00bdae08, field<Word>(field<Byte *>(car, 0x21e8), 0));
  if (track_pair_wrap_0051684a(field<Word>(car, 0x186a),
                               field<Word>(record, 0xb)) <
          static_cast<long double>(session_zero_006e9454) &&
      field<float>(car, 0x1872) > session_zero_006e9454) {
    const long double v = static_cast<long double>(field<float>(car, 0x1872));
    const long double term =
        (static_cast<long double>(sample_gain) /
         static_cast<long double>(sample_scale)) *
        static_cast<long double>(field<float>(car, 0x1986));
    *out2 = static_cast<float>(term / (v * v) + static_cast<long double>(*out2));
  }
}

// Server 005287B0.
void __thiscall speed_pit_enter_005287b0(Byte *, Byte *car, float *output) {
  *output = static_cast<float>(
      static_cast<long double>(field<float>(car, 0x1986)) *
          static_cast<long double>(pit_speed_step_006e962c) +
      static_cast<long double>(field<float>(car, 0x1872)));
}

// Server 005287D0.
long double __thiscall
pit_enter_segment_limit_005287d0(Byte *, Byte *car, Word segment) {
  const long double lane_speed =
      pit_lane_speed_004ffa90(field<Byte *>(car, 0x21e8));
  if (lane_speed > static_cast<long double>(session_zero_006e9454))
    return lane_speed;
  Byte *const path = field<Byte *>(car, 0x13bb);
  return vmethod<long double(__thiscall *)(Byte *, Byte *, Word)>(path, 0x20)(
      path, car, segment);
}

// Server 00528810.
Byte *__thiscall pit_enter_path_00528810(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}

// Server 00528820.
Byte *__thiscall pit_enter_reference_00528820(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}

// Server 00528830.
long double __thiscall pit_enter_speed_ratio_00528830(Byte *self, Byte *car) {
  const long double limit =
      vmethod<long double(__thiscall *)(Byte *, Byte *, Word)>(self, 0x20)(
          self, car, field<Word>(car, 0x186e));
  return static_cast<long double>(field<float>(car, 0x1872)) / limit;
}
} // namespace nr2003::server
