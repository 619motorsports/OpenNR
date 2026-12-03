#include "main_player_control_flags.h"

#include "graphics/ogl_configuration_filter.h"
#include "task_update_drain.h"

namespace nr2003::core {

volatile std::uint8_t input_automatic_shift_0072c5e8 = 1;
volatile std::uint8_t input_automatic_clutch_0072c5e9 = 1;
volatile std::uint8_t low_speed_steering_ratio_enabled_0074c9a0 = 1;

std::uint8_t __cdecl read_automatic_clutch_0043ef50() {
  return input_automatic_clutch_0072c5e9;
}

void __cdecl set_automatic_clutch_0043ef60(std::uint8_t value) {
  input_automatic_clutch_0072c5e9 = value;
}

std::uint8_t __cdecl read_racing_line_00442fb0() {
  return racing_line_0072d593;
}

void __cdecl set_racing_line_00442fc0(std::uint8_t value) {
  racing_line_0072d593 = value;
}

std::uint8_t __cdecl read_braking_help_00442ff0() {
  return braking_help_0072d58e;
}

void __cdecl set_braking_help_00443000(std::uint8_t value) {
  braking_help_0072d58e = value;
}

std::uint8_t __cdecl read_traction_help_00443010() {
  return traction_help_0072d58f;
}

void __cdecl set_traction_help_00443020(std::uint8_t value) {
  traction_help_0072d58f = value;
}

std::uint8_t __cdecl read_stability_control_00443030() {
  return stability_control_0072d594;
}

void __cdecl set_stability_control_00443040(std::uint8_t value) {
  stability_control_0072d594 = value;
}

std::int32_t __cdecl read_steering_assist_00443050() {
  return configured_steering_assist_00895c7c;
}

void __cdecl set_steering_assist_00443060(std::int32_t value) {
  configured_steering_assist_00895c7c = value;
}

// Main 00443180..004431DE leaves the draw-settings call's EAX intact.
std::uint32_t __cdecl apply_control_assists_00443180() {
  publish_traction_help_00571070(read_traction_help_00443010());
  publish_braking_help_00571040(read_braking_help_00442ff0());
  publish_stability_control_005710a0(read_stability_control_00443030());
  publish_steering_assist_005710d0(read_steering_assist_00443050());

  std::uint32_t draw_settings[7];
  const volatile auto *source = menus::get_renderer_draw_settings_005d44c0();
  for (auto &setting : draw_settings)
    setting = *source++;
  reinterpret_cast<unsigned char *>(draw_settings)[3] =
      read_racing_line_00442fb0();
  return menus::apply_renderer_draw_settings_005d44a0(draw_settings);
}

} // namespace nr2003::core
