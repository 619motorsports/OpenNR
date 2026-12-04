#pragma once

#include "crt_environment.h"
#include "locale_native.h"
#include "crt_startup.h"

namespace nr2003::core {

extern std::uint32_t crt_multibyte_default_00f9f550;
extern std::uint32_t crt_multibyte_codepage_00fae910;
extern std::uint32_t crt_multibyte_fullwidth_00fae920[3];
extern std::uint32_t crt_multibyte_active_00fae92c;
extern std::uint32_t crt_multibyte_lcid_00faeb44;
extern std::uint8_t crt_multibyte_type_00faea40[257];
extern std::uint8_t crt_multibyte_case_00fae940[256];
extern const std::uint8_t crt_multibyte_flags_007602e0[4];
extern const std::uint8_t crt_multibyte_profiles_007602e8[240];
std::int32_t __cdecl crt_set_multibyte_codepage_006d5fd1(std::int32_t);
std::int32_t __cdecl crt_resolve_multibyte_codepage_006d617e(std::int32_t);
std::int32_t __cdecl crt_multibyte_locale_006d61c8(std::int32_t);
void __cdecl crt_reset_multibyte_006d61fb();
void __cdecl crt_build_multibyte_case_006d6224();
void check_crt_multibyte();

}

