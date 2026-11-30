#pragma once
#include "../menus/audio_buffer_layout.h"
#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "game_server_model_damage_adjust.h"
#include "game_server_model_updates.h"
#include "game_server_session_transition.h"
#include "game_server_track_reset.h"
#include "game_server_track_step.h"
#include "task_clock_math.h"

namespace nr2003::core {
std::uint32_t *__fastcall
allocate_background_double_cell_0040c090(network::ProtectedPool *);
void __cdecl queue_controller_damage_00549be0(std::uint32_t);
extern const float controller_damage_scale_006ee5c8;
// Native views. Complete allocation bounds remain unknown.
extern std::uint8_t controller_damage_models_00bef710[];
} // namespace nr2003::core

namespace nr2003::server {
std::uint8_t *__cdecl selected_double_controller_00519b10();
void __fastcall refresh_auxiliary_samples_00520b10(void *);
long double __fastcall sum_switch_value_loss_00520ac0(const void *);
long double __fastcall current_total_00520c50(const void *);
} // namespace nr2003::server
