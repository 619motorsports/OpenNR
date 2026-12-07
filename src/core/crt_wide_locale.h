#pragma once

#include "../core/scope_exit.h"
#include <windows.h>
#include <cstdlib>
#include <cstring>

namespace legacy_crt {

// Main 006D5D98 and SierraUp 004913C8 keep separate API and code page state.
__declspec(noinline) inline int map_wide(int& api, const UINT& default_page, LCID locale, DWORD flags,
                                        const wchar_t* text, int count, wchar_t* output,
                                        int capacity, UINT page) {
    if (!api) {
        if (LCMapStringW(0, LCMAP_LOWERCASE, L"", 1, nullptr, 0)) api = 1;
        else if (LCMapStringA(0, LCMAP_LOWERCASE, "", 1, nullptr, 0)) api = 2;
        else return 0;
    }
    if (count > 0) {
        int length = 0;
        const auto* units = static_cast<const volatile wchar_t*>(text);
        while (units[length] && length < count) ++length;
        count = length;
    }
    if (api == 1) return LCMapStringW(locale, flags, text, count, output, capacity);
    if (api != 2) return 0;
    if (!page) page = default_page;
    constexpr auto options = WC_COMPOSITECHECK | WC_SEPCHARS;
    const int length = WideCharToMultiByte(page, options, text, count, nullptr, 0, nullptr, nullptr);
    if (!length) return 0;
    char* bytes = static_cast<char*>(std::malloc(static_cast<std::size_t>(length)));
    if (!bytes) return 0;
    auto _free_bytes = ::nr::make_scope_exit([&]() { std::free(bytes); });
    if (!WideCharToMultiByte(page, options, text, count, bytes, length, nullptr, nullptr)) return 0;
    const int mapped = LCMapStringA(locale, flags, bytes, length, nullptr, 0);
    if (!mapped) return 0;
    char* result = static_cast<char*>(std::malloc(static_cast<std::size_t>(mapped)));
    if (!result) return 0;
    auto _free_result = ::nr::make_scope_exit([&]() { std::free(result); });
    if (!LCMapStringA(locale, flags, bytes, length, result, mapped)) return 0;
    if (flags & LCMAP_SORTKEY) {
        if (capacity) std::memcpy(output, result, capacity < mapped ? capacity : mapped);
        return mapped;
    }
    return MultiByteToWideChar(page, MB_PRECOMPOSED, result, mapped, capacity ? output : nullptr, capacity);
}

} // namespace legacy_crt
