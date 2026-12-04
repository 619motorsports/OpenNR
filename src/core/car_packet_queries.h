#pragma once
#include "embedded_car_interface.h"

namespace nr2003::core {
std::uint32_t __cdecl car_packet_mode_00555060();
std::uint8_t __cdecl car_packet_enabled_005a1e30();
std::uint8_t __cdecl car_packet_ratio_005a1e40();
// The native selector returns the selected Float32 sample in ST0.
float __cdecl car_packet_motion_00551950(std::uint32_t);

// Native input views; no surrounding storage owner is supplied.
extern std::uint8_t car_query_flag_mode_00bf6ea0[];
extern std::uint8_t car_query_float_00bf6360[];
extern std::uint8_t car_query_mode_0074c97c[];
extern std::uint8_t car_query_motion_x_00bf6d88[];
extern std::uint8_t car_query_motion_y_00bf6da0[];
extern std::uint8_t car_query_motion_z_00bf6db8[];
extern std::uint8_t car_query_motion_other_00bf6dc0[];
extern std::uint8_t car_query_motion_rate_00bf6dc8[];

extern const std::uint32_t car_query_tenth_006ef6c8[2];
extern const std::uint32_t car_query_angle_006ef7f8[2];
extern const std::uint32_t car_query_rate_scale_006f5a54;
extern const std::uint32_t car_query_ratio_scale_006f6f10;
}
