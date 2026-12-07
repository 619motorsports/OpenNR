#pragma once
#include "../platform/msvc_alias.h"

#include "tapi_lifecycle.h"

namespace nr2003::network {

NR_ASSERT_LAYOUT_32((sizeof(HMODULE) == 4 && sizeof(std::uintptr_t) == 4), "");
extern HMODULE tapi_module_00f9da04;
extern std::uintptr_t tapi_initialize_api_00f9db9c;
extern std::uintptr_t tapi_shutdown_api_00f9dca4;
extern const char tapi_module_name_006fe80c[11];
extern const char tapi_initialize_name_006fef88[15];
extern const char tapi_shutdown_name_006ff4a0[13];
std::int32_t __stdcall load_tapi_function_006bf2e8(const char*, std::uintptr_t*);

}
