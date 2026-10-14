#pragma once

#include "tapi_modem.h"

namespace nr2003::network {

extern std::uintptr_t tapi_call_parameters_api_00f9dc48;
extern std::uintptr_t tapi_device_id_api_00f9db44;
extern std::uintptr_t tapi_deallocate_call_api_00f9da5c;
extern std::uintptr_t tapi_close_line_api_00f9da34;
extern const char tapi_call_parameters_name_006ff2bc[18];
extern const char tapi_device_id_name_006fedf0[10];
extern const char tapi_deallocate_call_name_006fe99c[19];
extern const char tapi_close_line_name_006fe8cc[10];
std::int32_t __stdcall tapi_deallocate_call_006bf8dc(std::uint32_t);
std::int32_t __stdcall tapi_close_line_006bf5fc(std::uint32_t);
std::int32_t __cdecl close_tapi_comm_handle_005ca070(SocketObject*);
std::int32_t __cdecl release_tapi_call_005ca130(SocketObject*);
std::int32_t __cdecl release_tapi_line_005ca160(SocketObject*);
void check_tapi_cached_failures();

}
