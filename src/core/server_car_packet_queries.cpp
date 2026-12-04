#include "graphics/main_model_render_selection.h"
#include "recorded_model_activation.h"
#include "session_model_geometry.h"
#include <cmath>

namespace nr2003::server {
bool __cdecl in_server_005f83a0();
std::uint32_t __cdecl track_reset_frame_mode_005a1a10(void *frame);
extern std::uint8_t rule_model_records_00acbaa0[];

const double track_constant_006e8808 = 1.0;

namespace {
// Float32 and Float64 literals from the stock Server .rdata.
const float rate_scale_006f4a54 = 0x1.3193d6p+3f;
const float rate_minimum_006ebff8 = 300.0f;
const float rate_maximum_006f41f4 = 32000.0f;
const double small_motion_006ee6c8 = 0x1.999999999999ap-4;
const double motion_angle_cutoff_006ee7f8 = 0x1.6666666666666p-2;
const double motion_z_cutoff_006ec050 = 5.0;
const float ratio_scale_006f5f10 = 0x1.ace688p-4f;
const float ratio_floor_006f39dc = 0x1.b33334p-1f;
const float ratio_ceiling_006f5f0c = 0x1.2b851ep+0f;

// CRT_SETUP_RECORD(2509) supplies this live configuration record.
enum : unsigned {
  ratio_configuration_offset = 0x00c04630u - 0x00760000u,
  ratio_factor_offset = 0x6eu * 4u,
};
} // namespace

// 00554AB0 returns the live Float32 at 00BF53D0 through ST0.
float __cdecl car_packet_load_float_00554ab0() {
  return *reinterpret_cast<const volatile float *>(server_zero_state_00760000 +
                                                   (0x00bf53d0 - 0x00760000));
}

// 00554A20 scales the live rate at 00BF5E38 and clamps strict extremes.
float __cdecl car_packet_clamped_rate_00554a20() {
  const float raw = *reinterpret_cast<const volatile float *>(
      server_zero_state_00760000 + 0x495e38u);
  const float scaled = raw * rate_scale_006f4a54;
  if (scaled < rate_minimum_006ebff8)
    return rate_minimum_006ebff8;
  if (scaled > rate_maximum_006f41f4)
    return rate_maximum_006f41f4;
  return scaled;
}

std::uint32_t __cdecl car_packet_style_00554b70() {
  return model_frame_styles_0074b9e0[1];
}

// 00554B90: ordered strict less-than against 0.1.
std::uint32_t __cdecl car_packet_motion_x_small_00554b90() {
  const float x = *reinterpret_cast<const volatile float *>(
      server_zero_state_00760000 + 0x495df8u);
  return std::fabs(static_cast<double>(x)) < small_motion_006ee6c8;
}

// 00554BB0: ordered strict less-than against 0.1.
std::uint32_t __cdecl car_packet_motion_z_small_00554bb0() {
  const float z = *reinterpret_cast<const volatile float *>(
      server_zero_state_00760000 + 0x495e28u);
  return std::fabs(static_cast<double>(z)) < small_motion_006ee6c8;
}

// 00554BD0 uses |Z| if |X| is less than 1 or unordered; otherwise atan2(|X - Z|, |X|).
std::uint32_t __cdecl car_packet_motion_above_cutoff_00554bd0() {
  const auto *const state = server_zero_state_00760000;
  const double abs_x = std::fabs(static_cast<double>(
      *reinterpret_cast<const volatile float *>(state + 0x495df8u)));
  if (!(abs_x >= track_constant_006e8808)) {
    const double abs_z = std::fabs(static_cast<double>(
        *reinterpret_cast<const volatile float *>(state + 0x495e28u)));
    return abs_z > motion_z_cutoff_006ec050;
  }
  const double x_late = static_cast<double>(
      *reinterpret_cast<const volatile float *>(state + 0x495df8u));
  const double z = static_cast<double>(
      *reinterpret_cast<const volatile float *>(state + 0x495e28u));
  return std::atan2(std::fabs(x_late - z), abs_x) > motion_angle_cutoff_006ee7f8;
}

// 005A1D60 reads the argument homes in order 3, 1, 2, stopping early.
std::uint32_t __cdecl car_packet_control_mode_005a1d60(
    volatile std::uint32_t x_small, volatile std::uint32_t z_small,
    volatile std::uint32_t motion_above_cutoff) {
  if (motion_above_cutoff != 0u)
    return 1u;
  if (x_small == 0u)
    return 0u;
  return z_small != 0u ? 3u : 2u;
}

// 005A1940 sets only AL.
std::uint8_t __cdecl car_packet_enabled_005a1940() { return 1; }

// 005A1950.
std::uint8_t __cdecl car_packet_ratio_005a1950() {
  const auto style = static_cast<std::int32_t>(car_packet_style_00554b70());
  if (style < 2)
    return 0;

  const auto *const config =
      server_zero_state_00760000 + ratio_configuration_offset;
  const auto *const style_field = reinterpret_cast<const volatile float *>(
      config + static_cast<std::uint32_t>(style + 0x66) * 4u);
  const auto *const factor_field =
      reinterpret_cast<const volatile float *>(config + ratio_factor_offset);

  const float clamped = car_packet_clamped_rate_00554a20();
  const float rate =
      (clamped / (*style_field * *factor_field)) * ratio_scale_006f5f10;

  using MotionFn = float(__cdecl *)(std::uint32_t);
  const float motion_1 =
      reinterpret_cast<MotionFn>(&model_frame_motion_00551460)(1u);
  const float motion_0 =
      reinterpret_cast<MotionFn>(&model_frame_motion_00551460)(0u);
  const float half = *reinterpret_cast<const float *>(&session_half_006e944c);
  const float magnitude = std::fabs((motion_0 + motion_1) * half);
  const float percent =
      *reinterpret_cast<const float *>(&session_percent_006e94a4);
  if (!(magnitude > percent))
    return 0;

  const float ratio = rate / magnitude;
  return (ratio > ratio_floor_006f39dc && ratio < ratio_ceiling_006f5f0c) ? 1u
                                                                          : 0u;
}

// 005A18F0. Read the frame before either packet gate.
std::uint32_t __cdecl car_packet_mode_005a18f0() {
  const bool server = in_server_005f83a0();
  const auto index = selected_model_index_0055a610();
  const auto model =
      server ? reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                   index * 0x2214u
             : reinterpret_cast<std::uintptr_t>(
                   model_render_record_00562a80(index));
  auto *const frame = *reinterpret_cast<void *const volatile *>(model + 0x5aeu);
  if (car_packet_enabled_005a1940() == 0 || car_packet_ratio_005a1950() == 0)
    return 2;
  return track_reset_frame_mode_005a1a10(frame);
}
} // namespace nr2003::server
