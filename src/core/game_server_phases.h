#pragma once
#include "game_server.h"
#include "../network/session_transfer_queries.h"

namespace nr2003::core {
void __cdecl visit_server_phase_one_00545710(std::uint8_t*);
void __cdecl visit_server_phase_two_00545cd0(std::uint8_t*);
void __cdecl visit_server_phase_two_tail_00545e60(std::uint8_t*);
void __cdecl visit_server_phase_three_00546650(std::uint8_t*);
void __cdecl visit_server_phase_three_tail_00546690(std::uint8_t*);
void __cdecl disconnect_game_server_model_00544d80(std::uint8_t*);
void __cdecl update_server_transfer_005a7210(std::uint8_t*);
std::int32_t __cdecl game_server_record_state_00544d20(std::uint8_t*);
std::uint32_t __cdecl game_server_session_index_00509990();
std::uint32_t __cdecl game_server_session_count_005099d0();

void __cdecl update_server_phase_service_005a85c0();
void __cdecl update_server_phase_one_context_005455d0(std::uint8_t*);
void __cdecl update_server_phase_two_tail_00545d20(std::uint8_t*);
void __cdecl prepare_server_phase_three_packet_00545090(std::uint8_t*);
void __cdecl prepare_server_phase_messages_005463b0();
void __cdecl update_server_race_phase_00509a70();
bool __cdecl server_race_phase_complete_00546170();
void __cdecl update_server_phase_two_context_005458a0(std::uint8_t*);
void __cdecl advance_server_session_00509890();
void __cdecl select_server_session_00509630(std::uint32_t);
void __cdecl update_server_phase_two_005462b0();
std::uint32_t __cdecl accept_server_transfer_005a7290(std::uint8_t*, std::uint32_t, std::uint32_t);

// Keep native provider interfaces and unowned storage views.
void __cdecl update_server_model_context_004fa490(std::uint8_t*);
void __cdecl release_server_model_004f8c80(std::uintptr_t, std::uint32_t);
void __cdecl dispatch_server_transfer_005a74f0(std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t);
extern std::uint8_t game_server_packet_count_00bebca8[];
extern std::uint8_t game_server_session_index_00bebde9[];
extern std::uint8_t game_server_session_count_00bebd9f[];
}

namespace nr2003::server {
std::uint32_t __cdecl current_session_index_005094a0();
}
