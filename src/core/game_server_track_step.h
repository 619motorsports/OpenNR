#pragma once
#include "game_server_track_state.h"
#include "game_server_track_initialize.h"
#include "game_server_track_updates.h"
#include "game_server_phase_service.h"
#include "platform_input.h"
#include "crt_pow.h"
#include "../physics/coefficient_table.h"
#include "../physics/track_fields.h"
#include "../physics/track_links.h"
#include "../physics/track_surface_population.h"
#include "../physics/damage_condition_input.h"
#include "../graphics/main_model_render_update.h"
#include "../menus/audio_root.h"

namespace nr2003::core {
struct TrackControllerTime { double __thiscall gap_0051c0b0(std::uint32_t, std::uint32_t); };
// Raw words retain the native calling interfaces.
struct TrackStepProtected { double __thiscall replace_0040bde0(const void*); };
struct TrackStepDamage {
    void __thiscall set_ratio_0054b5a0(std::uint32_t);
    void __thiscall set_flag_0054b610(std::uint32_t);
};
void __cdecl write_selected_controller_feedback_00551e10(std::uint32_t, std::uint32_t);
extern const std::uint8_t controller_step_constant_006e9830[];
extern const std::uint8_t controller_step_constant_006ea504[];
extern const std::uint8_t controller_step_constant_006ea698[];
extern const std::uint8_t controller_step_constant_006ec744[];
extern const std::uint8_t controller_step_constant_006ecfe8[];
extern const std::uint8_t controller_step_constant_006ed000[];
extern const std::uint8_t controller_step_constant_006ee390[];
extern const std::uint8_t controller_step_constant_006ee4c4[];
extern const std::uint8_t controller_step_constant_006ee598[];
extern const std::uint8_t controller_step_constant_006ee5a4[];
extern const std::uint8_t controller_step_constant_006ef640[];
extern const std::uint8_t controller_step_constant_006ef720[];
extern const std::uint8_t controller_step_constant_006efac4[];
extern const std::uint8_t controller_step_constant_006efb28[];
extern const std::uint8_t controller_step_constant_006f053c[];
extern const std::uint8_t controller_step_constant_006f21d4[];
extern const std::uint8_t controller_step_constant_006f4714[];
extern const std::uint8_t controller_step_constant_006f4768[];
extern const std::uint8_t controller_step_constant_006f476c[];
extern const std::uint8_t controller_step_constant_006f4770[];
extern const std::uint8_t controller_step_constant_006f4778[];
extern const std::uint8_t controller_step_constant_006f477c[];
extern const std::uint8_t controller_step_constant_006f4780[];
extern const std::uint8_t controller_step_constant_006f4788[];
extern const std::uint8_t controller_step_constant_006f478c[];
extern const std::uint8_t controller_step_constant_006f4790[];
extern const std::uint8_t controller_step_constant_006f4794[];
extern const std::uint8_t controller_step_constant_006f4798[];
extern const std::uint8_t controller_step_constant_006f479c[];
extern const std::uint8_t controller_step_constant_006f47a0[];
extern const std::uint8_t controller_step_constant_006f47a4[];
extern const std::uint8_t controller_step_constant_006f47a8[];
extern const std::uint8_t controller_step_constant_006f47ac[];
extern const std::uint8_t controller_step_constant_006f47b0[];
extern const std::uint8_t controller_step_constant_006f47b4[];
extern const std::uint8_t controller_step_constant_006f47b8[];
extern const std::uint8_t controller_step_constant_006f47bc[];
extern const std::uint8_t controller_step_constant_006f47c0[];
extern const std::uint8_t controller_step_constant_006f47c8[];
extern const std::uint8_t controller_step_constant_006f47d0[];
}
