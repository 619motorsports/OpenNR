#pragma once
#include "game_server_track_frame.h"

namespace nr2003::network {
extern const std::uint8_t preparation_literal_006f0e78[];
}

namespace nr2003::core {
// The native interpolator returns its unrounded value in ST(0) and preserves EDX.
void __cdecl interpolate_track_controller_005677d1(const void*, std::uint32_t);
std::uint8_t* __cdecl get_track_model_rules_00413e20();
extern std::uint8_t track_model_rules_0076acf8[];
extern const std::uint8_t controller_query_scale_006f4738[];
}
