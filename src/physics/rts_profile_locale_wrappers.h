#pragma once

#include "rts_profile_selector.h"

#ifdef _WIN32
extern "C" decltype(&::MultiByteToWideChar) volatile rts_locale_bytes_to_wide_import;
#pragma comment(linker, "/alternatename:_rts_locale_bytes_to_wide_import=__imp__MultiByteToWideChar@24")
#else
inline constexpr int (*rts_locale_bytes_to_wide_import)(UINT, DWORD, LPCSTR, int, LPWSTR, int) = &::MultiByteToWideChar;
#endif

namespace nr::physics {

extern volatile std::uint32_t rts_locale_codepage;
extern volatile std::int32_t rts_lcmap_api;
extern volatile std::int32_t rts_string_type_api;
extern volatile std::int32_t rts_locale_info_w_api;
extern volatile std::int32_t rts_locale_info_a_api;
extern const char rts_locale_probe_a[1];
extern const WCHAR rts_locale_probe_w[1];
std::uint32_t __cdecl rts_strncnt(const char*, std::uint32_t);
std::int32_t __cdecl rts_crtCompareStringA_10024716(std::uint32_t, std::uint32_t,
    const char*, std::int32_t, const char*, std::int32_t, std::uint32_t);
std::int32_t __cdecl rts_compare_locale_strings_10024669(const char*, const char*, std::uint32_t);
void check_rts_locale_strncnt();

// RTS 10023769 and its locale API wrappers.
std::int32_t __cdecl rts_getlocaleinfo_10023769(std::int32_t, std::uint32_t, std::uint32_t, void*);
std::int32_t __cdecl rts_crtGetLocaleInfoW_1002439a(std::uint32_t, std::uint32_t, WCHAR*, std::int32_t, std::uint32_t);
std::int32_t __cdecl rts_crtGetLocaleInfoA_100244ad(std::uint32_t, std::uint32_t, char*, std::int32_t, std::uint32_t);
extern WCHAR rts_locale_info_numeric_scratch_10058dec[4];

std::int32_t __cdecl rts_crtGetStringTypeW_100238a7(std::uint32_t, const WCHAR*,
    std::int32_t, std::uint16_t*, std::uint32_t, std::uint32_t);

}
