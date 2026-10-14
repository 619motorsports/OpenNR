#pragma once

#include "tapi_release.h"

namespace nr2003::network {

extern std::uintptr_t tapi_call_status_api_00f9db04;
extern std::uintptr_t tapi_drop_api_00f9da74;
extern const char tapi_call_status_name_006fecd4[18];
extern const char tapi_drop_name_006fe9fc[9];
std::int32_t __stdcall tapi_get_call_status_006c0539(std::uint32_t, void*);
std::int32_t __stdcall tapi_drop_call_006bfa89(std::uint32_t, const char*, std::uint32_t);
std::uint32_t __cdecl tapi_phase_005ca220(SocketObject*);
std::int32_t __cdecl read_tapi_idle_state_005ca0b0(SocketObject*, std::uint8_t*);
void __cdecl service_tapi_teardown_005c8fe0(SocketObject*);

}
