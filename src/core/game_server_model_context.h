#pragma once
#include "game_server_phases.h"

namespace nr2003::core {
extern volatile std::uint8_t model_packet_hide_first_00b6e940;
extern volatile std::uint8_t model_packet_hide_second_00b6e941;
std::uint32_t __fastcall query_model_context_bit_004fdb70(const void*,void*,std::uint32_t);
std::uint32_t __cdecl send_server_model_snapshot_004fa630(std::uint8_t*,void*);
std::uint32_t __cdecl send_server_model_status_004fa710(std::uint8_t*,void*);
}
