#pragma once

#include <cstdint>

namespace nr2003::core {

// Configured Main image values shared with the CRT profiles, not applied task state.
extern volatile std::uint8_t input_automatic_shift_0072c5e8;
extern volatile std::uint8_t input_automatic_clutch_0072c5e9;
extern volatile std::uint8_t low_speed_steering_ratio_enabled_0074c9a0;
extern volatile std::uint8_t braking_help_0072d58e;
extern volatile std::uint8_t traction_help_0072d58f;
extern volatile std::uint8_t racing_line_0072d593;
extern volatile std::uint8_t stability_control_0072d594;
extern volatile std::int32_t configured_steering_assist_00895c7c;

std::uint8_t __cdecl read_automatic_clutch_0043ef50();
void __cdecl set_automatic_clutch_0043ef60(std::uint8_t value);
std::uint8_t __cdecl read_racing_line_00442fb0();
void __cdecl set_racing_line_00442fc0(std::uint8_t value);
std::uint8_t __cdecl read_braking_help_00442ff0();
void __cdecl set_braking_help_00443000(std::uint8_t value);
std::uint8_t __cdecl read_traction_help_00443010();
void __cdecl set_traction_help_00443020(std::uint8_t value);
std::uint8_t __cdecl read_stability_control_00443030();
void __cdecl set_stability_control_00443040(std::uint8_t value);
std::int32_t __cdecl read_steering_assist_00443050();
void __cdecl set_steering_assist_00443060(std::int32_t value);
std::uint32_t __cdecl apply_control_assists_00443180();

}
