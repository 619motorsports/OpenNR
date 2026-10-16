#pragma once

#include <cstdint>

namespace nr2003::network {

// Native address view. The complete storage owner remains unknown.
extern std::uint8_t client_external_packet_00ebbdc8[];

std::uint32_t __cdecl submit_client_report_005bb1c0(const void*);
std::uint32_t __cdecl submit_client_external_005bb1e0(const void*);
std::uint32_t __cdecl submit_client_phase_step_005bb220(const void*);
std::uint32_t __cdecl submit_client_phase_select_005bb240(const void*);
std::uint32_t __cdecl submit_client_close_request_005bb260();

}
