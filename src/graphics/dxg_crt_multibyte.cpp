#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <malloc.h>

namespace nr::graphics {
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
extern volatile std::uint8_t dxg_crt_multibyte_flags_100e1680[257];

volatile UINT dxg_crt_locale_page_100c7f24;
volatile LCID dxg_crt_ctype_locale_100c7f14;
volatile UINT dxg_crt_multibyte_page_100e1564;
volatile WORD dxg_crt_fullwidth_100e1570[6];
volatile int dxg_crt_multibyte_enabled_100e157c;
volatile std::uint8_t dxg_crt_byte_case_100e1580[256];
volatile LCID dxg_crt_multibyte_locale_100e1784;

namespace {
constexpr int multibyte_lock = 25;
constexpr DWORD multibyte_flags = MB_PRECOMPOSED;
int map_api_100c7f74;
int type_api_100c7f94;
int default_page_request_100c7f98;

struct Page {
    UINT id;
    WORD fullwidth[6];
    BYTE ranges[4][8];
};
static_assert(sizeof(Page) == 48);

// 100B4E80. Range groups mark kana, punctuation, lead bytes, and trail bytes.
constexpr Page pages[]{
    {932, {0x8260, 0x8279, 0x21}, {{0xA6, 0xDF}, {0xA1, 0xA5}, {0x81, 0x9F, 0xE0, 0xFC}, {0x40, 0x7E, 0x80, 0xFC}}},
    {936, {0xA3C1, 0xA3DA, 0x20}, {{}, {}, {0x81, 0xFE}, {0x40, 0xFE}}},
    {949, {0xA3C1, 0xA3DA, 0x20}, {{}, {}, {0x81, 0xFE}, {0x41, 0xFE}}},
    {950, {0xA2CF, 0xA2E4, 0x1A, 0xA2E5, 0xA2E8, 0x5B}, {{}, {}, {0x81, 0xFE}, {0x40, 0x7E, 0xA1, 0xFE}}},
    {1361, {0xDA51, 0xDA5E, 0x20, 0xDA5F, 0xDA6A, 0x32}, {{}, {}, {0x81, 0xD3, 0xD8, 0xDE, 0xE0, 0xF9}, {0x31, 0x7E, 0x81, 0xFE}}},
};

// 100925F8.
UINT resolve_page(int request) {
    default_page_request_100c7f98 = false;
    switch (request) {
    case -2: default_page_request_100c7f98 = true; return GetOEMCP();
    case -3: default_page_request_100c7f98 = true; return GetACP();
    case -4: default_page_request_100c7f98 = true; return dxg_crt_locale_page_100c7f24;
    default: return static_cast<UINT>(request);
    }
}

// 10092642.
LCID locale_for_page(UINT page) {
    switch (page) {
    case 932: return 0x411;
    case 936: return 0x804;
    case 949: return 0x412;
    case 950: return 0x404;
    default: return 0;
    }
}
} // namespace

// 10091829. Strict conversion affects the sizing call only.
BOOL __cdecl dxg_crt_string_type_10091829(DWORD kind, const char* text, int count, WORD* types,
                                         UINT page, LCID locale, int strict) {
    if (!type_api_100c7f94) {
        WORD type;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &type)) type_api_100c7f94 = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &type)) type_api_100c7f94 = 2;
    }
    if (type_api_100c7f94 == 2)
        return GetStringTypeA(locale ? locale : dxg_crt_ctype_locale_100c7f14, kind, text, count, types);
    if (type_api_100c7f94 != 1) return FALSE;
    if (!page) page = dxg_crt_locale_page_100c7f24;
    const auto probe_flags = multibyte_flags | (strict ? MB_ERR_INVALID_CHARS : 0);
    const int length = MultiByteToWideChar(page, probe_flags, text, count, nullptr, 0);
    if (!length) return FALSE;
    wchar_t* wide;
    __try {
        wide = static_cast<wchar_t*>(_alloca(static_cast<std::size_t>(length) * sizeof(*wide)));
        for (int i = 0; i < length; ++i) wide[i] = 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return FALSE; }
    const int written = MultiByteToWideChar(page, multibyte_flags, text, count, wide, length);
    return written ? GetStringTypeW(kind, wide, written, types) : FALSE;
}

// 10090778 and 1009099C. Mapping stops at the first null in a bounded string.
int __cdecl dxg_crt_map_string_10090778(LCID locale, DWORD flags, const char* text, int count,
                                        char* output, int capacity, UINT page, int strict) {
    if (!map_api_100c7f74) {
        if (LCMapStringW(0, LCMAP_LOWERCASE, L"", 1, nullptr, 0)) map_api_100c7f74 = 1;
        else if (LCMapStringA(0, LCMAP_LOWERCASE, "", 1, nullptr, 0)) map_api_100c7f74 = 2;
    }
    if (!map_api_100c7f74) return 0;
    if (count > 0) {
        int length = 0;
        while (length < count && text[length]) ++length;
        count = length;
    }
    if (map_api_100c7f74 == 2) return LCMapStringA(locale, flags, text, count, output, capacity);
    if (map_api_100c7f74 != 1) return 0;
    if (!page) page = dxg_crt_locale_page_100c7f24;
    const auto probe_flags = multibyte_flags | (strict ? MB_ERR_INVALID_CHARS : 0);
    const int length = MultiByteToWideChar(page, probe_flags, text, count, nullptr, 0);
    if (!length) return 0;
    wchar_t* wide;
    __try { wide = static_cast<wchar_t*>(_alloca(static_cast<std::size_t>(length) * sizeof(*wide))); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!MultiByteToWideChar(page, multibyte_flags, text, count, wide, length)) return 0;
    const int mapped = LCMapStringW(locale, flags, wide, length, nullptr, 0);
    if (!mapped) return 0;
    if (flags & LCMAP_SORTKEY) {
        if (!capacity) return mapped;
        return mapped <= capacity && LCMapStringW(locale, flags, wide, length,
            reinterpret_cast<wchar_t*>(output), capacity) ? mapped : 0;
    }
    wchar_t* mapped_text;
    __try { mapped_text = static_cast<wchar_t*>(_alloca(static_cast<std::size_t>(mapped) * sizeof(*mapped_text))); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!LCMapStringW(locale, flags, wide, length, mapped_text, mapped)) return 0;
    return WideCharToMultiByte(page, WC_COMPOSITECHECK | WC_SEPCHARS, mapped_text, mapped,
        capacity ? output : nullptr, capacity, nullptr, nullptr);
}

namespace {

void clear_flags() {
    for (auto& flags : dxg_crt_multibyte_flags_100e1680) flags = 0;
}

void set_fullwidth(const WORD* words) {
    for (unsigned i = 0; i < 6; ++i) dxg_crt_fullwidth_100e1570[i] = words ? words[i] : 0;
}

// 10092675.
void clear_page() {
    clear_flags();
    dxg_crt_multibyte_page_100e1564 = 0;
    dxg_crt_multibyte_enabled_100e157c = 0;
    dxg_crt_multibyte_locale_100e1784 = 0;
    set_fullwidth(nullptr);
}

template<class Apply>
void walk_ranges(const BYTE* pairs, Apply apply) {
    for (; pairs[0] && pairs[1]; pairs += 2)
        for (unsigned byte = pairs[0]; byte <= pairs[1]; ++byte) apply(byte);
}

void mark(unsigned byte, BYTE flags) {
    auto& slot = dxg_crt_multibyte_flags_100e1680[byte + 1];
    slot = static_cast<BYTE>(slot | flags);
}

// 1009269E. Lead bytes are spaces in the one-byte case conversion input.
void build_byte_case() {
    const auto page = dxg_crt_multibyte_page_100e1564;
    CPINFO info;
    if (GetCPInfo(page, &info) == TRUE) {
        constexpr int count = 256;
        char input[count], lower[count]{}, upper[count]{};
        WORD types[count]{};
        input[0] = ' ';
        for (unsigned i = 1; i < count; ++i) input[i] = static_cast<char>(i);
        walk_ranges(info.LeadByte, [&](unsigned byte) { input[byte] = ' '; });
        const auto locale = dxg_crt_multibyte_locale_100e1784;
        dxg_crt_string_type_10091829(CT_CTYPE1, input, count, types, page, locale, 0);
        dxg_crt_map_string_10090778(locale, LCMAP_LOWERCASE, input, count, lower, count, page, 0);
        dxg_crt_map_string_10090778(locale, LCMAP_UPPERCASE, input, count, upper, count, page, 0);
        for (unsigned i = 0; i < count; ++i) {
            BYTE mapped = 0;
            if (types[i] & C1_UPPER) { mark(i, 0x10); mapped = static_cast<BYTE>(lower[i]); }
            else if (types[i] & C1_LOWER) { mark(i, 0x20); mapped = static_cast<BYTE>(upper[i]); }
            dxg_crt_byte_case_100e1580[i] = mapped;
        }
    } else {
        for (unsigned i = 0; i < 256; ++i) {
            BYTE mapped = 0;
            if (i >= 'A' && i <= 'Z') { mark(i, 0x10); mapped = static_cast<BYTE>(i + 0x20); }
            else if (i >= 'a' && i <= 'z') { mark(i, 0x20); mapped = static_cast<BYTE>(i - 0x20); }
            dxg_crt_byte_case_100e1580[i] = mapped;
        }
    }
}
}

// 1009244B. A failed implicit page request resets to the default byte table.
std::int32_t __cdecl dxg_crt_set_multibyte_page_1009244b(std::int32_t request) {
    dxg_crt_lock_1008b1f1(multibyte_lock);
    const UINT page = resolve_page(request);
    if (page != dxg_crt_multibyte_page_100e1564) {
        const Page* known = nullptr;
        for (const auto& entry : pages) if (entry.id == page) { known = &entry; break; }
        if (known) {
            clear_flags();
            for (unsigned i = 0; i < 4; ++i)
                walk_ranges(known->ranges[i], [i](unsigned byte) { mark(byte, static_cast<BYTE>(1u << i)); });
            dxg_crt_multibyte_enabled_100e157c = 1;
            dxg_crt_multibyte_page_100e1564 = page;
            dxg_crt_multibyte_locale_100e1784 = locale_for_page(page);
            set_fullwidth(known->fullwidth);
        } else if (!page) clear_page();
        else {
            CPINFO info;
            if (GetCPInfo(page, &info) == TRUE) {
                dxg_crt_multibyte_locale_100e1784 = 0;
                clear_flags();
                dxg_crt_multibyte_page_100e1564 = page;
                const bool multiple = info.MaxCharSize > 1;
                if (multiple) {
                    walk_ranges(info.LeadByte, [](unsigned byte) { mark(byte, 4); });
                    for (unsigned byte = 1; byte < 255; ++byte) mark(byte, 8);
                    dxg_crt_multibyte_locale_100e1784 = locale_for_page(page);
                }
                dxg_crt_multibyte_enabled_100e157c = multiple;
                set_fullwidth(nullptr);
            } else if (default_page_request_100c7f98) clear_page();
            else { dxg_crt_unlock_1008b252(multibyte_lock); return -1; }
        }
        build_byte_case();
    }
    dxg_crt_unlock_1008b252(multibyte_lock);
    return 0;
}
}
