#pragma once
#include "game_server_configuration.h"
#include "game_server_model_release.h"
#include "game_server_session_transition.h"

namespace nr2003::core {
void __cdecl install_server_model_004f5e70(void*,std::uint8_t*);
void __cdecl mark_server_model_removed_004f7fe0(std::uint8_t*,std::uint32_t);
void __cdecl refresh_server_selection_limits_004f8dc0();
void __cdecl release_active_server_models_004f9930();
void __cdecl clear_server_phase_pending_00509970();
void __cdecl release_server_interfaces_00538c70();
void __cdecl clear_selected_server_model_004018b0();
void __cdecl clear_selected_server_model_0050f1b0();
float __cdecl server_selection_value_0056e1d0();
std::uint32_t __cdecl server_selection_lower_0056e200();
std::uint32_t __cdecl server_selection_upper_0056e230();
std::uint32_t __cdecl server_selection_threshold_0056e260();
std::uint32_t __cdecl server_ready_blocked_0056e290();

// Native profile and activation entry points.
void __cdecl build_server_model_profile_00411a50(void*,void*);
void __cdecl activate_server_model_004f5ab0(void*,std::uint32_t);
// These complete storage extents remain unresolved.
extern std::uint8_t server_local_model_configuration_00bef23b[];
extern std::uint8_t server_selection_value_00c5f41c[];
extern std::uint8_t server_selection_lower_00c5f420[];
extern std::uint8_t server_selection_upper_0074ee98[];
extern std::uint8_t server_selection_threshold_0074ee9c[];
extern std::uint8_t server_ready_blocked_0074eea0[];
}
