#pragma once

#include "game_server_track_reactions.h"
#include "game_server_model_prepare.h"
#include "platform_input.h"
#include "../physics/track_initialization.h"
#include "../physics/track_edges.h"

namespace nr2003::core {
double __cdecl track_segment_radius_00516f1a(std::uint32_t);
std::uint8_t __cdecl track_model_special_00535490(void*);
struct TrackSessionRules { std::int32_t __thiscall mode_00417fc0(); };
TrackSessionRules* __cdecl track_session_rules_00415210();
extern std::uint8_t track_session_rules_0076b230[];
extern const std::uint8_t track_pair_blend_upper_006f51a4[];
extern const std::uint8_t track_pair_blend_scale_006f51a0[];
extern const std::uint8_t track_pair_braking_scale_006e9828[];
extern const std::uint8_t track_pair_braking_base_006e9820[];
extern const std::uint8_t track_curve_overlap_scale_006f49b0[];
extern const std::uint8_t track_curve_brake_scale_006f519c[];
extern const std::uint8_t track_curve_limit_bias_006f5198[];
extern const std::uint8_t track_curve_limit_scale_006f5194[];
extern const std::uint8_t track_curve_power_limit_006f5190[];
extern const std::uint8_t track_curve_power_scale_006f518c[];
extern const std::uint8_t track_curve_power_bias_006f5188[];
extern const std::uint8_t track_curve_power_exponent_006ed078[];
extern const std::uint8_t track_curve_negative_limit_006ea498[];
}
