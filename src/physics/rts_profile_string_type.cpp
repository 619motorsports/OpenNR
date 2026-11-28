#include "rts_profile_locale_wrappers.h"
#include <intrin.h>
#include <malloc.h>
#include "rts_loading_head.h"
#include "rts_persistent_fields.h"
#include "rts_profile_heap_backends.h"

extern "C" decltype(&::GetLocaleInfoW) volatile rts_locale_info_w_import;
#pragma comment(linker, "/alternatename:_rts_locale_info_w_import=__imp__GetLocaleInfoW@16")
extern "C" decltype(&::GetLocaleInfoA) volatile rts_locale_info_a_import;
#pragma comment(linker, "/alternatename:_rts_locale_info_a_import=__imp__GetLocaleInfoA@16")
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

// RTS 100238A7..10023A6B. Keep both allocation handlers and the output guards.
__declspec(noinline) std::int32_t __cdecl rts_crtGetStringTypeW_100238a7(
    std::uint32_t, const wchar_t*, std::int32_t, std::uint16_t*,
    std::uint32_t, std::uint32_t) {
    using U32 = std::uint32_t;
    auto* homes = static_cast<volatile U32*>(_AddressOfReturnAddress()) + 1;
    auto& cache = persistent_detail::word(persistent_detail::add(
        rts_loading_abort_state_1002fd8c, 0x10058df8u - 0x1002fd8cu));
    auto mode = cache;
    if (mode == 0) {
        WORD probe[2];
        if (GetStringTypeW(1, rts_locale_probe_w, 1, probe) != 0) {
            mode = 1;
        } else {
            if (GetStringTypeA(0, 1, rts_locale_probe_a, 1, probe) == 0) return 0;
            mode = 2;
        }
        cache = mode;
    }
    if (mode == 1) {
        const auto output = homes[3];
        const auto count = homes[2];
        const auto source = homes[1];
        const auto type = homes[0];
        return GetStringTypeW(type, reinterpret_cast<const wchar_t*>(source),
            static_cast<int>(count), reinterpret_cast<WORD*>(output));
    }
    if (mode != 2) return 0;
    if (homes[4] == 0) homes[4] = rts_locale_codepage;
    const auto first_count = homes[2];
    const auto first_source = homes[1];
    const auto first_codepage = homes[4];
    const U32 byte_count = rts_locale_wide_to_bytes_import(first_codepage, 0x220,
        reinterpret_cast<const wchar_t*>(first_source), static_cast<int>(first_count),
        nullptr, 0, nullptr, nullptr);
    if (byte_count == 0) return 0;

    char* narrow;
    __try {
        narrow = static_cast<char*>(_alloca((byte_count + 3u) & 0xfffffffcu));
        rts_profile_fill_bytes_1001e930(narrow, 0, byte_count);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        narrow = nullptr;
    }
    if (narrow == nullptr) return 0;
    const auto second_count = homes[2];
    const auto second_source = homes[1];
    const auto second_codepage = homes[4];
    if (rts_locale_wide_to_bytes_import(second_codepage, 0x220,
        reinterpret_cast<const wchar_t*>(second_source), static_cast<int>(second_count),
        narrow, static_cast<int>(byte_count), nullptr, nullptr) == 0) return 0;

    std::uint16_t* types;
    __try {
        const U32 native_bytes = (byte_count * 2u + 5u) & 0xfffffffcu;
        void* const block = _alloca(native_bytes);
        //100239E1 allocates on four-byte boundaries; the current probe uses sixteen.
        //Keep the logical type block adjacent to the preceding narrow block.
        const U32 leading_padding = (0u - native_bytes) & 15u;
        types = block == nullptr ? nullptr : static_cast<std::uint16_t*>(
            persistent_detail::add(block, leading_padding));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        types = nullptr;
    }
    if (types == nullptr) return 0;
    U32 locale = homes[5];
    if (locale == 0) {
        locale = *static_cast<const volatile U32*>(
            static_cast<const void*>(&rts_profile_locale_ids_10058c1c[2]));
    }
    const U32 copy_bytes = homes[2] * 2u;
    const U32 guard_address = persistent_detail::address(types) + copy_bytes;
    auto* after = reinterpret_cast<volatile std::uint16_t*>(guard_address);
    auto* last = reinterpret_cast<volatile std::uint16_t*>(guard_address - 2u);
    *after |= 0xffffu;
    *last |= 0xffffu;
    const auto type = homes[0];
    const auto result = GetStringTypeA(locale, type, narrow, static_cast<int>(byte_count), types);
    if (*last == 0xffffu) return 0;
    if (*after != 0xffffu) return 0;
    const auto output = homes[3];
    rts_profile_move_bytes_1001f3a0(reinterpret_cast<void*>(output), types, copy_bytes);
    return result;
}

}
