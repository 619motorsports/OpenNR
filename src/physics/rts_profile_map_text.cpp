#include "../core/scope_exit.h"
#include "rts_profile_locale_wrappers.h"
#include <cstdlib>
#include <intrin.h>
#ifdef _WIN32
#include <malloc.h>
#endif

#ifdef _WIN32
extern "C" decltype(&::LCMapStringW) volatile rts_locale_map_w_import;
#pragma comment(linker, "/alternatename:_rts_locale_map_w_import=__imp__LCMapStringW@24")
extern "C" decltype(&::LCMapStringA) volatile rts_locale_map_a_import;
#pragma comment(linker, "/alternatename:_rts_locale_map_a_import=__imp__LCMapStringA@24")
extern "C" decltype(&::MultiByteToWideChar) volatile rts_locale_bytes_to_wide_import;
#pragma comment(linker, "/alternatename:_rts_locale_bytes_to_wide_import=__imp__MultiByteToWideChar@24")
extern "C" decltype(&::WideCharToMultiByte) volatile rts_locale_wide_to_bytes_import;
#pragma comment(linker, "/alternatename:_rts_locale_wide_to_bytes_import=__imp__WideCharToMultiByte@32")
#else
static constexpr int (*rts_locale_map_w_import)(LCID, DWORD, LPCWSTR, int, LPWSTR, int) = &::LCMapStringW;
static constexpr int (*rts_locale_map_a_import)(LCID, DWORD, LPCSTR, int, LPSTR, int) = &::LCMapStringA;
static constexpr int (*rts_locale_wide_to_bytes_import)(UINT, DWORD, LPCWSTR, int, LPSTR, int, LPCSTR, LPBOOL) = &::WideCharToMultiByte;
#endif

namespace nr::physics {

// RTS 1001BD9E..1001BFC1, including both allocation filters and handlers.
std::int32_t __cdecl rts_crtLCMapStringA(std::uint32_t locale_arg, std::uint32_t flags_arg,
                                       const char* source_arg, std::int32_t source_count_arg,
                                       char* output_arg, std::int32_t output_count_arg,
                                       std::uint32_t codepage_arg, std::int32_t reject_arg) {
#ifndef _WIN32
    (void)codepage_arg; (void)reject_arg;
    if (source_count_arg > 0) {
        source_count_arg = static_cast<std::int32_t>(rts_strncnt(source_arg, static_cast<std::uint32_t>(source_count_arg)));
    }
    return rts_locale_map_a_import(locale_arg, flags_arg, source_arg, source_count_arg, output_arg, output_count_arg);
#else
    (void)locale_arg; (void)flags_arg; (void)source_arg; (void)source_count_arg;
    (void)output_arg; (void)output_count_arg; (void)codepage_arg; (void)reject_arg;
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (rts_lcmap_api == 0) {
        if (rts_locale_map_w_import(0, 0x100, rts_locale_probe_w, 1, nullptr, 0) != 0) {
            rts_lcmap_api = 1;
        } else if (rts_locale_map_a_import(0, 0x100, rts_locale_probe_a, 1, nullptr, 0) != 0) {
            rts_lcmap_api = 2;
        } else {
            return 0;
        }
    }
    if (static_cast<std::int32_t>(homes[3]) > 0) {
        const auto count = homes[3];
        const auto source = homes[2];
        homes[3] = rts_strncnt(reinterpret_cast<const char*>(source), count);
    }
    const auto api = rts_lcmap_api;
    if (api == 2) {
        const auto count = homes[5];
        const auto output = homes[4];
        const auto source_count = homes[3];
        const auto source = homes[2];
        const auto flags = homes[1];
        const auto locale = homes[0];
        return rts_locale_map_a_import(locale, flags, reinterpret_cast<const char*>(source),
            static_cast<int>(source_count), reinterpret_cast<char*>(output), static_cast<int>(count));
    }
    if (api != 1) return 0;
    if (homes[6] == 0) homes[6] = rts_locale_codepage;
    const auto source_count = homes[3];
    const auto source = homes[2];
    const auto reject = homes[7];
    const auto conversion_flags = 1u | (reject != 0 ? 8u : 0u);
    const auto codepage = homes[6];
    const auto wide_count = rts_locale_bytes_to_wide_import(codepage, conversion_flags,
        reinterpret_cast<const char*>(source), static_cast<int>(source_count), nullptr, 0);
    if (wide_count == 0) return 0;

    const auto source_bytes = static_cast<Word>(wide_count) * 2u;
    WCHAR* wide_source = static_cast<WCHAR*>(std::malloc((source_bytes + 3u) & 0xfffffffcu));
    auto _free_wide_source = ::nr::make_scope_exit([&]() { std::free(wide_source); });
    if (wide_source == nullptr) return 0;
    const auto fill_count = homes[3];
    const auto fill_source = homes[2];
    const auto fill_codepage = homes[6];
    if (rts_locale_bytes_to_wide_import(fill_codepage, 1,
        reinterpret_cast<const char*>(fill_source), static_cast<int>(fill_count),
        wide_source, wide_count) == 0) return 0;
    const auto map_flags = homes[1];
    const auto map_locale = homes[0];
    const auto mapped_count = rts_locale_map_w_import(map_locale, map_flags,
        wide_source, wide_count, nullptr, 0);
    if (mapped_count == 0) return 0;
    const auto* flags_bytes = reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    if ((flags_bytes[1] & 4u) != 0) {
        if (homes[5] == 0) return mapped_count;
        if (mapped_count > static_cast<std::int32_t>(homes[5])) return 0;
        const auto count = homes[5];
        const auto output = homes[4];
        const auto flags = homes[1];
        const auto locale = homes[0];
        if (rts_locale_map_w_import(locale, flags, wide_source, wide_count,
            reinterpret_cast<WCHAR*>(output), static_cast<int>(count)) == 0) return 0;
        return mapped_count;
    }

    const auto output_bytes = static_cast<Word>(mapped_count) * 2u;
    WCHAR* wide_output = static_cast<WCHAR*>(std::malloc((output_bytes + 3u) & 0xfffffffcu));
    auto _free_wide_output = ::nr::make_scope_exit([&]() { std::free(wide_output); });
    if (wide_output == nullptr) return 0;
    const auto output_flags = homes[1];
    const auto output_locale = homes[0];
    if (rts_locale_map_w_import(output_locale, output_flags, wide_source, wide_count,
        wide_output, mapped_count) == 0) return 0;
    Word count = 0;
    Word output = 0;
    if (homes[5] != 0) {
        count = homes[5];
        output = homes[4];
    }
    const auto output_codepage = homes[6];
    return rts_locale_wide_to_bytes_import(output_codepage, 0x220, wide_output,
        mapped_count, reinterpret_cast<char*>(output), static_cast<int>(count), nullptr, nullptr);
#endif
}

}
