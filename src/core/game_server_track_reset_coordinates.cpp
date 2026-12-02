#include "../physics/coefficient_table.h"
#include "../physics/track_coordinates.h"
#include "game_server_track_initialize.h"
#include "session_model_geometry.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384 &&
              sizeof(void *) == 4);

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
void *__cdecl build_track_reset_axes_005f57f0(void *, void *, const void *);
void *__cdecl write_track_reset_angle_005f6fb0(void *, const void *);
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
extern const std::uint8_t track_child_update_speed_bias_006eee48[];
long double __cdecl crt_asin_006c6a70(long double);
std::uint32_t __cdecl write_track_angles_005f55a0(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
extern const std::uint8_t track_pose_pitch_scale_006f41e8[];
extern const std::uint8_t track_pose_roll_scale_006f41e4[];
extern std::uint8_t model_prepare_scalar_00b8e2c8[];
#define TRACK_SURFACE_POSE update_track_surface_pose_0052d210
#define TRACK_SURFACE_POSE_SLOT update_track_surface_pose_slot_0051c980
#else
namespace nr2003::core {
// Other Main callers still use the original void symbol and read ST0 directly.
long double __cdecl wrap_reset_position(std::uint32_t) __asm__(
    "?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
long double __cdecl crt_asin_006c6f60(long double);
std::uint32_t __cdecl write_track_angles_005f5a90(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
extern const std::uint8_t track_pose_pitch_scale_006f51e8[];
extern const std::uint8_t track_pose_roll_scale_006f51e4[];
#define TRACK_SURFACE_POSE update_track_surface_pose_0052d700
#define TRACK_SURFACE_POSE_SLOT update_track_surface_pose_slot_0051ce70
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr::physics::TrackSurfaceFrame;
using nr::physics::TrackSurfacePoint;
using nr2003::core::binding_add_float;
using nr2003::core::binding_atan;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_store_float;

#if defined(NR2003_SERVER_TRACK_RESET)
constexpr auto build_axes = build_track_reset_axes_005f57f0;
constexpr auto wrap_reset_position = track_position_wrap_00516b1a;
constexpr auto *speed_scale = track_child_update_speed_bias_006eee48;
constexpr auto sample_surface = sample_track_surface_005161aa;
constexpr auto write_pose_heading = write_track_reset_angle_005f6fb0;
constexpr auto write_pose_angles = write_track_angles_005f55a0;
constexpr auto pose_asin = crt_asin_006c6a70;
constexpr auto *pose_half = &session_half_006e944c;
constexpr auto *pose_one = &session_one_006e87d8;
constexpr auto *pose_pitch_scale = track_pose_pitch_scale_006f41e8;
constexpr auto *pose_roll_scale = track_pose_roll_scale_006f41e4;
constexpr auto *pose_load = model_prepare_scalar_00b8e2c8;
constexpr auto *pose_pitch_response = &coefficient_records_00749ad8[11].value;
constexpr auto *pose_roll_response = &coefficient_records_00749ad8[12].value;
#else
constexpr auto build_axes = build_track_reset_axes_005f5ce0;
constexpr auto *speed_scale = track_child_update_speed_bias_006efe48;
constexpr auto sample_surface = nr::physics::sample_track_surface_0051669a;
constexpr auto write_pose_heading = write_track_reset_angle_005f74a0;
constexpr auto write_pose_angles = write_track_angles_005f5a90;
constexpr auto pose_asin = crt_asin_006c6f60;
constexpr auto *pose_half = &nr::physics::track_half_006ea44c;
constexpr auto *pose_one = &nr::physics::track_one_006e97d8;
constexpr auto *pose_pitch_scale = track_pose_pitch_scale_006f51e8;
constexpr auto *pose_roll_scale = track_pose_roll_scale_006f51e4;
constexpr auto *pose_load = model_prepare_scalar_00b8f258;
constexpr auto *pose_pitch_response =
    &nr::physics::coefficient_records_0074aa70[11].value;
constexpr auto *pose_roll_response =
    &nr::physics::coefficient_records_0074aa70[12].value;
#endif

#pragma pack(push, 1)
template <class T> struct __attribute__((may_alias)) PackedField {
  T value;
};
#pragma pack(pop)

template <class T>
__forceinline const volatile T &field(const void *base, unsigned offset = 0) {
  return reinterpret_cast<const volatile PackedField<T> *>(
             static_cast<const Byte *>(base) + offset)
      ->value;
}

__forceinline volatile float &pose_value(Byte *car, unsigned offset) {
  return reinterpret_cast<volatile PackedField<float> *>(car + offset)->value;
}

__forceinline void store_word(void *base, unsigned offset, Word word) {
  reinterpret_cast<volatile PackedField<Word> *>(static_cast<Byte *>(base) +
                                                 offset)
      ->value = word;
}

__forceinline long double product(const void *left, unsigned i,
                                  const void *right, unsigned j) {
  return binding_multiply_float(binding_load_float(field<float>(left, i)),
                                field<float>(right, j));
}

__forceinline long double scale_speed(long double value) {
  return binding_multiply_float(value, field<float>(speed_scale));
}
} // namespace

// Main 005F74A0 / Server 005F6FB0.
__declspec(noinline) void *__cdecl
#if defined(NR2003_SERVER_TRACK_RESET)
write_track_reset_angle_005f6fb0
#else
write_track_reset_angle_005f74a0
#endif
    (void *output_arg, const void *basis_arg) {
  const auto y = binding_load_float(field<float>(basis_arg, 0x0c));
  const auto x = binding_load_float(field<float>(basis_arg));
  const auto angle = binding_atan(y, x);
  binding_store_float(output_arg, angle);
  return output_arg;
}

// Main 0051E1C0 / Server 0051DCD0.
__declspec(noinline) void *__cdecl
#if defined(NR2003_SERVER_TRACK_RESET)
write_track_reset_coordinates_0051dcd0
#else
write_track_reset_coordinates_0051e1c0
#endif
    (void *frame_arg, Word height_arg, void *distance_arg, void *lateral_arg,
     void *height_out_arg, void *angle_arg, void *along_speed_arg,
     void *across_speed_arg, void *normal_speed_arg, void *final_speed_arg,
     void *axis_arg, void *across_arg) {
  auto *const across = across_arg;
  const auto *const frame = static_cast<const Byte *>(frame_arg);
  auto *const axis = axis_arg;
  const auto *const normal = frame + 0x24;

  store_word(axis, 0, field<Word>(frame, 0x34));
  store_word(axis, 4, field<Word>(frame, 0x38));
  build_axes(axis, across, normal);

  const auto wrapped = wrap_reset_position(field<Word>(frame, 0x3c));
  binding_store_float(distance_arg, wrapped);
  store_word(lateral_arg, 0, field<Word>(frame, 0x40));

  const auto along_z = product(frame, 0x14, axis, 8);
  const auto along_y = product(frame, 0x10, axis, 4);
  const auto along_zy = along_z + along_y;
  const auto along_x = product(frame, 0x0c, axis, 0);
  binding_store_float(along_speed_arg, scale_speed(along_zy + along_x));

  const auto across_z = product(frame, 0x14, across, 8);
  const auto across_y = product(frame, 0x10, across, 4);
  const auto across_zy = across_z + across_y;
  const auto across_x = product(across, 0, frame, 0x0c);
  binding_store_float(across_speed_arg, scale_speed(across_zy + across_x));

  const float height_f = __builtin_bit_cast(float, height_arg);
  const auto height = binding_load_float(height_f);
  const auto raised_height =
      binding_add_float(height, field<float>(frame, 0x30));
  const auto height_delta = nr2003::core::binding_subtract_from_float(
      raised_height, field<float>(frame, 8));
  binding_store_float(height_out_arg, binding_multiply_float(
                                          height_delta, field<float>(normal, 8)));

  const auto normal_z = product(frame, 0x14, normal, 8);
  const auto normal_y = product(frame, 0x10, normal, 4);
  const auto normal_zy = normal_z + normal_y;
  const auto normal_x = product(frame, 0x0c, normal, 0);
  binding_store_float(normal_speed_arg, scale_speed(normal_zy + normal_x));
#if defined(NR2003_SERVER_TRACK_RESET)
  write_track_reset_angle_005f6fb0(angle_arg, frame + 0x58);
#else
  write_track_reset_angle_005f74a0(angle_arg, frame + 0x58);
#endif

  const auto final_speed =
      scale_speed(binding_load_float(field<float>(frame, 0x94)));
  binding_store_float(final_speed_arg, final_speed);
  return final_speed_arg;
}

// Main 0052D700 / Server 0052D210. The reset routine at Main 0052D210 is
// separate.
__declspec(noinline) Word __thiscall TRACK_SURFACE_POSE(Byte *car) {
  if (field<Byte>(car, 0x139f) & 0x10) {
    pose_value(car, 0x18aa) = static_cast<float>(
        static_cast<long double>(field<float>(car, 0x1a92)) +
        static_cast<long double>(field<float>(car, 0x18a6)));
  } else {
    const auto *const frame = field<const TrackSurfaceFrame *>(car, 0x1a76);
    write_pose_heading(car + 0x18aa, reinterpret_cast<const Byte *>(frame) +
                                         offsetof(TrackSurfaceFrame, basis));
  }

  const auto *const sample_frame =
      field<const TrackSurfaceFrame *>(car, 0x1a76);
  const TrackSurfacePoint offsets[4] = {
      {1.4f, 0.76f, 0.0f},
      {1.4f, -0.76f, 0.0f},
      {-1.4f, 0.76f, 0.0f},
      {-1.4f, -0.76f, 0.0f},
  };
  TrackSurfacePoint transformed[4], surface[4];
  Word materials[4];
  sample_surface(sample_frame, 4, offsets, transformed, surface, nullptr,
                 materials);

  // Longitudinal pair averages round to binary32 before use in height and pitch.
  const auto half = static_cast<long double>(field<float>(pose_half));
  const float front = static_cast<float>(
      (static_cast<long double>(surface[1].z) + surface[0].z) * half);
  auto *const frame = field<TrackSurfaceFrame *>(car, 0x1a76);
  const float rear = static_cast<float>(
      (static_cast<long double>(surface[3].z) + surface[2].z) * half);
  pose_value(car, 0x18d2) = static_cast<float>(
      (static_cast<long double>(rear) + front) * half -
      field<float>(frame, 0x30));
  const long double pitch_sine =
      (static_cast<long double>(rear) - front) * field<float>(pose_pitch_scale);

  // The recovered asin ABI passes an 80-bit argument and returns it through ST0.
  const auto pitch = pose_asin(pitch_sine);
  const float rounded_pitch =
      static_cast<float>(pitch + field<float>(car, 0x18da));
  pose_value(car, 0x18d6) = rounded_pitch;
  pose_value(car, 0x18ca) = rounded_pitch;

  // Lateral pair averages stay in extended precision before subtraction.
  const long double left_avg =
      (static_cast<long double>(surface[2].z) + surface[0].z) * half;
  const long double right_avg =
      (static_cast<long double>(surface[3].z) + surface[1].z) * half;
  const long double roll_sine =
      (left_avg - right_avg) * field<float>(pose_roll_scale);

  const auto roll = pose_asin(roll_sine);
  const float rounded_roll =
      static_cast<float>(roll + field<float>(car, 0x18e2));
  pose_value(car, 0x18de) = rounded_roll;
  pose_value(car, 0x18ce) = rounded_roll;

  const Word yaw_bits = field<Word>(car, 0x18aa);
  const Word pitch_bits = __builtin_bit_cast(Word, rounded_pitch);
  const Word roll_bits = __builtin_bit_cast(Word, rounded_roll);
  const auto angles_result =
      write_pose_angles(frame, yaw_bits, pitch_bits, roll_bits);

  // The frame keeps the base angles. Apply the live load responses only to the car.
  const long double inv_load =
      static_cast<long double>(field<float>(pose_one)) / field<float>(pose_load);
  const long double pitch_delta =
      -(static_cast<long double>(field<float>(car, 0x1992)) * inv_load *
        *static_cast<const volatile float *>(pose_pitch_response)) +
      field<float>(car, 0x18e6);
  pose_value(car, 0x18aa) = static_cast<float>(
      pitch_delta * field<float>(car, 0x1a96) + field<float>(car, 0x18aa));
  pose_value(car, 0x18ca) = static_cast<float>(
      pitch_delta * field<float>(car, 0x1a9a) + field<float>(car, 0x18ca));

  const long double roll_delta =
      static_cast<long double>(field<float>(car, 0x199e)) * inv_load *
          *static_cast<const volatile float *>(pose_roll_response) +
      field<float>(car, 0x18ee) + field<float>(car, 0x18ea);
  pose_value(car, 0x18ce) =
      static_cast<float>(roll_delta + field<float>(car, 0x18ce));

  return angles_result;
}

// Main 0051CE70 / Server 0051C980: the slot's own receiver is not the car.
void __thiscall TRACK_SURFACE_POSE_SLOT(void *, Byte *car) {
  TRACK_SURFACE_POSE(car);
}
}
