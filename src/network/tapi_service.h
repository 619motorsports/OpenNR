#pragma once

#include "tapi_phase_service.h"

namespace nr2003::network {

std::uint32_t __cdecl tapi_state_005c9af0(SocketObject*);
void __cdecl request_tapi_shutdown_005c8d00(SocketObject*);
void __cdecl release_tapi_connection_005c8d30(SocketObject*);
void __cdecl poll_tapi_completion_005c8de0(SocketObject*);
void __cdecl service_tapi_connection_005c8e30(SocketObject*);
void __cdecl poll_comm_completion_005cb510(std::uint8_t*);

}
