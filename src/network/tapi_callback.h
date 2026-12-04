#pragma once

#include "socket_packets.h"
#include "tapi_lifecycle.h"

namespace nr2003::network {

void __cdecl set_tapi_state_005ca1f0(SocketObject*, std::uint32_t);
void __cdecl set_tapi_phase_005ca210(SocketObject*, std::uint32_t);
void __cdecl dispatch_tapi_call_005c9650(std::uint32_t, std::uint32_t, std::uint32_t,
                                       std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t __stdcall tapi_set_call_parameters_006c1c67(std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, const void*);
std::int32_t __stdcall tapi_get_device_id_006c09ba(std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, void*, const char*);
std::int32_t __cdecl set_tapi_timeouts_005ca520(SocketObject*);
void __cdecl restore_tapi_timeouts_005ca590(SocketObject*);
std::int32_t __cdecl set_tapi_comm_mask_005ca5b0(SocketObject*);
void __cdecl restore_tapi_comm_mask_005ca5f0(SocketObject*);
std::int32_t __cdecl read_tapi_call_rate_005ca610(SocketObject*);
std::int32_t __cdecl tapi_transfer_window_005caf80(std::int32_t, std::int32_t,
                                                 std::int32_t, std::uint32_t);
extern const char tapi_modem_class_007539e4[15];
extern const char tapi_rate_format_007539f4[3];
void check_tapi_state();

}
