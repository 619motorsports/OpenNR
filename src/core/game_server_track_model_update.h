#pragma once
#include "game_server_track_geometry.h"

namespace nr2003::core {
std::uint32_t __cdecl track_pair_far_0052a360(void*, void*);
std::uint32_t __cdecl track_pair_speed_far_0052a3a0(void*, void*);
std::uint8_t __cdecl track_pair_notify_0052abc0(void*, void*);
std::uint8_t __cdecl track_model_notify_enabled_0052ab90(void*);
std::uint8_t __cdecl track_pair_notify_gate_0052a860(void*, void*);
std::uint8_t __cdecl track_pair_lateral_gate_0052a6e0(void*, void*);
void __cdecl clear_track_response_00533820(void*);
void __cdecl prepare_track_response_00533830(void*);
void __cdecl apply_track_response_00534050(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
double __cdecl track_response_limit_00534640();
double __cdecl track_response_value_00534650();
void __cdecl track_response_pair_00534660(void*, void*);
extern const std::uint8_t track_neighbor_distance_006f514c[];
extern const std::uint8_t track_neighbor_speed_scale_006f5150[];
extern const std::uint8_t controller_step_constant_006ed000[];
extern const std::uint8_t track_neighbor_lateral_006f5184[];
extern std::uint8_t track_response_limit_00bdaf5c[];
extern std::uint8_t track_response_value_00bdaf58[];
extern std::uint8_t track_response_first_00bdaa4c[];
extern std::uint8_t track_response_second_00bdaa40[];
extern std::uint8_t track_child_dispatch_0074bdec[];
}
