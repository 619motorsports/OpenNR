#pragma once
#include "game_server_track_updates.h"
#include "../physics/pit_lane_query.h"
#include "../physics/coefficient_table.h"

namespace nr2003::core {
struct TrackPitSelection {
    std::uint8_t __thiscall flag_004fffa0();
    double __thiscall speed_004fff80();
};
// Numerical providers return their original live value in ST0.
std::uint8_t __cdecl track_pair_gate_0052a960(void*, void*);
void __cdecl track_pair_response_0052ac80(void*, void*, std::uint32_t);
double __cdecl track_pair_limit_0052b120(void*, void*, std::uint32_t);
void __cdecl track_pair_mode_limit_0052b290(void*, void*, std::uint32_t);
void __cdecl track_pair_scaled_response_0052b3d0(void*, void*, std::uint32_t);
double __cdecl track_pair_curve_0052acd0(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
double __cdecl track_pair_distance_0052b070(void*, void*);
double __cdecl track_pair_braking_00401b10(void*, void*, std::uint32_t);
void __cdecl track_pair_wrap_00516d3a(std::uint32_t, std::uint32_t);
void __cdecl track_pair_forward_wrap_00516daa(std::uint32_t, std::uint32_t);
void __cdecl track_position_wrap_0051700a(std::uint32_t);
struct TrackPairDefault {
    double __thiscall limit_00527560(void*, std::uint32_t);
    double __thiscall scale_00527970(void*);
};
extern std::uint8_t track_pair_default_00bd7954[];

// These offsets select the live float values that track profiles update.
constexpr unsigned track_profile_value_offset(unsigned index) {
    return index * sizeof(nr::physics::CoefficientRecord) + offsetof(nr::physics::CoefficientRecord, value);
}

enum : unsigned {
    pace_speed_limit_offset = track_profile_value_offset(64),   // 0074B080
    ai_pacing_distance_offset = track_profile_value_offset(84), // 0074B260
    ai_drafting_distance_offset = track_profile_value_offset(86), // 0074B290
    ai_panic_decel_offset = track_profile_value_offset(87),     // 0074B2A8
    ai_dlat_pad_offset = track_profile_value_offset(89),        // 0074B2D8
    ai_offset_long_lookahead_offset = track_profile_value_offset(91), // 0074B308
    ai_offset_lat_lookahead_offset = track_profile_value_offset(92),  // 0074B320
};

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
