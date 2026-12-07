#pragma once
#include "../platform/msvc_alias.h"
#include "context_protocol.h"

namespace nr2003::network {

struct LoopbackDispatch {
    SocketDispatch prefix;
    const char* (__cdecl* name)(SocketObject*);
};
NR_ASSERT_LAYOUT_32((sizeof(LoopbackDispatch) == 84), "");
NR_ASSERT_LAYOUT_32((offsetof(LoopbackDispatch, name) == 0x50), "");
extern LoopbackDispatch loopback_dispatch_00753e38;
extern SocketObject loopback_server_00f5c234;
extern SocketObject loopback_client_00f5c240;
extern std::uint8_t loopback_client_data_00f5bc00[0x633];
extern std::uint8_t loopback_server_data_00f5c288[0x633];
extern volatile std::int32_t loopback_server_frequency_00753e8c;
extern volatile std::uint32_t loopback_server_packet_size_00753e90;
extern volatile std::int32_t loopback_client_frequency_00753e94;
extern volatile std::uint32_t loopback_client_packet_size_00753e98;
extern volatile std::uint8_t loopback_started_00f5c94a;
extern char loopback_name_00753fbc[4];

void __cdecl configure_loopback_005ceeb0();
void __cdecl stop_loopback_005cef50();
std::int32_t __cdecl create_loopback_client_005cef60(void*);
void __cdecl release_loopback_client_005cf110(SocketObject*);
void __cdecl release_loopback_server_005cf2c0(SocketObject*);
const char* __cdecl loopback_name_005cf2d0(SocketObject*);
float __cdecl loopback_parameter_first_005cf2e0();
float __cdecl loopback_parameter_second_005cf2f0();
bool __cdecl loopback_progress_005cf300(SocketObject*);
std::int32_t __cdecl loopback_state_005cf320(SocketObject*);
std::uint32_t __cdecl loopback_send_capacity_005cf330(SocketObject*);
std::uint32_t __cdecl loopback_receive_size_005cf350(SocketObject*);
std::int32_t __cdecl loopback_send_interval_005cf370(SocketObject*);
std::int32_t __cdecl loopback_receive_interval_005cf390(SocketObject*);
void __cdecl write_loopback_header_005cf3b0(SocketObject*, std::uint8_t*);
void __cdecl read_loopback_header_005cf3e0(SocketObject*, std::uint8_t*);
std::uint8_t* __cdecl loopback_send_buffer_005cf470(SocketObject*);
std::uint8_t* __cdecl loopback_receive_buffer_005cf490(SocketObject*);
void __cdecl begin_loopback_005cf4b0(SocketObject*);
void __cdecl close_loopback_005cf4c0(SocketObject*);
void __cdecl force_close_loopback_005cf4d0(SocketObject*);
bool __cdecl loopback_ready_005cf4e0(SocketObject*);
bool __cdecl send_loopback_005cf540(SocketObject*, std::uint32_t);
bool __cdecl receive_loopback_005cf560(SocketObject*, std::uint32_t*);
void __cdecl first_loopback_tick_005cf600(SocketObject*);
void __cdecl second_loopback_tick_005cf6d0(SocketObject*);
std::uint8_t* __cdecl alternative_loopback_context_005cf6e0();
std::uint8_t* __cdecl primary_loopback_context_005cf720();

}
