#pragma once
#include "../platform/msvc_alias.h"

#include "tapi_identity.h"

namespace nr2003::network {

alignas(4) extern std::uint8_t tapi_record_storage_00f54908[4][0xB02];
NR_ALIGNAS_32(4) extern SocketObject tapi_object_storage_00f57568[4];
extern SocketDispatch tapi_dispatch_00753928;
NR_ASSERT_LAYOUT_32((sizeof(tapi_record_storage_00f54908) == 0x2C08), "");
NR_ASSERT_LAYOUT_32((sizeof(tapi_object_storage_00f57568) == 0x30), "");
NR_ASSERT_LAYOUT_32((sizeof(SocketObject) == 12 && sizeof(SocketDispatch) == 0x50), "");

SocketObject* __cdecl acquire_tapi_object_005ca1a0();
std::int32_t __cdecl create_tapi_connection_005c8990(SocketObject**, const std::uint8_t*);
std::int32_t __cdecl create_tapi_client_005c8870(SocketObject**, const std::uint8_t*);
std::int32_t __cdecl create_tapi_server_005c8900(SocketObject**, const std::uint8_t*);
void __cdecl destroy_tapi_connection_005c8ac0(SocketObject*);
void check_tapi_pool();

extern const volatile float tapi_parameter_006f796c;
extern const volatile float tapi_parameter_006f7970;
float __cdecl tapi_parameter_005c9aa0();
float __cdecl tapi_parameter_005c9ab0();
bool __cdecl tapi_progress_005c9ac0(SocketObject*);
std::uint32_t __cdecl tapi_send_capacity_005c9b00(SocketObject*);
std::uint32_t __cdecl tapi_receive_size_005c9b20(SocketObject*);
std::int32_t __cdecl tapi_send_interval_005c9b40(SocketObject*);
std::int32_t __cdecl tapi_receive_interval_005c9b60(SocketObject*);
void __cdecl write_tapi_header_005c9b80(SocketObject*, std::uint8_t*);
void __cdecl read_tapi_header_005c9bb0(SocketObject*, std::uint8_t*);
std::uint8_t* __cdecl tapi_send_buffer_005c9c40(SocketObject*);
std::uint8_t* __cdecl tapi_receive_buffer_005c9c50(SocketObject*);
void __cdecl begin_tapi_connection_005c8b20(SocketObject*);
bool __cdecl tapi_ready_005c8d90(SocketObject*);
bool __cdecl send_tapi_frame_005c8db0(SocketObject*, std::uint32_t);

}
