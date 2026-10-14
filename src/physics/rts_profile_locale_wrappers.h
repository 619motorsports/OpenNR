#pragma once

#include "rts_profile_selector.h"

namespace nr::physics {

extern volatile std::uint32_t rts_locale_codepage;
extern volatile std::int32_t rts_lcmap_api;
extern volatile std::int32_t rts_string_type_api;
extern const char rts_locale_probe_a[1];
extern const wchar_t rts_locale_probe_w[1];
std::uint32_t __cdecl rts_strncnt(const char*, std::uint32_t);
void check_rts_locale_strncnt();

}
