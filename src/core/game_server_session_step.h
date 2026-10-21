#pragma once
#include "game_server_session_transition.h"
#include "../physics/model_initialize.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"
#include "../network/socket_service.h"

namespace nr2003::core {
std::uint32_t __cdecl server_model_selected_0055ab10(std::uint32_t);
void* __cdecl server_background_interface_00538b20();
std::uint32_t __cdecl server_simulation_tick_00546840();
std::uint32_t __cdecl prepare_session_model_type_00433610(std::uint32_t);
void __cdecl activate_session_model_00434780(std::uint32_t, std::uint8_t);
struct ServerStepInterface {
    void __thiscall clear_model_flag_0053b530(std::uint32_t);
    std::uint32_t __thiscall mark_model_0053b550(std::uint32_t);
    void __thiscall set_model_flag_0053b560(std::uint32_t, std::uint8_t);
};
struct ServerStepAuxiliary {
    std::uint8_t __thiscall query_state_005a13f0(std::uint8_t**);
    void __thiscall advance_005a0b60(std::uint32_t, std::uint32_t);
};
struct ServerStepEngine { void __thiscall advance_005a4cc0(std::uint32_t, double, void*); };
struct ServerStepModel {
    void __thiscall prepare_0051bfe0();
    void __thiscall advance_005a1910();
};
void __cdecl prepare_session_models_004facc0();
void __cdecl link_session_model_004f5fa0(void*);
void __cdecl update_session_model_packets_005490f0();
void __cdecl write_session_model_packet_0054b0d0(void*, void*, std::uint32_t);
void __cdecl update_session_track_0050f010();
void* __cdecl load_session_model_types_00433660();
// These actual providers and complete storage extents remain unresolved.
std::uint32_t __cdecl copy_selected_session_model_00432d90(std::uint32_t, std::uint32_t, std::uint32_t, void*);
void* __cdecl create_session_model_00433d80(std::uint32_t, std::uint32_t, std::uint32_t, void*, void*);
void __cdecl visit_session_models_005b2190(unsigned char* (__cdecl*)(int), bool (__cdecl*)(void**));
extern std::uint8_t server_active_model_head_00acca24[];
extern std::uint8_t server_active_model_count_00acca28[];
extern std::uint8_t server_model_objects_00883500[];
extern std::uint8_t server_model_states_008903c8[];
extern std::uint8_t server_model_types_00890490[];
extern std::uint8_t server_selected_auxiliary_00c087a8[];
extern std::uint8_t server_background_interface_00be0e40[];
extern std::uint8_t server_background_pending_00bf6e04[];
extern std::uint8_t server_step_selected_00b8fac5[];
}
