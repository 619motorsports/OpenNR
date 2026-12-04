#pragma once

#include <cstdint>

namespace nr2003::network {

extern std::uint32_t replay_driving_view_0072de1c;
extern volatile std::uint8_t show_gear_and_speed_0072de20;
extern volatile std::uint8_t show_external_gauges_0072de21;
extern volatile std::uint8_t show_cockpit_in_mirror_0072de22;

std::uint32_t __cdecl replay_driving_view_00411520();
std::uint32_t __cdecl replay_driving_view_00445710();
void __cdecl set_replay_driving_view_00445720(std::int32_t view);
std::uint8_t __cdecl show_gear_and_speed_00445760();
void __cdecl set_show_gear_and_speed_00445770(std::uint8_t value);
std::uint8_t __cdecl show_external_gauges_00445780();
void __cdecl set_show_external_gauges_00445790(std::uint8_t value);
std::uint8_t __cdecl show_cockpit_in_mirror_004457a0();
void __cdecl set_show_cockpit_in_mirror_004457b0(std::uint8_t value);

}

namespace nr2003::server {

extern volatile std::uint32_t replay_driving_view_0072ce1c;
extern volatile std::uint8_t show_gear_and_speed_0072ce20;
extern volatile std::uint8_t show_external_gauges_0072ce21;
extern volatile std::uint8_t show_cockpit_in_mirror_0072ce22;

std::uint32_t __cdecl replay_driving_view_00411520();
std::uint32_t __cdecl replay_driving_view_00445710();
void __cdecl set_replay_driving_view_00445720(std::int32_t view);
std::uint8_t __cdecl show_gear_and_speed_00445760();
void __cdecl set_show_gear_and_speed_00445770(std::uint8_t value);
std::uint8_t __cdecl show_external_gauges_00445780();
void __cdecl set_show_external_gauges_00445790(std::uint8_t value);
std::uint8_t __cdecl show_cockpit_in_mirror_004457a0();
void __cdecl set_show_cockpit_in_mirror_004457b0(std::uint8_t value);

}
