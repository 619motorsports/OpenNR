#pragma once

#include "crt_locale.h"
#include "crt_seh.h"
#include "crt_heap_startup.h"

namespace nr2003::core {

extern std::int32_t locale_map_api_00f9f3c0;
extern std::int32_t locale_type_api_00f9f558;
extern std::uint32_t locale_codepage_00f9f3b8;
extern const char locale_empty_006fffd0[4];
extern const wchar_t locale_empty_wide_006fffd4[2];
extern const CrtSehScope locale_map_scopes_006fffd8[2];
extern const CrtSehScope locale_type_scopes_00700a58[1];
void check_crt_locale_native();

}

