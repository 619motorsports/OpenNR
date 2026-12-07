#pragma once
#include "../platform/msvc_alias.h"
#include "context_protocol.h"
#include "tapi_identity.h"
#include "socket_factory.h"

namespace nr2003::network {
struct SerialDispatch { SocketDispatch prefix; const char* (__cdecl* name)(SocketObject*); };
NR_ASSERT_LAYOUT_32((sizeof(SerialDispatch) == 84), "");
NR_ASSERT_LAYOUT_32((offsetof(SerialDispatch, name) == 0x50), "");
extern SocketObject serial_objects_00f575b4[4];
extern std::uint8_t serial_storage_00f575e8[4 * 0xACD];
extern std::uint8_t serial_devices_00f5a120[4][0x31];
extern char serial_name_buffer_00f5a1ec[];
extern volatile std::uint8_t serial_started_00f5a20c;
extern volatile std::uint32_t serial_disabled_00f5a214, serial_device_count_00f5a218;
extern SerialDispatch serial_dispatch_00753a50;
extern char serial_probe_com1_00753aa4[5], serial_name_com1_00753aac[5];
extern char serial_probe_com2_00753ab4[5], serial_name_com2_00753abc[5];
extern char serial_probe_com3_00753ac4[5], serial_name_com3_00753acc[5];
extern char serial_probe_com4_00753ad4[5], serial_name_com4_00753adc[5];
extern char serial_not_identity_00753a3c[17], serial_name_format_00753ae4[7];

void __cdecl enable_serial_005ca7e0();
void __cdecl disable_serial_005ca7f0();
int __cdecl begin_serial_005ca800();
void __cdecl end_serial_005ca960();
int __cdecl create_serial_client_005ca970(SocketObject**, const std::uint8_t*);
int __cdecl create_serial_server_005caa00(SocketObject**, const std::uint8_t*);
int __cdecl create_serial_object_005caac0(SocketObject**, const std::uint8_t*);
int __cdecl open_serial_object_005cabf0(SocketObject*, const std::uint8_t*);
int __cdecl configure_serial_dcb_005cae00(const std::uint8_t*, DCB*);
int __cdecl probe_serial_device_005cbc60(const char*, std::uint8_t*);
int __cdecl create_server_transport_005c35a0(SocketObject**, std::uint8_t*);
SocketObject* __cdecl acquire_serial_object_005cbb40();
std::uint32_t __cdecl serial_count_005cbbd0();
const char* __cdecl serial_name_005caa90(SocketObject*);
float __cdecl serial_first_parameter_005cafc0();
float __cdecl serial_second_parameter_005cafd0();
bool __cdecl serial_progress_005cafe0(SocketObject*);
std::int32_t __cdecl serial_state_005cb000(SocketObject*);
std::uint32_t __cdecl serial_send_capacity_005cb010(SocketObject*);
std::uint32_t __cdecl serial_receive_size_005cb030(SocketObject*);
std::int32_t __cdecl serial_send_interval_005cb050(SocketObject*);
std::int32_t __cdecl serial_receive_interval_005cb070(SocketObject*);
void __cdecl write_serial_header_005cb090(SocketObject*, std::uint8_t*);
void __cdecl read_serial_header_005cb0c0(SocketObject*, std::uint8_t*);
std::uint8_t* __cdecl serial_send_buffer_005cb150(SocketObject*);
std::uint8_t* __cdecl serial_receive_buffer_005cb160(SocketObject*);
void __cdecl begin_serial_connection_005cb170(SocketObject*);
void __cdecl close_serial_connection_005cb1b0(SocketObject*);
void __cdecl force_close_serial_connection_005cb210(SocketObject*);
std::uint8_t __cdecl serial_ready_005cb260(SocketObject*);
bool __cdecl send_serial_005cb280(SocketObject*, std::uint32_t);
void __cdecl poll_serial_completion_005cb4f0(SocketObject*);
bool __cdecl receive_serial_005cb560(SocketObject*, std::uint32_t*);
void __cdecl first_serial_tick_005cb8c0(SocketObject*);
void __cdecl send_serial_identity_005cb8f0(SocketObject*);
void __cdecl second_serial_tick_005cb9d0(SocketObject*);
bool __cdecl read_serial_bytes_005cbb20(SocketObject*, std::uint32_t, void*);
}
