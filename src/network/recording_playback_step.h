#pragma once
#include "recording_playback_reset.h"

namespace nr2003::network {
extern std::uint8_t recording_session_00c72160[];
void __cdecl pump_recording_controls_00503c00();
void __cdecl adjust_recorded_time_005aa790(std::int32_t);
void __cdecl update_recorded_model_render_005637e0(void*, std::uint32_t);
}
