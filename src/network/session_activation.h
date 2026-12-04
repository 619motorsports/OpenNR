#pragma once
#include "transport_client.h"
#include "core/game_background.h"
#include "core/game_server.h"

namespace nr2003::network {

// Native address views. No complete storage owner is known here.
extern std::uint8_t client_config_00c06840[];
extern std::uint8_t client_transition_view_00c06d3e[];
extern std::uint8_t client_model_records_00c72730[];
extern std::uint8_t client_view_first_flag_00c74dd0[];
extern std::uint8_t client_view_second_flag_00c74e00[];
extern std::uint8_t client_model_view_00c125ca[];
extern std::uint8_t client_remote_model_view_00e0c7d2[];
extern std::uint8_t client_auxiliary_view_00c087a8[];
extern float client_task_step_00c087a0;
extern float client_task_rate_00c087a4;
extern std::uint32_t client_view_revision_00f78618;
extern std::uint32_t client_pending_revision_00f78170;
extern std::uint8_t scene_free_cell_00e7d0b0[];
extern std::uint8_t scene_free_head_00e7b688[];

void __cdecl copy_client_config_0055aad0(const void*);
void __cdecl reset_client_view_00574000();
void __cdecl initialize_client_models_00563100();
void reset_client_model_clock();
void __cdecl initialize_remote_client_models_005aa340();
void __cdecl reset_client_transitions_0055ac30();
void __cdecl initialize_scene_free_cell_005ae3c0();
void __cdecl activate_client_session_005badb0(void*);

}

namespace nr2003::core {
extern std::int32_t game_background_phase_value_00c067d0;
extern std::int32_t game_background_request_00c067d4;
extern std::uint32_t game_view_mode_00f9cd74;
extern std::uint32_t game_view_deadline_00f99a7c;
extern std::uint32_t game_view_interrupt_007566f4;
extern std::uint8_t game_view_pending_00f9cd7d;
std::int32_t __cdecl set_game_background_request_0055a5b0(std::int32_t);
std::int32_t __cdecl game_background_request_0055a5c0();
void __cdecl begin_game_view_phase_00624730();
void __cdecl end_game_view_phase_00624750();
}
