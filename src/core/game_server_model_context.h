#pragma once
#include "game_server_phases.h"

namespace nr2003::core {
std::uint32_t __fastcall query_model_context_bit_004fdb70(const void*,void*,std::uint32_t);
std::uint32_t __cdecl send_server_model_snapshot_004fa630(std::uint8_t*,void*);
std::uint32_t __cdecl send_server_model_status_004fa710(std::uint8_t*,void*);
}
