#pragma once
#include "game_server_track_controller.h"
#include "game_server_session_step.h"
#include "game_background.h"
#include "random.h"
#include "task_scheduler.h"
#include "../network/record_controller_finish.h"
#include "../network/recording_result_state.h"
#include "../network/session_protected_double.h"

namespace nr2003::core {
struct TrackControllerState {
    void __thiscall advance_flags_0051a9c0();
    void __thiscall scale_0051be00(std::uint32_t);
    void __thiscall snapshot_time_0051be20(std::uint32_t);
    void __thiscall update_background_lap_0051bf10();
};
extern const std::uint8_t controller_random_span_006ea4e8[];
extern const std::uint8_t controller_smoothing_old_006ea670[];
extern const std::uint8_t controller_smoothing_new_006ea674[];
extern const std::uint8_t controller_scale_numerator_006f4784[];
extern const std::uint8_t controller_scale_origin_006f47d8[];
}
