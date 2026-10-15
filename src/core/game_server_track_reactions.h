#pragma once
#include "game_server_track_updates.h"
#include "../physics/pit_lane_query.h"

namespace nr2003::core {
struct TrackPitSelection {
    std::uint8_t __thiscall flag_004fffa0();
    void __thiscall speed_004fff80();
};
// Numerical providers return their original live value in ST0.
std::uint8_t __cdecl track_pair_gate_0052a960(void*, void*);
void __cdecl track_pair_response_0052ac80(void*, void*, std::uint32_t);
void __cdecl track_pair_limit_0052b120(void*, void*, std::uint32_t);
void __cdecl track_pair_mode_limit_0052b290(void*, void*, std::uint32_t);
void __cdecl track_pair_scaled_response_0052b3d0(void*, void*, std::uint32_t);
void __cdecl track_pair_curve_0052acd0(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl track_pair_distance_0052b070(void*, void*);
void __cdecl track_pair_braking_00401b10(void*, void*, std::uint32_t);
void __cdecl track_pair_wrap_00516d3a(std::uint32_t, std::uint32_t);
void __cdecl track_pair_forward_wrap_00516daa(std::uint32_t, std::uint32_t);
void __cdecl track_position_wrap_0051700a(std::uint32_t);
struct TrackPairDefault {
    void __thiscall limit_00527560(void*, std::uint32_t);
    void __thiscall scale_00527970(void*);
};
extern std::uint8_t track_pair_default_00bd7954[];
extern std::uint8_t track_pair_time_0074b080[];
extern std::uint8_t track_cache_speed_0074b308[];
extern std::uint8_t track_cache_lateral_0074b320[];
extern std::uint8_t track_cache_wrap_00bd79d0[];
extern const std::uint8_t track_pair_scale_006e9810[];
extern const std::uint8_t track_pair_three_006ea448[];
extern const std::uint8_t track_pair_two_006ea450[];
extern const std::uint8_t track_pair_rate_006ea500[];
extern const std::uint8_t track_pair_cap_006ea49c[];
extern const std::uint8_t track_pair_small_006e9814[];
extern const std::uint8_t track_pair_grip_006f4164[];
extern const std::uint8_t track_pair_gate_scale_006f5168[];
extern const std::uint8_t track_pair_gate_speed_006f516c[];
extern const std::uint8_t track_pair_gate_time_006f5178[];
extern const std::uint8_t track_pair_gate_positive_006f517c[];
extern const std::uint8_t track_pair_gate_negative_006f5180[];
extern const std::uint8_t track_pair_limit_floor_006f51a8[];
extern const std::uint8_t track_pair_limit_scale_006f51ac[];
extern const std::uint8_t track_pair_limit_upper_006f51b0[];
extern const std::uint8_t track_pair_limit_lower_006f51b4[];
extern const std::uint8_t track_pair_mode_scale_006f51b8[];
extern const std::uint8_t track_pair_mode_bias_006f51bc[];
extern const std::uint8_t track_pair_mode_cap_006f51c0[];
extern const std::uint8_t track_pair_mode_offset_006f51c4[];
extern const std::uint8_t track_pair_mode_base_006ee370[];
}
