#pragma once
#include "game_server_phases.h"
#include "../network/session_transfer_submit.h"

namespace nr2003::core {
std::uint32_t __cdecl eligible_server_response_005a8420(std::int32_t);
void __cdecl record_server_response_005a8480(std::int32_t, std::uint32_t);
void __cdecl close_server_phase_service_005a8520(std::int32_t);
std::uint32_t __cdecl choose_server_response_005a8550(std::uint32_t*, std::uint32_t, std::int32_t);
void __cdecl broadcast_server_phase_text_005a86d0(const char*);
void __cdecl report_server_phase_code_005a8760(std::int32_t);

// These native state views do not claim a complete service or profile-storage extent.
extern std::uint8_t server_phase_service_00e0bef0[];
extern std::uint8_t server_phase_percentage_00751ac4[];
extern const std::uint32_t server_phase_margin_006f3fe8;
}
