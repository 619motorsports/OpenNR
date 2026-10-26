#include "rts_profile_locale_wrappers.h"
#include <intrin.h>
#include <malloc.h>

extern "C" decltype(&::GetLocaleInfoW) volatile rts_locale_info_w_import;
#pragma comment(linker, "/alternatename:_rts_locale_info_w_import=__imp__GetLocaleInfoW@16")
extern "C" decltype(&::GetLocaleInfoA) volatile rts_locale_info_a_import;
#pragma comment(linker, "/alternatename:_rts_locale_info_a_import=__imp__GetLocaleInfoA@16")
extern "C" decltype(&::MultiByteToWideChar) volatile rts_locale_bytes_to_wide_import;
#pragma comment(linker, "/alternatename:_rts_locale_bytes_to_wide_import=__imp__MultiByteToWideChar@24")
extern "C" decltype(&::WideCharToMultiByte) volatile rts_locale_wide_to_bytes_import;
#pragma comment(linker, "/alternatename:_rts_locale_wide_to_bytes_import=__imp__WideCharToMultiByte@32")

namespace nr::physics {

// RTS 1001EA46..1001EB8F, including the allocation filter and handler.
std::int32_t __cdecl rts_crtGetStringTypeA(std::uint32_t, const char*,
                                         std::int32_t, std::uint16_t*,
                                         std::uint32_t, std::uint32_t,
                                         std::int32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto api = rts_string_type_api;
    if (api == 0) {
        WORD probe;
        if (GetStringTypeW(1, rts_locale_probe_w, 1, &probe) != 0) {
            api = 1;
        } else if (GetStringTypeA(0, 1, rts_locale_probe_a, 1, &probe) != 0) {
            api = 2;
        } else {
            return 0;
        }
        rts_string_type_api = api;
    }
    if (api == 2) {
        auto locale = homes[5];
        if (locale == 0) locale = *reinterpret_cast<const volatile Word*>(rts_profile_locale_ids_10058c1c + 2);
        const auto output = homes[3];
        const auto count = homes[2];
        const auto source = homes[1];
        const auto type = homes[0];
        return GetStringTypeA(locale, type, reinterpret_cast<const char*>(source),
                              static_cast<int>(count), reinterpret_cast<WORD*>(output));
    }
    if (api != 1) return 0;
    if (homes[4] == 0) homes[4] = rts_locale_codepage;
    const auto count = homes[2];
    const auto source = homes[1];
    const auto reject = homes[6];
    const auto conversion_flags = 1u | (reject != 0 ? 8u : 0u);
    const auto codepage = homes[4];
    const auto wide_count = MultiByteToWideChar(codepage, conversion_flags,
        reinterpret_cast<const char*>(source), static_cast<int>(count), nullptr, 0);
    if (wide_count == 0) return 0;

    wchar_t* wide_source;
    __try {
        const auto bytes = static_cast<Word>(wide_count) * 2u;
        wide_source = static_cast<wchar_t*>(_alloca((bytes + 3u) & 0xfffffffcu));
        rts_profile_fill_bytes_1001e930(wide_source, 0, bytes);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        wide_source = nullptr;
    }
    if (wide_source == nullptr) return 0;
    const auto second_count = homes[2];
    const auto second_source = homes[1];
    const auto second_codepage = homes[4];
    const auto converted = MultiByteToWideChar(second_codepage, 1,
        reinterpret_cast<const char*>(second_source), static_cast<int>(second_count),
        wide_source, wide_count);
    if (converted == 0) return 0;
    const auto output = homes[3];
    const auto type = homes[0];
    return GetStringTypeW(type, wide_source, converted, reinterpret_cast<WORD*>(output));
}

// RTS 1002439A..100244AC, including the allocation filter and handler.
std::int32_t __cdecl rts_crtGetLocaleInfoW_1002439a(std::uint32_t, std::uint32_t,
                                                 wchar_t*, std::int32_t,
                                                 std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto api = rts_locale_info_w_api;
    if (api == 0) {
        if (rts_locale_info_w_import(0, 1, nullptr, 0) != 0) {
            api = 1;
        } else if (rts_locale_info_a_import(0, 1, nullptr, 0) != 0) {
            api = 2;
        } else {
            return 0;
        }
        rts_locale_info_w_api = api;
    }
    if (api == 1) {
        const auto count = homes[3];
        const auto output = homes[2];
        const auto type = homes[1];
        const auto locale = homes[0];
        return rts_locale_info_w_import(locale, type, reinterpret_cast<wchar_t*>(output),
                              static_cast<int>(count));
    }
    if (api != 2) return 0;
    if (homes[4] == 0) homes[4] = rts_locale_codepage;
    const auto query_type = homes[1];
    const auto query_locale = homes[0];
    const auto length = rts_locale_info_a_import(query_locale, query_type, nullptr, 0);
    if (length == 0) return 0;

    char* buffer;
    __try {
        buffer = static_cast<char*>(_alloca((static_cast<Word>(length) + 3u) & 0xfffffffcu));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        buffer = nullptr;
    }
    if (buffer == nullptr) return 0;
    const auto fill_type = homes[1];
    const auto fill_locale = homes[0];
    if (rts_locale_info_a_import(fill_locale, fill_type, buffer, length) == 0) return 0;
    Word count = 0;
    Word output = 0;
    if (homes[3] != 0) {
        count = homes[3];
        output = homes[2];
    }
    const auto codepage = homes[4];
    return rts_locale_bytes_to_wide_import(codepage, 1, buffer, -1,
        reinterpret_cast<wchar_t*>(output), static_cast<int>(count));
}

// RTS 100244AD..100245CA, including the allocation filter and handler.
std::int32_t __cdecl rts_crtGetLocaleInfoA_100244ad(std::uint32_t, std::uint32_t,
                                                 char*, std::int32_t,
                                                 std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto api = rts_locale_info_a_api;
    if (api == 0) {
        if (rts_locale_info_w_import(0, 1, nullptr, 0) != 0) {
            api = 1;
        } else if (rts_locale_info_a_import(0, 1, nullptr, 0) != 0) {
            api = 2;
        } else {
            return 0;
        }
        rts_locale_info_a_api = api;
    }
    if (api == 2) {
        const auto count = homes[3];
        const auto output = homes[2];
        const auto type = homes[1];
        const auto locale = homes[0];
        return rts_locale_info_a_import(locale, type, reinterpret_cast<char*>(output),
                              static_cast<int>(count));
    }
    if (api != 1) return 0;
    if (homes[4] == 0) homes[4] = rts_locale_codepage;
    const auto query_type = homes[1];
    const auto query_locale = homes[0];
    const auto length = rts_locale_info_w_import(query_locale, query_type, nullptr, 0);
    if (length == 0) return 0;

    wchar_t* buffer;
    __try {
        const auto bytes = static_cast<Word>(length) * 2u;
        buffer = static_cast<wchar_t*>(_alloca((bytes + 3u) & 0xfffffffcu));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        buffer = nullptr;
    }
    if (buffer == nullptr) return 0;
    const auto fill_type = homes[1];
    const auto fill_locale = homes[0];
    if (rts_locale_info_w_import(fill_locale, fill_type, buffer, length) == 0) return 0;
    Word count = 0;
    Word output = 0;
    if (homes[3] != 0) {
        count = homes[3];
        output = homes[2];
    }
    const auto codepage = homes[4];
    return rts_locale_wide_to_bytes_import(codepage, 0x220, buffer, -1,
        reinterpret_cast<char*>(output), static_cast<int>(count), nullptr, nullptr);
}

}
