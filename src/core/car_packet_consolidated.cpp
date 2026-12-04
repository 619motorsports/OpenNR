#include "car_packet_queries.h"
#include "game_server_track_reset_providers.h"
#include "graphics/main_model_render_update.h"

// === src/core/car_packet_query_abi.cpp ===
#pragma runtime_checks("", off)
#include "car_packet_queries.h"
#include "game_server_session_transition.h"
#include "game_server_track_reset_providers.h"
#include "graphics/main_model_render_update.h"
#include "network/session_protected_double.h"
#include "physics/model_damage_totals.h"
#include "physics/track_initialization.h"
#include "random.h"
#include "task_scheduler.h"
#include <cmath>

namespace nr2003::core {
// Main 00554FA0 loads one Float32 and returns its value through x87 ST0.
__declspec(noinline) float __cdecl car_packet_x87_00554fa0() {
  return *reinterpret_cast<const volatile float *>(car_query_float_00bf6360);
}
// Main 005550C0 selects a z cutoff or a motion-angle cutoff.
__declspec(noinline) std::uint32_t __cdecl car_packet_value_005550c0() {
  const double motion_x = static_cast<double>(
      *reinterpret_cast<const volatile float *>(car_query_motion_x_00bf6d88));
  const double abs_x = std::fabs(motion_x);
  const double cutoff =
      *reinterpret_cast<const double *>(nr::physics::track_constant_006e9808);
  const double motion_z = static_cast<double>(
      *reinterpret_cast<const volatile float *>(car_query_motion_z_00bf6db8));
  if (!(abs_x >= cutoff)) {
    // C0 also selects this path for an unordered first comparison.
    const double z_limit =
        *reinterpret_cast<const double *>(random_five_006ed050);
    return std::fabs(motion_z) > z_limit ? 1u : 0u;
  }
  const double angle = std::atan2(std::fabs(motion_x - motion_z), abs_x);
  const double angle_limit =
      *reinterpret_cast<const double *>(car_query_angle_006ef7f8);
  return angle > angle_limit ? 1u : 0u;
}
// Main 005550A0 returns one only for an ordered magnitude below 0.1.
__declspec(noinline) std::uint32_t __cdecl car_packet_convert_005550a0() {
  const double motion_z = static_cast<double>(
      *reinterpret_cast<const volatile float *>(car_query_motion_z_00bf6db8));
  const double tenth =
      *reinterpret_cast<const double *>(car_query_tenth_006ef6c8);
  return std::fabs(motion_z) < tenth ? 1u : 0u;
}
// Main 00555080 returns one only for an ordered magnitude below 0.1.
__declspec(noinline) std::uint32_t __cdecl car_packet_convert_00555080() {
  const double motion_x = static_cast<double>(
      *reinterpret_cast<const volatile float *>(car_query_motion_x_00bf6d88));
  const double tenth =
      *reinterpret_cast<const double *>(car_query_tenth_006ef6c8);
  return std::fabs(motion_x) < tenth ? 1u : 0u;
}
// Main 00554F10 scales the rate and clamps x87 ST0 to [300, 32000].
__declspec(noinline) float __cdecl car_packet_x87_00554f10() {
  const double rate = static_cast<double>(
      *reinterpret_cast<const volatile float *>(car_query_motion_rate_00bf6dc8));
  const double scale = static_cast<double>(
      *reinterpret_cast<const float *>(&car_query_rate_scale_006f5a54));
  const double scaled = rate * scale;
  const float min_rate =
      *reinterpret_cast<const float *>(network::model_render_constant_006ecff8);
  if (scaled < static_cast<double>(min_rate)) {
    return min_rate;
  }
  const float max_rate =
      *reinterpret_cast<const float *>(network::model_render_constant_006f51f4);
  if (scaled > static_cast<double>(max_rate)) {
    return max_rate;
  }
  return static_cast<float>(scaled);
}
// Main 005A1DE0 selects a model frame mode when both checks pass.
__declspec(noinline) std::uint32_t __cdecl car_packet_mode_005a1de0() {
  const bool server_mode = in_server_005f8890();
  const std::int32_t model_index = selected_server_model_0055ab00();
  std::uint8_t *model =
      server_mode ? nr::physics::get_model_record_004f5970(model_index)
                  : server_model_interface_00562f70(
                        static_cast<std::uint32_t>(model_index));
  const std::uint32_t frame_mode =
      *reinterpret_cast<const volatile std::uint32_t *>(model + 0x5AE);
  if (car_packet_enabled_005a1e30() != 0u &&
      static_cast<std::uint8_t>(car_packet_ratio_005a1e40()) != 0u) {
    return track_reset_frame_mode_005a1f00(
        reinterpret_cast<void *>(static_cast<std::uintptr_t>(frame_mode)));
  }
  return 2;
}
// Main 005A1E30, 3 bytes. Return the native AL byte.
__declspec(noinline) std::uint8_t __cdecl car_packet_enabled_005a1e30() {
  return 1;
}
// Main 005A1E40 computes a motion ratio and returns its native AL predicate.
std::uint8_t __cdecl car_packet_ratio_005a1e40() {
  const std::uint32_t mode = car_packet_mode_00555060();
  if (static_cast<std::int32_t>(mode) < 2) {
    return 0;
  }

  auto *configuration =
      reinterpret_cast<network::ProtectedDoubleConfiguration *>(
          network::protected_double_configuration_00c055c0);
  std::uint32_t *rate_field = configuration->field_00557d60(mode + 0x66u);
  std::uint32_t *scale_field = configuration->field_00557d60(0x6Eu);

  const double clamped_rate = static_cast<double>(car_packet_x87_00554f10());
  const double rate_value =
      static_cast<double>(*reinterpret_cast<const float *>(rate_field));
  const double scale_value =
      static_cast<double>(*reinterpret_cast<const float *>(scale_field));
  const double ratio_scale = static_cast<double>(
      *reinterpret_cast<const float *>(&car_query_ratio_scale_006f6f10));
  const float normalized_rate = static_cast<float>(
      (clamped_rate / (rate_value * scale_value)) * ratio_scale);

  const float motion_y = car_packet_motion_00551950(1);
  const float motion_x = car_packet_motion_00551950(0);
  const float half = nr::physics::track_half_006ea44c;
  const float average = static_cast<float>(
      (static_cast<double>(motion_x) + static_cast<double>(motion_y)) *
      static_cast<double>(half));
  const float absolute_average = std::fabs(average);

  const float min_average =
      *reinterpret_cast<const float *>(&menus::audio_percent_scale_006ea4a4);
  if (!(absolute_average > min_average)) {
    return 0;
  }

  const double ratio =
      static_cast<double>(normalized_rate) / static_cast<double>(absolute_average);
  const double min_ratio =
      static_cast<double>(*reinterpret_cast<const float *>(track_reset_literal_006f49dc));
  const double max_ratio =
      static_cast<double>(*reinterpret_cast<const float *>(track_reset_literal_006f6f0c));
  return (ratio > min_ratio && ratio < max_ratio) ? 1u : 0u;
}
// Main 00551950, 43 bytes. Return the selected Float32 sample through ST0.
__declspec(noinline) float __cdecl
car_packet_motion_00551950(std::uint32_t index) {
  switch (index) {
  case 0:
    return *reinterpret_cast<const volatile float *>(
        car_query_motion_x_00bf6d88);
  case 1:
    return *reinterpret_cast<const volatile float *>(
        car_query_motion_y_00bf6da0);
  case 2:
    return *reinterpret_cast<const volatile float *>(
        car_query_motion_z_00bf6db8);
  default:
    return *reinterpret_cast<const volatile float *>(
        car_query_motion_other_00bf6dc0);
  }
}
} // namespace nr2003::core
#pragma runtime_checks("", restore)

// === src/core/car_packet_query_values.cpp ===
namespace nr2003::core {
// Main 00555120,29 bytes. The native function captures the mode once.
std::uint32_t __cdecl car_packet_flag_00555120() {
    const auto mode=*reinterpret_cast<volatile std::uint32_t*>(car_query_flag_mode_00bf6ea0);
    return mode==5 || mode==6 || mode==7;
}
// Main 00555060,six bytes.
std::uint32_t __cdecl car_packet_mode_00555060() {
    return *reinterpret_cast<volatile std::uint32_t*>(car_query_mode_0074c97c);
}
// Main 005A2250,40 bytes. The third pending word has priority.
std::uint32_t __cdecl car_packet_convert_005a2250(std::uint32_t first,std::uint32_t second,std::uint32_t third) {
    if (third) return 1;
    if (!first) return 0;
    return 2u+(second!=0);
}
}

// === src/core/car_packet_query_data.cpp ===
namespace nr2003::network {
// Main 006ECFF8, 4 readonly bytes.
alignas(4) const std::uint8_t model_render_constant_006ecff8[4]={0x00,0x00,0x96,0x43};
// Main 006F51F4, 4 readonly bytes.
alignas(4) const std::uint8_t model_render_constant_006f51f4[4]={0x00,0x00,0xfa,0x46};
}
namespace nr2003::core {
// Main 006EF6C8, 8 readonly bytes.
alignas(8) const std::uint32_t car_query_tenth_006ef6c8[2]={0x9999999au,0x3fb99999u};
// Main 006EF7F8, 8 readonly bytes.
alignas(8) const std::uint32_t car_query_angle_006ef7f8[2]={0x66666666u,0x3fd66666u};
// Main 006F5A54, 4 readonly bytes.
alignas(4) const std::uint32_t car_query_rate_scale_006f5a54={0x4118c9ebu};
// Main 006F6F10, 4 readonly bytes.
alignas(4) const std::uint32_t car_query_ratio_scale_006f6f10={0x3dd67344u};
// Main 006F49DC, 4 readonly bytes.
alignas(4) const std::uint8_t track_reset_literal_006f49dc[4]={0x9a,0x99,0x59,0x3f};
// Main 006F6F0C, 4 readonly bytes.
alignas(4) const std::uint8_t track_reset_literal_006f6f0c[4]={0x8f,0xc2,0x95,0x3f};
}
