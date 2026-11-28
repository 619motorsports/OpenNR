#include "crt_formatted_output.h"
#include "crt_wide_locale.h"
#include "network/crt_thread.h"

namespace nr2003::core {

int locale_wide_map_api_00f9f54c;
int locale_wide_type_api_00f9f554;

// 006D5D98.
std::int32_t __cdecl map_game_view_wide_locale_006d5d98(std::uint32_t locale, std::uint32_t flags,
    const std::uint16_t* text, std::int32_t length, std::uint16_t* output,
    std::int32_t capacity, std::uint32_t codepage) {
    return legacy_crt::map_wide(locale_wide_map_api_00f9f54c, locale_codepage_00f9f3b8, locale, flags,
        reinterpret_cast<const wchar_t*>(text), length, reinterpret_cast<wchar_t*>(output), capacity, codepage);
}

// 006D64B3. The ANSI API may report a different number of types than UTF-16 units.
std::int32_t __cdecl classify_game_view_wide_span_006d64b3(std::uint32_t kind, const std::uint16_t* text,
    std::int32_t count, std::uint16_t* output, std::uint32_t codepage, std::uint32_t locale) {
    if (!locale_wide_type_api_00f9f554) {
        WORD sample;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &sample)) locale_wide_type_api_00f9f554 = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &sample)) locale_wide_type_api_00f9f554 = 2;
    }
    const auto* words = reinterpret_cast<const wchar_t*>(text);
    if (locale_wide_type_api_00f9f554 == 1) return GetStringTypeW(kind, words, count, output);
    if (locale_wide_type_api_00f9f554 != 2) return 0;
    if (!codepage) codepage = locale_codepage_00f9f3b8;
    constexpr auto options = WC_COMPOSITECHECK | WC_SEPCHARS;
    const int size = WideCharToMultiByte(codepage, options, words, count, nullptr, 0, nullptr, nullptr);
    if (!size) return 0;
    char* bytes;
    __try {
        bytes = static_cast<char*>(_alloca(size));
        std::memset(bytes, 0, size);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!WideCharToMultiByte(codepage, options, words, count, bytes, size, nullptr, nullptr)) return 0;
    WORD* types;
    __try { types = static_cast<WORD*>(_alloca((size + 1u) * sizeof(WORD))); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!locale) locale = locale_identifier_00f9f3a8;
    types[count - 1] = types[count] = 0xffff;
    const auto mapped = GetStringTypeA(locale, kind, bytes, size, types);
    if (types[count - 1] == 0xffff || types[count] != 0xffff) return 0;
    std::memcpy(output, types, static_cast<std::uint32_t>(count) * sizeof(WORD));
    return mapped;
}

// 006D719D.
std::int32_t __cdecl crt_wide_character_native_006d719d(char* output, std::uint16_t unit) {
    if (!output) return 0;
    if (!locale_identifier_00f9f3a8) {
        if (unit <= 0xff) {
            *output = static_cast<char>(unit);
            return 1;
        }
    } else {
        const auto input = static_cast<wchar_t>(unit);
        BOOL used_default = FALSE;
        const auto written = WideCharToMultiByte(locale_codepage_00f9f3b8, WC_COMPOSITECHECK | WC_SEPCHARS,
            &input, 1, output, multibyte_width_0075d45c, nullptr, &used_default);
        if (written && !used_default) return written;
    }
    *thread_errno_006d0586() = 42;
    return -1;
}

}
