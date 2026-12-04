#pragma once
#include "game_server_session_step.h"
#include "../physics/model_damage_input.h"
#include "../physics/damage_condition_input.h"
#include "../network/socket_startup.h"

namespace nr2003::core {
struct ServerBankModel { void __thiscall refresh_00577cb0(); };
std::uintptr_t __fastcall activate_bank_model_00578ec0(void*, void*, std::uint32_t);
extern const std::uint32_t server_damage_event_limit_006f5838;
extern const float server_model_prepare_limit_006f3e7c;
// These native providers and complete storage extents remain unresolved.
std::uint8_t __cdecl update_session_damage_00549290(std::uint32_t, void*, void*, std::uint32_t*, std::uint8_t*);
extern std::uint8_t server_model_prepare_cursor_00b6e948[];
extern std::uint8_t server_model_prepare_delay_00b6e94c[];
extern std::uint8_t server_model_link_mode_00bebd9e[];
extern std::uint8_t server_damage_events_00bf39f0[];
extern std::uint8_t server_damage_free_00bf09c0[];
extern std::uint8_t server_damage_event_count_00bf39e8[];
extern std::uint8_t server_damage_event_cursor_00bf39ec[];
extern std::uint8_t server_damage_event_slots_00bf0940[];
}

namespace nr2003::server {
struct ServerBankModel { void __thiscall refresh_005777c0(); };
void __cdecl write_session_model_packet_0054abe0(void*, void*, std::uint32_t);
}
