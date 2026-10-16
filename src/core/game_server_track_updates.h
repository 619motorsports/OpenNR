#pragma once
#include "game_server_session_step.h"
#include "task_scheduler.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_surface_population.h"
#include "../physics/track_fields.h"
#include "../physics/track_initialization.h"
#include "../menus/audio_root.h"

namespace nr2003::core {
void __cdecl update_session_input_005af840();
void __cdecl session_track_noop_0050f4f0();
struct SessionTrackTimer { void __thiscall dispatch_0050f500(); };
struct SessionTrackFinishChild {
    void __thiscall finish_00530110(void*);
    void __thiscall update_00530ca0(void*);
    void __thiscall dispatch_00533540(void*);
    void __thiscall rank_00533560(void*);
    void __thiscall deposit_response_00533ea0(void*, std::uint32_t, std::uint32_t);
};
struct SessionTrackModel {
    std::uint32_t __thiscall needs_update_0052be50(std::uint32_t);
    std::uint8_t __thiscall needs_controller_update_00509230(void*, std::uint32_t);
    void __thiscall prepare_00529c70(void*);
    void __thiscall update_0052b930();
    void __thiscall finish_0052b520();
    void __thiscall refresh_primary_0052bf80(void*);
    void __thiscall refresh_secondary_0052c010(void*);
    void __thiscall notify_neighbors_0052b420();
    std::uint8_t __thiscall accept_neighbor_0052bee0(void*);
};
void __cdecl reset_track_controllers_004018d0();
void __cdecl release_track_pending_0050d710();
void __cdecl set_track_target_0045ae20(std::uint32_t);
std::int32_t __cdecl track_target_count_0045ae70();
void __cdecl set_track_target_count_0045aec0(std::uint32_t);
std::uint8_t* __cdecl background_configuration_0055a680();
std::uint32_t __cdecl configuration_track_index_005954d0(void*);
void __cdecl write_track_target_0045ad40(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t __cdecl read_track_target_count_0045ad70(std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl write_track_target_count_0045ada0(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl release_track_slot_0050d780(std::uint32_t);
void __cdecl release_track_object_00583aa0(void*);
void __cdecl poll_session_input_005af890();
std::uint32_t __cdecl session_input_active_0057af40(std::uint32_t);
void __cdecl reset_session_input_005aee00();
void __cdecl clear_session_input_005af0d0(const char*);

// These native providers and complete storage extents remain unresolved.
void __cdecl update_track_models_0052c640();
extern std::uint8_t track_input_mode_00751fe0[];
extern std::uint8_t track_input_callbacks_00751ea0[];
extern std::uint8_t track_timer_tick_00b93298[];
extern std::uint8_t track_timer_root_00b9300c[];
extern std::uint8_t track_initial_timer_00b93038[];
extern std::uint8_t track_secondary_timer_00b8fbe0[];
extern std::uint8_t track_timer_initialized_00b9329c[];
extern std::uint8_t track_initial_rate_0074ae10[];
extern std::uint8_t track_target_first_00748520[];
extern std::uint8_t track_target_second_0074851c[];
extern std::uint8_t track_target_mode_00bdaa28[];
extern std::uint8_t track_target_field_00bdaa2c[];
extern std::uint8_t track_target_count_00bdaa38[];
extern std::uint8_t track_target_pending_00bd79b8[];
extern std::uint8_t track_step_0074b218[];
extern std::uint8_t track_gain_0074b200[];
extern std::uint8_t track_values_00bd7a20[];
extern std::uint8_t track_reference_00b8fa5c[];
extern std::uint8_t track_upper_limit_006f41a0[];
extern std::uint8_t track_lower_limit_006e981c[];
extern std::uint8_t track_pending_slots_00b8f20c[];
extern std::uint8_t track_pending_first_00b8faf4[];
extern std::uint8_t track_pending_second_00b8faf8[];
extern std::uint8_t track_pending_third_00b8fafc[];
extern std::uint8_t track_selected_model_00760b38[];
extern std::uint8_t track_default_controller_00b8f1a4[];
extern std::uint8_t track_selected_controller_00760fc0[];
extern std::uint8_t track_race_controller_00761010[];
extern std::uint8_t track_mode_five_controller_00760fec[];
extern std::uint8_t track_mode_four_controller_00760ff4[];
}
