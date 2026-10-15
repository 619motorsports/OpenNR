#pragma once
#include "game_server_phases.h"
#include "../network/session_transfer_submit.h"
#include "../network/session_transfer_match.h"

namespace nr2003::core {
std::uint32_t __cdecl game_server_mode_00544bb0();
std::uint32_t __cdecl game_server_sequence_00544be0();
void __cdecl send_server_status_00544eb0(std::uint8_t*);
void __cdecl send_server_model_status_005451f0(std::uint8_t*);
std::uint8_t __cdecl send_server_pending_packet_00545290(std::uint8_t*);
std::uint8_t __cdecl send_server_model_packet_00545310(std::uint8_t*);
void __cdecl update_server_view_transfer_00545470(std::uint8_t*);
void __cdecl clear_server_pending_packet_00546530(std::uint8_t*);

std::uint32_t __cdecl game_server_session_mode_005099a0();
std::int32_t __cdecl game_server_model_mode_00509b60(std::int32_t);
bool __cdecl server_view_transfer_pending_00625e40(std::int32_t);
std::uint8_t __cdecl read_server_view_transfer_00625f70(void**, std::int32_t*, std::uint8_t*, std::int32_t);
bool __cdecl finish_server_view_transfer_00625ff0(std::int32_t);
std::int32_t __cdecl server_error_code_0061cdf0(std::int32_t);
bool __cdecl server_model_ready_004fa3c0(std::uint8_t*);
std::uint32_t __cdecl report_server_model_004f9e70(std::uint8_t*, std::uint32_t, std::uint32_t, const char*);
void __cdecl update_server_model_race_005b1120(std::uint8_t*);
extern std::uint8_t game_server_packet_value_00be1010[];

template<class T> T volatile& server_record_field(std::uint32_t index, std::int32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)
        + index * 1004u + static_cast<std::uint32_t>(offset));
}
template<class T> T volatile& server_packet_field(std::uint8_t* packet, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(packet + offset);
}
}
