#pragma once

#include "tapi_service.h"
#include "packet_text.h"

namespace nr2003::network {

void __cdecl receive_tapi_identity_005c9190(SocketObject*);
void __cdecl service_tapi_identity_005c91b0(SocketObject*);
bool __cdecl read_tapi_frame_005c8e00(SocketObject*, std::uint32_t*);
bool __cdecl read_tapi_bytes_005c9310(SocketObject*, std::uint32_t, void*);
bool __cdecl read_comm_frame_005cb590(std::uint8_t*, SocketObject*, std::uint32_t,
                                    std::uint8_t*, std::uint32_t*);
bool __cdecl read_comm_bytes_005cb7f0(std::uint8_t*, SocketObject*, std::uint32_t, void*);

void __cdecl set_comm_state_005cbb90(SocketObject*, std::uint32_t);
void __cdecl set_comm_phase_005cbbb0(SocketObject*, std::uint32_t);
std::uint32_t __cdecl comm_phase_005cbbc0(SocketObject*);
void __fastcall advance_comm_frame_005cc0b0(std::uint8_t*, void*, std::uint32_t);
std::int32_t __fastcall decode_comm_frame_005cbf50(std::uint8_t*, void*,
    std::uint32_t*, std::uint8_t*, std::uint32_t);
extern const char comm_server_identity_00753a08[21];
extern const char comm_client_identity_00753a20[25];

}
