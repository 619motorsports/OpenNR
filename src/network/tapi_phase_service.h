#pragma once
#include "../platform/msvc_alias.h"

#include "tapi_teardown.h"

namespace nr2003::network {

NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, ready) == 0x3C), "");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, send) == 0x40), "");
extern std::uintptr_t tapi_answer_api_00f9da24;
extern const char tapi_answer_name_006fe884[11];
extern const char tapi_server_identity_007538e0[21];
extern const char tapi_client_identity_007538f8[25];
extern const char tapi_nonidentity_00753914[17];
std::int32_t __stdcall tapi_answer_call_006bf4e0(std::uint32_t, const char*, std::uint32_t);
void __cdecl service_tapi_phase_005c8e70(SocketObject*);

}
