#pragma once

#include "tapi_pool.h"

namespace nr2003::network {

// The complete device-storage extent remains unresolved.
extern std::uint8_t tapi_device_storage_00f54300[];
std::int32_t __stdcall tapi_open_line_006c1321(std::uint32_t, std::uint32_t, void*,
    std::uint32_t, std::uint32_t, std::uintptr_t, std::uint32_t, std::uint32_t, const void*);
std::int32_t __stdcall tapi_set_status_messages_006c1fe1(std::uint32_t, std::uint32_t, std::uint32_t);
bool __cdecl tapi_line_unavailable_005c9ce0(std::uint32_t);
std::int32_t __cdecl acquire_tapi_comm_handle_005c9c60(SocketObject*);
std::int32_t __cdecl configure_tapi_comm_005c9d50(SocketObject*);
std::int32_t __cdecl dial_tapi_call_005c8c60(SocketObject*);
void __cdecl restore_tapi_comm_005c9ec0(SocketObject*);
std::int32_t __cdecl set_tapi_dcb_005c9f60(const std::uint8_t*, std::uint8_t*);
extern const char tapi_comm_class_007539f8[15];
std::int32_t __stdcall tapi_get_address_status_006bffd4(std::uint32_t, std::uint32_t, void*);
std::int32_t __stdcall tapi_make_call_006c10c8(std::uint32_t, void*, const char*, std::uint32_t, const void*);
void check_tapi_dcb();

}
