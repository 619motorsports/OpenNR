#pragma once

#include "tapi_fields.h"

namespace nr2003::network {

extern std::uint32_t assumed_modem_rate_00f575a8;
extern std::uintptr_t tapi_call_info_api_00f9daf8;
extern const char tapi_call_info_name_006fec9c[16];
std::int32_t __stdcall tapi_get_call_info_006c0470(std::uint32_t, void*);
void check_tapi_transfer_window();

}
