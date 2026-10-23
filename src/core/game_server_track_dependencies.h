#pragma once
#include "game_server_track_step.h"
#include "game_server_session_transition.h"
#include "game_server_model_updates.h"
#include "game_server_model_damage_adjust.h"
#include "game_server_track_reset.h"
#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "task_clock_math.h"
#include "../menus/audio_buffer_layout.h"

namespace nr2003::core {
std::uint32_t* __fastcall allocate_background_double_cell_0040c090(network::ProtectedPool*);
void __cdecl queue_controller_damage_00549be0(std::uint32_t);
// Native views. Complete allocation bounds remain unknown.
extern std::uint8_t controller_damage_models_00bef710[];
extern const std::uint8_t controller_damage_scale_006ee5c8[];
extern const std::uint8_t controller_feedback_limit_006f59d4[];
}
