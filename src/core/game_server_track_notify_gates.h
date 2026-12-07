#pragma once
#include "game_server_track_model_update.h"
#include "../physics/track_surface_population.h"

namespace nr2003::core {
struct TrackNotifyModel { double __thiscall limit_00401a00(); };
std::uint32_t __cdecl track_model_notify_default_0052ab30(void*);
extern std::uint8_t track_notify_rows_00749378[];
extern const std::uint8_t track_notify_time_006f5174[];
extern const std::uint8_t track_notify_speed_bias_006f49e4[];
extern const std::uint8_t track_notify_speed_limit_006f49d8[];
extern const std::uint8_t track_child_forward_scale_006f410c[];
}
