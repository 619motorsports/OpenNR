#include "dxg_crt_stream.h"

#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <malloc.h>

namespace nr::graphics {

void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void* __cdecl dxg_crt_allocate_10088075(std::uint32_t);
void* __cdecl dxg_crt_calloc_100881af(std::uint32_t, std::uint32_t);
void __cdecl dxg_crt_free_10087447(void*);
std::int32_t __cdecl dxg_crt_compare_case_10087be0(const char*, const char*);
int __cdecl dxg_crt_map_string_10090778(LCID, DWORD, const char*, int, char*, int, UINT, int);
BOOL __cdecl dxg_crt_string_type_10091829(DWORD, const char*, int, WORD*, UINT, LCID, int);
extern volatile LONG dxg_crt_locale_gate_100e18c4, dxg_crt_locale_users_100e18c8;
extern volatile LCID dxg_crt_ctype_locale_100c7f14;
extern volatile UINT dxg_crt_locale_page_100c7f24;
extern volatile char dxg_crt_decimal_point_100b2080;

struct DxgLocaleId {
    WORD language, country, page;
};
struct DxgLocaleParts {
    char language[64], country[64], page[8];
};
static_assert(sizeof(DxgLocaleId) == 6);
static_assert(sizeof(DxgLocaleParts) == 0x88);

int __cdecl dxg_crt_qualify_locale_1008fe75(const DxgLocaleParts*, DxgLocaleId*, DxgLocaleParts*);

// Native ranges and hashes: .local/dxg-build/locale-ranges-native.txt.
namespace {

enum CategoryIndex { all, collate, ctype, monetary, numeric, time, category_count };
constexpr int locale_lock = 0x13;
constexpr std::size_t cache_size = 0x84;
char c_locale[] = "C";                         // 100B1C54
char last_expression_100b1c58[cache_size] = "C";
char last_expansion_100b1cdc[cache_size] = "C";
DxgLocaleId last_id_100c7d6c;
UINT last_page_100c7d74;
LCID category_handles_100c7f0c[category_count];
DxgLocaleId category_ids_100c7f2c[category_count];
volatile UINT collate_page_100c7f28;

// Qualification code and data: .local/dxg-build/locale-qualifier-ranges-native.txt.
struct LocaleAlias {
    const char* search;
    char abbreviation[4];
};
static_assert(sizeof(LocaleAlias) == 8);

constexpr LocaleAlias country_aliases_100b4988[]{
    {"america", "USA"}, {"britain", "GBR"}, {"china", "CHN"}, {"czech", "CZE"},
    {"england", "GBR"}, {"great britain", "GBR"}, {"holland", "NLD"}, {"hong-kong", "HKG"},
    {"new-zealand", "NZL"}, {"nz", "NZL"}, {"pr china", "CHN"}, {"pr-china", "CHN"},
    {"puerto-rico", "PRI"}, {"slovak", "SVK"}, {"south africa", "ZAF"}, {"south korea", "KOR"},
    {"south-africa", "ZAF"}, {"south-korea", "KOR"}, {"trinidad & tobago", "TTO"}, {"uk", "GBR"},
    {"united-kingdom", "GBR"}, {"united-states", "USA"}, {"us", "USA"},
};

constexpr LocaleAlias language_aliases_100b4a40[]{
    {"american", "ENU"}, {"american english", "ENU"}, {"american-english", "ENU"},
    {"australian", "ENA"}, {"belgian", "NLB"}, {"canadian", "ENC"}, {"chh", "ZHH"},
    {"chi", "ZHI"}, {"chinese", "CHS"}, {"chinese-hongkong", "ZHH"},
    {"chinese-simplified", "CHS"}, {"chinese-singapore", "ZHI"}, {"chinese-traditional", "CHT"},
    {"dutch-belgian", "NLB"}, {"english-american", "ENU"}, {"english-aus", "ENA"},
    {"english-belize", "ENL"}, {"english-can", "ENC"}, {"english-caribbean", "ENB"},
    {"english-ire", "ENI"}, {"english-jamaica", "ENJ"}, {"english-nz", "ENZ"},
    {"english-south africa", "ENS"}, {"english-trinidad y tobago", "ENT"},
    {"english-uk", "ENG"}, {"english-us", "ENU"}, {"english-usa", "ENU"},
    {"french-belgian", "FRB"}, {"french-canadian", "FRC"}, {"french-luxembourg", "FRL"},
    {"french-swiss", "FRS"}, {"german-austrian", "DEA"}, {"german-lichtenstein", "DEC"},
    {"german-luxembourg", "DEL"}, {"german-swiss", "DES"}, {"irish-english", "ENI"},
    {"italian-swiss", "ITS"}, {"norwegian", "NOR"}, {"norwegian-bokmal", "NOR"},
    {"norwegian-nynorsk", "NON"}, {"portuguese-brazilian", "PTB"},
    {"spanish-argentina", "ESS"}, {"spanish-bolivia", "ESB"}, {"spanish-chile", "ESL"},
    {"spanish-colombia", "ESO"}, {"spanish-costa rica", "ESC"}, {"spanish-dominican republic", "ESD"},
    {"spanish-ecuador", "ESF"}, {"spanish-el salvador", "ESE"}, {"spanish-guatemala", "ESG"},
    {"spanish-honduras", "ESH"}, {"spanish-mexican", "ESM"}, {"spanish-modern", "ESN"},
    {"spanish-nicaragua", "ESI"}, {"spanish-panama", "ESA"}, {"spanish-paraguay", "ESZ"},
    {"spanish-peru", "ESR"}, {"spanish-puerto rico", "ESU"}, {"spanish-uruguay", "ESY"},
    {"spanish-venezuela", "ESV"}, {"swedish-finland", "SVF"}, {"swiss", "DES"},
    {"uk", "ENG"}, {"us", "ENU"}, {"usa", "ENU"},
};

// 1008FFF2. The caller's upper bounds, 0x16 and 0x40, are inclusive.
template<std::size_t N>
const char* resolve_alias(const LocaleAlias (&aliases)[N], const char* text) {
    if (!*text) return text;
    std::size_t first = 0, last = N;
    while (first < last) {
        const auto index = first + (last - first - 1) / 2;
        const auto relation = dxg_crt_compare_case_10087be0(text, aliases[index].search);
        if (relation < 0) last = index;
        else if (relation > 0) first = index + 1;
        else return aliases[index].abbreviation;
    }
    return text;
}

struct LegacyLocaleInfo {
    LCID locale;
    char id[8];
    const char* language;
    char language_abbreviation[4];
    const char* country;
    char country_abbreviation[4];
    char oem_page[8] = "850";
    char ansi_page[8] = "1252";
};
static_assert(sizeof(LegacyLocaleInfo) == 0x2c);

constexpr LegacyLocaleInfo legacy_locale_info_100b44d0[]{
    {0x040a, "040a", "Spanish - Traditional Sort", "ESP", "Spain", "ESP"},
    {0x040b, "040b", "Finnish", "FIN", "Finland", "FIN"},
    {0x040c, "040c", "French", "FRA", "France", "FRA"},
    {0x040f, "040f", "Icelandic", "ISL", "Iceland", "ISL"},
    {0x041d, "041d", "Swedish", "SVE", "Sweden", "SWE"},
    {0x042d, "042d", "Basque", "EUQ", "Spain", "ESP"},
    {0x080a, "080a", "Spanish", "ESM", "Mexico", "MEX"},
    {0x080c, "080c", "French", "FRB", "Belgium", "BEL"},
    {0x0c07, "0c07", "German", "DEA", "Austria", "AUT"},
    {0x0c09, "0c09", "English", "ENA", "Australia", "AUS"},
    {0x0c0a, "0c0a", "Spanish - Modern Sort", "ESN", "Spain", "ESP"},
    {0x0c0c, "0c0c", "French", "FRC", "Canada", "CAN"},
    {0x100a, "100a", "Spanish", "ESG", "Guatemala", "GTM"},
    {0x100c, "100c", "French", "FRS", "Switzerland", "CHE"},
    {0x140a, "140a", "Spanish", "ESC", "Costa Rica", "CRI"},
    {0x140c, "140c", "French", "FRL", "Luxembourg", "LUX"},
    {0x180a, "180a", "Spanish", "ESA", "Panama", "PAN"},
    {0x1c09, "1c09", "English", "ENS", "South Africa", "ZAF", "437"},
    {0x1c0a, "1c0a", "Spanish", "ESD", "Dominican Republic", "DOM"},
    {0x200a, "200a", "Spanish", "ESV", "Venezuela", "VEN"},
    {0x240a, "240a", "Spanish", "ESO", "Colombia", "COL"},
    {0x280a, "280a", "Spanish", "ESR", "Peru", "PER"},
    {0x2c0a, "2c0a", "Spanish", "ESS", "Argentina", "ARG"},
    {0x300a, "300a", "Spanish", "ESF", "Ecuador", "ECU"},
    {0x340a, "340a", "Spanish", "ESL", "Chile", "CHL"},
    {0x380a, "380a", "Spanish", "ESY", "Uruguay", "URY"},
    {0x3c0a, "3c0a", "Spanish", "ESZ", "Paraguay", "PRY"},
};

// 100905DC. The non-NT path overrides selected fields, padding the output.
int WINAPI legacy_locale_info(LCID id, LCTYPE type, char* output, int capacity) {
    if (capacity < 1) return GetLocaleInfoA(id, type, output, capacity);
    std::size_t first = 0, last = sizeof(legacy_locale_info_100b44d0) / sizeof(LegacyLocaleInfo);
    while (first < last) {
        const auto index = first + (last - first - 1) / 2;
        const auto& entry = legacy_locale_info_100b44d0[index];
        if (id < entry.locale) last = index;
        else if (id > entry.locale) first = index + 1;
        else {
            const char* text;
            switch (type) {
            case LOCALE_ILANGUAGE: text = entry.id; break;
            case LOCALE_SABBREVLANGNAME: text = entry.language_abbreviation; break;
            case LOCALE_SABBREVCTRYNAME: text = entry.country_abbreviation; break;
            case LOCALE_IDEFAULTCODEPAGE: text = entry.oem_page; break;
            case LOCALE_IDEFAULTANSICODEPAGE: text = entry.ansi_page; break;
            case LOCALE_SENGLANGUAGE: text = entry.language; break;
            case LOCALE_SENGCOUNTRY: text = entry.country; break;
            default: return GetLocaleInfoA(id, type, output, capacity);
            }
            const auto length = std::strlen(text);
            const auto limit = static_cast<std::size_t>(capacity - 1);
            const auto copied = length < limit ? length : limit;
            std::memcpy(output, text, copied);
            std::memset(output + copied, 0, capacity - copied);
            return 1;
        }
    }
    return GetLocaleInfoA(id, type, output, capacity);
}

decltype(&GetLocaleInfoA) qualifier_locale_info_100c7f70;

// 100905A6.
void select_qualifier_locale_info() {
    if (!qualifier_locale_info_100c7f70) {
        OSVERSIONINFOA version{};
        version.dwOSVersionInfoSize = sizeof(version);
        qualifier_locale_info_100c7f70 = GetVersionExA(&version) && version.dwPlatformId == VER_PLATFORM_WIN32_NT
            ? GetLocaleInfoA : legacy_locale_info;
    }
}

// 100906C2 and 100906FB.
LCID parse_locale_id(const char* text) {
    LCID result = 0;
    for (int c; (c = static_cast<signed char>(*text++)) != 0;) {
        if (c >= 'a' && c <= 'f') c -= 'a' - '0' - 10;
        else if (c >= 'A' && c <= 'F') c -= 'A' - '0' - 10;
        result = (result << 4) + (c - '0');
    }
    return result;
}

std::size_t language_prefix_length(const char* language) {
    const auto* end = language;
    while ((*end >= 'A' && *end <= 'Z') || (*end >= 'a' && *end <= 'z')) ++end;
    return end - language;
}

// 10092F40 / 10087D1F. The qualifier runs under locale lock 0x13.
bool equal_language_prefix(const char* language, const char* name, std::size_t count) {
    const auto ctype_locale = dxg_crt_ctype_locale_100c7f14;
    const auto lower = [ctype_locale](unsigned char value) -> unsigned {
        if (!ctype_locale) return value >= 'A' && value <= 'Z' ? value + ('a' - 'A') : value;
        if (!(dxg_crt_character_classes_100b1e70[value] & C1_UPPER)) return value;
        const char input = static_cast<char>(value);
        unsigned char output[3];
        const auto length = dxg_crt_map_string_10090778(ctype_locale, LCMAP_LOWERCASE,
            &input, 1, reinterpret_cast<char*>(output), sizeof(output), 0, 1);
        if (!length) return value;
        return length == 1 ? output[0] : output[0] | (output[1] << 8);
    };
    while (count--) {
        const auto left = static_cast<unsigned char>(*language++);
        const auto right = static_cast<unsigned char>(*name++);
        if (!left || !right) return left == right;
        if (lower(left) != lower(right)) return false;
    }
    return true;
}

// 10090525. These LANGIDs cannot supply a country by themselves.
bool is_default_country(LCID locale) {
    constexpr WORD exclusions_100b4974[]{0x0c0c, 0x0c1a, 0x1007, 0x0436, 0x080c,
        0x042d, 0x0403, 0x100c, 0x0810, 0x081d};
    for (const auto excluded : exclusions_100b4974)
        if (LANGIDFROMLCID(locale) == excluded) return false;
    return true;
}

// 10090544. Read the primary language's default before accepting a fallback.
bool is_default_language(LCID locale, bool require_primary_default) {
    char id[0x78];
    const auto primary_default = MAKELANGID(PRIMARYLANGID(locale), SUBLANG_DEFAULT);
    return qualifier_locale_info_100c7f70(primary_default, LOCALE_ILANGUAGE, id, sizeof(id)) &&
        (!require_primary_default || parse_locale_id(id) == locale);
}

enum LocaleMatch : unsigned {
    country_default = 0x01, country_prefix = 0x02, complete_match = 0x04,
    usable_language = 0x100, exact_language = 0x200,
};

struct LocaleQualification {
    const char* language;
    const char* country;
    LCTYPE language_field = 0;
    LCTYPE country_field = 0;
    std::size_t language_prefix = 0;
    bool bare_language = false;
    unsigned matches = 0;
    LCID language_id = 0;
    LCID country_id = 0;

    bool matches_language_prefix(const char* name) const {
        return language_prefix && equal_language_prefix(language, name, language_prefix);
    }

    BOOL select_both(LCID id) {
        matches |= complete_match;
        language_id = country_id = id;
        return FALSE;
    }
};

// EnumSystemLocalesA has no context argument and runs synchronously under the locale lock.
LocaleQualification* active_qualification;

// 100900D1. Prefer an exact pair, then a language prefix in the country,
// then the country's default. A split pair also needs an exact language hit.
BOOL CALLBACK qualify_language_country(char* locale_id) {
    auto& state = *active_qualification;
    const auto id = parse_locale_id(locale_id);
    char name[0x78];
    if (!qualifier_locale_info_100c7f70(id, state.country_field, name, sizeof(name))) {
        state.matches = 0;
        return TRUE;
    }
    if (!dxg_crt_compare_case_10087be0(state.country, name)) {
        if (!qualifier_locale_info_100c7f70(id, state.language_field, name, sizeof(name))) {
            state.matches = 0;
            return TRUE;
        }
        if (!dxg_crt_compare_case_10087be0(state.language, name)) {
            state.matches |= usable_language | exact_language;
            return state.select_both(id);
        }
        if (!(state.matches & country_prefix)) {
            if (state.matches_language_prefix(name)) {
                state.matches |= country_prefix;
                state.country_id = id;
                if (state.bare_language) state.language_id = id;
            } else if (!(state.matches & country_default) && is_default_country(id)) {
                state.matches |= country_default;
                state.country_id = id;
            }
        }
    }
    constexpr auto language_match = usable_language | exact_language;
    if ((state.matches & language_match) == language_match) return TRUE;
    if (!qualifier_locale_info_100c7f70(id, state.language_field, name, sizeof(name))) {
        state.matches = 0;
        return TRUE;
    }
    const bool exact = !dxg_crt_compare_case_10087be0(state.language, name);
    if (exact) {
        state.matches |= exact_language;
        if (state.bare_language && !is_default_language(id, true)) return TRUE;
    } else if (state.language_field == LOCALE_SABBREVLANGNAME || !state.matches_language_prefix(name) ||
               !is_default_language(id, false)) {
        return TRUE;
    }
    state.matches |= usable_language;
    if (!state.language_id) state.language_id = id;
    return TRUE;
}

// 1009032B and 1009041F.
BOOL CALLBACK qualify_language(char* locale_id) {
    auto& state = *active_qualification;
    const auto id = parse_locale_id(locale_id);
    char name[0x78];
    if (!qualifier_locale_info_100c7f70(id, state.language_field, name, sizeof(name))) {
        state.matches = 0;
        return TRUE;
    }
    const bool exact = !dxg_crt_compare_case_10087be0(state.language, name);
    const bool abbreviated = state.language_field == LOCALE_SABBREVLANGNAME;
    if (exact && abbreviated) return state.select_both(id);
    if (!abbreviated && (exact || state.matches_language_prefix(name)) &&
        is_default_language(id, exact && state.bare_language)) return state.select_both(id);
    return TRUE;
}

BOOL CALLBACK qualify_country(char* locale_id) {
    auto& state = *active_qualification;
    const auto id = parse_locale_id(locale_id);
    char name[0x78];
    if (!qualifier_locale_info_100c7f70(id, state.country_field, name, sizeof(name))) {
        state.matches = 0;
        return TRUE;
    }
    if (!dxg_crt_compare_case_10087be0(state.country, name) && is_default_country(id))
        return state.select_both(id);
    return TRUE;
}

// 1009004A, 100902D5, 100903E8, and 100904A5.
bool resolve_locale_ids(LocaleQualification& state) {
    const auto language_length = std::strlen(state.language);
    const bool has_language = language_length != 0;
    const bool has_country = *state.country != '\0';
    if (!has_language && !has_country) {
        state.language_id = state.country_id = GetUserDefaultLCID();
        return true;
    }
    state.language_field = language_length == 3 ? LOCALE_SABBREVLANGNAME : LOCALE_SENGLANGUAGE;
    state.country_field = std::strlen(state.country) == 3 ? LOCALE_SABBREVCTRYNAME : LOCALE_SENGCOUNTRY;
    state.language_prefix = language_length == 3 ? 2 : language_prefix_length(state.language);
    state.bare_language = state.language_prefix == language_length;
    active_qualification = &state;
    EnumSystemLocalesA(has_language ? (has_country ? qualify_language_country : qualify_language) : qualify_country,
        LCID_INSTALLED);
    active_qualification = nullptr;
    if (has_language && has_country) {
        constexpr auto language_match = usable_language | exact_language;
        return (state.matches & language_match) == language_match &&
            (state.matches & (complete_match | country_prefix | country_default));
    }
    return (state.matches & complete_match) != 0;
}

// 100904BF. Page keywords are case sensitive.
std::int32_t resolve_locale_page(LCID country, const char* text) {
    LCTYPE page_field = 0;
    if (!*text || !std::strcmp(text, "ACP")) page_field = LOCALE_IDEFAULTANSICODEPAGE;
    else if (!std::strcmp(text, "OCP")) page_field = LOCALE_IDEFAULTCODEPAGE;
    char page[8];
    if (page_field) {
        if (!qualifier_locale_info_100c7f70(country, page_field, page, sizeof(page))) return 0;
        text = page;
    }
    return dxg_crt_parse_decimal_100873b1(text);
}

// 10092EAC. Both the input and the NLS page field allow seven characters.
void write_locale_page(char* text, std::int32_t page) {
    std::uint32_t value = static_cast<std::uint32_t>(page);
    if (page < 0) {
        *text++ = '-';
        value = 0u - value;
    }
    auto* end = text;
    do {
        *end++ = static_cast<char>('0' + value % 10);
        value /= 10;
    } while (value);
    *end = '\0';
    for (--end; text < end; ++text, --end) {
        const auto digit = *text;
        *text = *end;
        *end = digit;
    }
}

LCID locale_handle(int category) {
    return category == ctype ? dxg_crt_ctype_locale_100c7f14 : category_handles_100c7f0c[category];
}

void set_locale_handle(int category, LCID handle) {
    if (category == ctype) dxg_crt_ctype_locale_100c7f14 = handle;
    else category_handles_100c7f0c[category] = handle;
}

char* allocate_text(std::size_t length) {
    return static_cast<char*>(dxg_crt_allocate_10088075(static_cast<std::uint32_t>(length)));
}

// 10093CD7 and 10093DEA. Each wrapper probes the wide entry independently.
int locale_info_mode(int& mode) {
    if (!mode) {
        if (GetLocaleInfoW(0, LOCALE_ILANGUAGE, nullptr, 0)) mode = 1;
        else if (GetLocaleInfoA(0, LOCALE_ILANGUAGE, nullptr, 0)) mode = 2;
    }
    return mode;
}

int narrow_locale_info(LCID id, LCTYPE type, char* destination, int capacity) {
    static int mode_100c8080;
    const int mode = locale_info_mode(mode_100c8080);
    if (mode == 2) return GetLocaleInfoA(id, type, destination, capacity);
    if (mode != 1) return 0;
    const auto page = dxg_crt_locale_page_100c7f24;
    const int length = GetLocaleInfoW(id, type, nullptr, 0);
    if (!length) return 0;
    wchar_t* text;
    __try { text = static_cast<wchar_t*>(_alloca(length * sizeof(*text))); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!GetLocaleInfoW(id, type, text, length)) return 0;
    return WideCharToMultiByte(page, WC_COMPOSITECHECK | WC_SEPCHARS, text, -1,
        capacity ? destination : nullptr, capacity, nullptr, nullptr);
}

int wide_locale_info(LCID id, LCTYPE type, wchar_t* destination, int capacity) {
    static int mode_100c807c;
    const int mode = locale_info_mode(mode_100c807c);
    if (mode == 1) return GetLocaleInfoW(id, type, destination, capacity);
    if (mode != 2) return 0;
    const auto page = dxg_crt_locale_page_100c7f24;
    const int length = GetLocaleInfoA(id, type, nullptr, 0);
    if (!length) return 0;
    char* text;
    __try { text = static_cast<char*>(_alloca(length)); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    if (!GetLocaleInfoA(id, type, text, length)) return 0;
    return MultiByteToWideChar(page, MB_PRECOMPOSED, text, -1,
        capacity ? destination : nullptr, capacity);
}

// 10092BAF, string mode. Large fields use a second temporary heap block.
int read_locale_string(LCID id, LCTYPE type, char*& destination) {
    char small[128];
    char* text = small;
    int length = narrow_locale_info(id, type, text, sizeof(small));
    if (!length) {
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER) return -1;
        length = narrow_locale_info(id, type, nullptr, 0);
        if (!length) return -1;
        text = allocate_text(length);
        if (!text) return -1;
        length = narrow_locale_info(id, type, text, length);
    }
    if (length) {
        destination = allocate_text(length);
        if (destination) std::memcpy(destination, text, length);
    }
    if (text != small) dxg_crt_free_10087447(text);
    return length && destination ? 0 : -1;
}

// 10092BAF, byte mode. The native loop clears the result on each iteration.
int read_locale_byte(LCID id, LCTYPE type, std::uint8_t& destination) {
    static wchar_t text_100c7fac[4];
    if (!wide_locale_info(id, type, text_100c7fac, 4)) return -1;
    for (const auto character : text_100c7fac) {
        destination = 0;
        const auto byte = static_cast<std::uint8_t>(character);
        if (!(dxg_crt_character_classes_100b1e70[byte] & C1_DIGIT)) break;
        destination = byte - '0';
    }
    return 0;
}

// 10092CE7. The ANSI fallback must produce one class per input wide character.
BOOL wide_character_classes(const wchar_t* text, int count, WORD* classes) {
    static int mode_100c7fb8;
    if (!mode_100c7fb8) {
        WORD probe;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &probe)) mode_100c7fb8 = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &probe)) mode_100c7fb8 = 2;
    }
    if (mode_100c7fb8 == 1) return GetStringTypeW(CT_CTYPE1, text, count, classes);
    if (mode_100c7fb8 != 2) return FALSE;
    const auto page = dxg_crt_locale_page_100c7f24;
    constexpr DWORD flags = WC_COMPOSITECHECK | WC_SEPCHARS;
    const int length = WideCharToMultiByte(page, flags, text, count, nullptr, 0, nullptr, nullptr);
    if (!length) return FALSE;
    char* encoded;
    __try {
        encoded = static_cast<char*>(_alloca(length));
        std::memset(encoded, 0, length);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return FALSE; }
    if (!WideCharToMultiByte(page, flags, text, count, encoded, length, nullptr, nullptr)) return FALSE;
    WORD* converted;
    __try { converted = static_cast<WORD*>(_alloca((length + 1) * sizeof(*converted))); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return FALSE; }
    if (count > length) return FALSE;
    converted[count - 1] = converted[count] = 0xffff;
    const auto result = GetStringTypeA(dxg_crt_ctype_locale_100c7f14, CT_CTYPE1, encoded, length, converted);
    if (converted[count - 1] == 0xffff || converted[count] != 0xffff) return FALSE;
    std::memcpy(classes, converted, count * sizeof(*classes));
    return result;
}

// 1008F7E6. The narrow and wide tables share the C table at startup.
int __cdecl initialize_ctype() {
    static const auto default_classes = dxg_crt_character_classes_100b1e70;
    static WORD* owned_narrow_100c7f04;
    static WORD* owned_wide_100c7f08;
    static const volatile std::uint16_t* volatile wide_classes_100b1e74 = default_classes;
    if (!locale_handle(ctype)) {
        dxg_crt_character_classes_100b1e70 = default_classes;
        wide_classes_100b1e74 = default_classes;
        dxg_crt_free_10087447(owned_narrow_100c7f04);
        dxg_crt_free_10087447(owned_wide_100c7f08);
        owned_narrow_100c7f04 = owned_wide_100c7f08 = nullptr;
        return 0;
    }
    if (!dxg_crt_locale_page_100c7f24) {
        std::uint8_t page = 0;
        if (read_locale_byte(category_ids_100c7f2c[ctype].language, LOCALE_IDEFAULTANSICODEPAGE, page)) return 1;
        dxg_crt_locale_page_100c7f24 = page;
    }
    auto* narrow = static_cast<WORD*>(dxg_crt_allocate_10088075(0x202));
    auto* wide = static_cast<WORD*>(dxg_crt_allocate_10088075(0x202));
    auto* bytes = allocate_text(0x101);
    auto* words = static_cast<wchar_t*>(dxg_crt_allocate_10088075(0x202));
    const bool ready = [&] {
        if (!narrow || !wide || !bytes || !words) return false;
        for (int i = 0; i < 256; ++i) bytes[i] = static_cast<char>(i);
        CPINFO info;
        if (!GetCPInfo(dxg_crt_locale_page_100c7f24, &info) || info.MaxCharSize > 2) return false;
        dxg_crt_character_width_100b207c = static_cast<WORD>(info.MaxCharSize);
        if (info.MaxCharSize > 1) {
            for (auto* pair = info.LeadByte; pair[0] && pair[1]; pair += 2)
                for (int i = pair[0]; i <= pair[1]; ++i) bytes[i] = 0;
        }
        if (!dxg_crt_string_type_10091829(CT_CTYPE1, bytes, 256, narrow + 1, 0, 0, 0)) return false;
        narrow[0] = 0;
        for (int i = 0; i < 256; ++i) words[i] = static_cast<wchar_t>(i);
        if (!wide_character_classes(words, 256, wide + 1)) return false;
        wide[0] = 0;
        if (info.MaxCharSize > 1) {
            for (auto* pair = info.LeadByte; pair[0] && pair[1]; pair += 2)
                for (int i = pair[0]; i <= pair[1]; ++i) narrow[i + 1] = 0x8000;
        }
        return true;
    }();
    if (ready) {
        wide_classes_100b1e74 = wide + 1;
        dxg_crt_character_classes_100b1e70 = narrow + 1;
        dxg_crt_free_10087447(owned_narrow_100c7f04);
        owned_narrow_100c7f04 = narrow;
        dxg_crt_free_10087447(owned_wide_100c7f08);
        owned_wide_100c7f08 = wide;
    } else {
        dxg_crt_free_10087447(narrow);
        dxg_crt_free_10087447(wide);
    }
    dxg_crt_free_10087447(bytes);
    dxg_crt_free_10087447(words);
    return ready ? 0 : 1;
}

struct LocaleConversion {
    char* numeric[3];
    char* monetary[7];
    std::uint8_t monetary_flags[8];
};
static_assert(sizeof(LocaleConversion) == 0x30);
static_assert(offsetof(LocaleConversion, monetary_flags) == 0x28);

char empty_locale_field_100c7fb4[] = "";
char c_decimal_100b5028[] = ".";
LocaleConversion c_conversion_100b5030{
    {c_decimal_100b5028, empty_locale_field_100c7fb4, empty_locale_field_100c7fb4},
    {empty_locale_field_100c7fb4, empty_locale_field_100c7fb4, empty_locale_field_100c7fb4,
     empty_locale_field_100c7fb4, empty_locale_field_100c7fb4, empty_locale_field_100c7fb4,
     empty_locale_field_100c7fb4},
    {127, 127, 127, 127, 127, 127, 127, 127},
};
LocaleConversion* conversion_100b5060 = &c_conversion_100b5030;
LocaleConversion* owned_monetary_100c7f00;
char* numeric_fields_100c7ef4[3];
volatile int decimal_width_100b2084 = 1;

// 1008F761. Remove semicolons and convert the remaining ASCII digits in place.
void decode_grouping(char* grouping) {
    if (!grouping) return;
    auto* out = grouping;
    for (const char* in = grouping; *in; ++in) {
        if (*in != ';') *out++ = (*in >= '0' && *in <= '9') ? *in - '0' : *in;
    }
    *out = '\0';
}

// 1008F39F. The C reset allocates each field separately after releasing the staging strings.
int __cdecl initialize_numeric() {
    auto& active = conversion_100b5060->numeric;
    if (!locale_handle(numeric)) {
        for (auto*& field : numeric_fields_100c7ef4) {
            dxg_crt_free_10087447(field);
            field = nullptr;
        }
        for (unsigned i = 0; i < 3; ++i) {
            active[i] = allocate_text(2);
            if (!active[i]) return -1;
            if (i == 0) std::memcpy(active[i], ".", 2);
            else active[i][0] = '\0';
        }
    } else {
        constexpr LCTYPE fields[]{LOCALE_SDECIMAL, LOCALE_STHOUSAND, LOCALE_SGROUPING};
        const auto country = category_ids_100c7f2c[numeric].country;
        int error = 0;
        for (unsigned i = 0; i < 3; ++i)
            error |= read_locale_string(country, fields[i], numeric_fields_100c7ef4[i]);
        decode_grouping(numeric_fields_100c7ef4[2]);
        if (error) {
            for (auto*& field : numeric_fields_100c7ef4) {
                dxg_crt_free_10087447(field);
                field = nullptr;
            }
            return -1;
        }
        if (active[0] != c_decimal_100b5028)
            for (auto* field : active) dxg_crt_free_10087447(field);
        std::memcpy(active, numeric_fields_100c7ef4, sizeof(active));
    }
    decimal_width_100b2084 = 1;
    dxg_crt_decimal_point_100b2080 = active[0][0];
    return 0;
}

// 1008F63F and 1008F798. Monetary storage never owns the numeric string pointers.
int read_monetary_fields(LocaleConversion& result) {
    constexpr LCTYPE strings[]{LOCALE_SINTLSYMBOL, LOCALE_SCURRENCY, LOCALE_SMONDECIMALSEP,
        LOCALE_SMONTHOUSANDSEP, LOCALE_SMONGROUPING, LOCALE_SPOSITIVESIGN, LOCALE_SNEGATIVESIGN};
    constexpr LCTYPE flags[]{LOCALE_IINTLCURRDIGITS, LOCALE_ICURRDIGITS, LOCALE_IPOSSYMPRECEDES,
        LOCALE_IPOSSEPBYSPACE, LOCALE_INEGSYMPRECEDES, LOCALE_INEGSEPBYSPACE,
        LOCALE_IPOSSIGNPOSN, LOCALE_INEGSIGNPOSN};
    const auto country = category_ids_100c7f2c[monetary].country;
    int error = 0;
    for (unsigned i = 0; i < 7; ++i) {
        error |= read_locale_string(country, strings[i], result.monetary[i]);
        if (i == 4) decode_grouping(result.monetary[i]);
    }
    for (unsigned i = 0; i < 8; ++i)
        error |= read_locale_byte(country, flags[i], result.monetary_flags[i]);
    return error;
}

void release_monetary(LocaleConversion* conversion) {
    if (conversion && conversion->monetary[0] != empty_locale_field_100c7fb4)
        for (auto* field : conversion->monetary) dxg_crt_free_10087447(field);
    dxg_crt_free_10087447(conversion);
}

// 1008F574. Carry the active numeric strings across monetary replacement.
int __cdecl initialize_monetary() {
    auto* next = &c_conversion_100b5030;
    LocaleConversion* owned = nullptr;
    if (locale_handle(monetary)) {
        owned = static_cast<LocaleConversion*>(dxg_crt_calloc_100881af(1, sizeof(LocaleConversion)));
        if (!owned) return 1;
        if (read_monetary_fields(*owned)) {
            release_monetary(owned);
            return 1;
        }
        next = owned;
    }
    if (next != conversion_100b5060)
        std::memcpy(next->numeric, conversion_100b5060->numeric, sizeof(next->numeric));
    conversion_100b5060 = next;
    release_monetary(owned_monetary_100c7f00);
    owned_monetary_100c7f00 = owned;
    return 0;
}

struct TimeLocale {
    const char* fields[43];
};
static_assert(sizeof(TimeLocale) == 0xac);
constexpr TimeLocale c_time_100b4f78{{
    "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat",
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday",
    "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec",
    "January", "February", "March", "April", "May", "June", "July", "August", "September",
    "October", "November", "December", "AM", "PM", "M/d/yy", "dddd, MMMM dd, yyyy", "H:mm:ss",
}};
const TimeLocale* volatile active_time_100b4f70 = &c_time_100b4f78;
TimeLocale* owned_time_100c7ef0;

// 1008EEC1. Windows lists Monday first, but the CRT stores Sunday first.
int read_time_fields(TimeLocale& result) {
    constexpr LCTYPE fields[]{
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30,
        0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
        0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43,
        LOCALE_S1159, LOCALE_S2359, LOCALE_SSHORTDATE, LOCALE_SLONGDATE, LOCALE_STIMEFORMAT,
    };
    const auto& id = category_ids_100c7f2c[time];
    int error = 0;
    for (unsigned i = 0; i < 43; ++i) {
        const unsigned index = i < 6 ? i + 1 : i == 6 ? 0 : i < 13 ? i + 1 : i == 13 ? 7 : i;
        char* value = nullptr;
        error |= read_locale_string(i < 40 ? id.language : id.country, fields[i], value);
        result.fields[index] = value;
    }
    return error;
}

// 1008F20F.
void release_time(TimeLocale* data) {
    if (data)
        for (const auto* field : data->fields) dxg_crt_free_10087447(const_cast<char*>(field));
    dxg_crt_free_10087447(data);
}

// 1008EE30.
int __cdecl initialize_time() {
    TimeLocale* next = nullptr;
    if (locale_handle(time)) {
        next = static_cast<TimeLocale*>(dxg_crt_calloc_100881af(1, sizeof(TimeLocale)));
        if (!next) return 1;
        if (read_time_fields(*next)) {
            release_time(next);
            return 1;
        }
    }
    active_time_100b4f70 = next ? next : &c_time_100b4f78;
    release_time(owned_time_100c7ef0);
    owned_time_100c7ef0 = next;
    return 0;
}

int __cdecl initialize_collate() { return 0; } // 1008FA2B

struct Category {
    const char* name;
    char* current;
    int (__cdecl* initialize)();
};
static_assert(sizeof(Category) == 0x0c);
Category categories_100b1d60[category_count]{
    {"LC_ALL", nullptr, initialize_collate}, {"LC_COLLATE", c_locale, initialize_collate},
    {"LC_CTYPE", c_locale, initialize_ctype}, {"LC_MONETARY", c_locale, initialize_monetary},
    {"LC_NUMERIC", c_locale, initialize_numeric}, {"LC_TIME", c_locale, initialize_time},
};

// 10087AB2. A leading dot can specify a code page without a language.
bool split_expression(const char* expression, DxgLocaleParts& parts) {
    parts = {};
    if (!*expression) return true;
    if (*expression == '.' && expression[1]) {
        const auto length = std::strlen(expression + 1);
        if (length >= sizeof(parts.page)) return false;
        std::memcpy(parts.page, expression + 1, length);
        return true;
    }
    char* const fields[]{parts.language, parts.country, parts.page};
    constexpr std::size_t sizes[]{sizeof(parts.language), sizeof(parts.country), sizeof(parts.page)};
    for (unsigned i = 0; i < 3; ++i) {
        const auto length = std::strcspn(expression, "_.,");
        const char delimiter = expression[length];
        if (!length || length >= sizes[i]) return false;
        if ((i == 0 && delimiter == '.') || (i == 1 && delimiter == '_') ||
            (i == 2 && delimiter && delimiter != ',')) return false;
        std::memcpy(fields[i], expression, length);
        if (!delimiter || delimiter == ',') return true;
        expression += length + 1;
    }
    return false;
}

// 10087975 and 10087B7E. Cache both a nonempty request and its qualified spelling.
bool expand_locale(const char* expression, char* output, DxgLocaleId* id, UINT* page) {
    if (!expression) return false;
    if (std::strcmp(expression, "C") == 0) {
        std::memcpy(output, "C", 2);
        if (id) *id = {};
        if (page) *page = 0;
        return true;
    }
    if (std::strcmp(expression, last_expansion_100b1cdc) != 0 &&
        std::strcmp(expression, last_expression_100b1c58) != 0) {
        DxgLocaleParts parts;
        if (!split_expression(expression, parts) ||
            !dxg_crt_qualify_locale_1008fe75(&parts, &last_id_100c7d6c, &parts)) return false;
        last_page_100c7d74 = last_id_100c7d6c.page;
        const auto language = std::strlen(parts.language);
        const auto country = std::strlen(parts.country);
        const auto code_page = std::strlen(parts.page);
        if (language + (country ? country + 1 : 0) + (code_page ? code_page + 1 : 0) >= cache_size ||
            std::strlen(expression) >= cache_size) return false;
        auto* next = last_expansion_100b1cdc;
        std::memcpy(next, parts.language, language);
        next += language;
        if (country) {
            *next++ = '_';
            std::memcpy(next, parts.country, country);
            next += country;
        }
        if (code_page) {
            *next++ = '.';
            std::memcpy(next, parts.page, code_page);
            next += code_page;
        }
        *next = '\0';
        std::strcpy(last_expression_100b1c58, *expression ? expression : last_expansion_100b1cdc);
    }
    if (id) *id = last_id_100c7d6c;
    if (page) *page = last_page_100c7d74;
    std::strcpy(output, last_expansion_100b1cdc);
    return true;
}

// 100877A1. Install metadata before the category initializer runs.
char* set_category(int category, const char* expression) {
    char expanded[cache_size];
    DxgLocaleId id;
    UINT page;
    if (!expand_locale(expression, expanded, &id, &page)) return nullptr;
    const auto length = std::strlen(expanded) + 1;
    auto* next = allocate_text(length);
    if (!next) return nullptr;
    auto& entry = categories_100b1d60[category];
    auto* const previous = entry.current;
    const auto previous_handle = locale_handle(category);
    const auto previous_page = dxg_crt_locale_page_100c7f24;
    std::memcpy(next, expanded, length);
    entry.current = next;
    set_locale_handle(category, id.language);
    category_ids_100c7f2c[category] = id;
    if (category == ctype) dxg_crt_locale_page_100c7f24 = page;
    if (category == collate) collate_page_100c7f28 = page;
    if (entry.initialize()) {
        // The native failure path restores the name, handle, and CTYPE page only.
        entry.current = previous;
        dxg_crt_free_10087447(next);
        set_locale_handle(category, previous_handle);
        dxg_crt_locale_page_100c7f24 = previous_page;
        return nullptr;
    }
    if (previous != c_locale) dxg_crt_free_10087447(previous);
    return next;
}

// 100878BC. Uniform categories return the CTYPE string, not the aggregate buffer.
char* query_all() {
    auto*& aggregate = categories_100b1d60[all].current;
    if (!aggregate) {
        aggregate = allocate_text(0x351);
        if (!aggregate) return nullptr;
    }
    auto* out = aggregate;
    bool uniform = true;
    for (int i = collate; i < category_count; ++i) {
        const auto& category = categories_100b1d60[i];
        if (i != collate) {
            *out++ = ';';
            if (std::strcmp(categories_100b1d60[i - 1].current, category.current) != 0) uniform = false;
        }
        const auto name_length = std::strlen(category.name);
        std::memcpy(out, category.name, name_length);
        out += name_length;
        *out++ = '=';
        const auto value_length = std::strlen(category.current);
        std::memcpy(out, category.current, value_length);
        out += value_length;
    }
    *out = '\0';
    if (!uniform) return aggregate;
    dxg_crt_free_10087447(aggregate);
    aggregate = nullptr;
    return categories_100b1d60[ctype].current;
}

// 100875DA. Ignore unknown categories; malformed syntax does not undo prior updates.
char* set_composite(const char* expression) {
    bool changed = false;
    do {
        const auto* separator = std::strpbrk(expression, "=;");
        if (!separator || separator == expression || *separator == ';') return nullptr;
        const auto name_length = static_cast<std::size_t>(separator - expression);
        const auto* value = separator + 1;
        const auto length = std::strcspn(value, ";");
        if (!length && *value != ';') return nullptr;
        for (int i = collate; i < category_count; ++i) {
            const auto* const name = categories_100b1d60[i].name;
            if (std::strlen(name) == name_length && !std::memcmp(name, expression, name_length)) {
                char text[cache_size];
                if (length < sizeof(text)) {
                    std::memcpy(text, value, length);
                    text[length] = '\0';
                    if (set_category(i, text)) changed = true;
                }
                break;
            }
        }
        expression = value + length;
        if (!*expression) break;
    } while (*++expression);
    return changed ? query_all() : nullptr;
}

// 100876F8. An already-matching category counts as a success.
char* set_all(const char* expression) {
    char expanded[cache_size];
    if (!expand_locale(expression, expanded, nullptr, nullptr)) return nullptr;
    bool any_succeeded = false;
    bool all_succeeded = true;
    for (int i = collate; i < category_count; ++i) {
        if (std::strcmp(expanded, categories_100b1d60[i].current) == 0 || set_category(i, expanded))
            any_succeeded = true;
        else all_succeeded = false;
    }
    if (!any_succeeded) return nullptr;
    auto* result = query_all();
    if (all_succeeded) {
        auto*& aggregate = categories_100b1d60[all].current;
        dxg_crt_free_10087447(aggregate);
        aggregate = nullptr;
    }
    return result;
}

} // namespace

// 100873B1, also reached through 1008743C.
std::int32_t __cdecl dxg_crt_parse_decimal_100873b1(const char* text) {
    while (dxg_crt_has_class(static_cast<unsigned char>(*text), C1_SPACE)) ++text;
    const bool negative = *text == '-';
    if (negative || *text == '+') ++text;
    std::uint32_t result = 0;
    for (auto digit = static_cast<unsigned char>(*text); dxg_crt_has_class(digit, C1_DIGIT);
         digit = static_cast<unsigned char>(*++text)) result = result * 10 + digit - '0';
    return static_cast<std::int32_t>(negative ? 0u - result : result);
}

// 1008FE75. IDs are written before the optional names and survive a name lookup failure.
int __cdecl dxg_crt_qualify_locale_1008fe75(const DxgLocaleParts* input, DxgLocaleId* ids, DxgLocaleParts* names) {
    select_qualifier_locale_info();
    if (!input) return 0;
    LocaleQualification state{
        resolve_alias(language_aliases_100b4a40, input->language),
        resolve_alias(country_aliases_100b4988, input->country),
    };
    if (!resolve_locale_ids(state)) return 0;
    const auto page = resolve_locale_page(state.country_id, input->page);
    if (!page || !IsValidCodePage(static_cast<WORD>(page)) || !IsValidLocale(state.language_id, LCID_INSTALLED))
        return 0;
    if (ids) *ids = {static_cast<WORD>(state.language_id), static_cast<WORD>(state.country_id), static_cast<WORD>(page)};
    if (names) {
        if (!qualifier_locale_info_100c7f70(state.language_id, LOCALE_SENGLANGUAGE, names->language, sizeof(names->language)))
            return 0;
        if (!qualifier_locale_info_100c7f70(state.country_id, LOCALE_SENGCOUNTRY, names->country, sizeof(names->country)))
            return 0;
        write_locale_page(names->page, page);
    }
    return 1;
}

// 1008755B–100877A0. Release lock 0x13 before dropping the writer count.
char* __cdecl dxg_crt_set_locale_1008755b(int category, const char* expression) {
    if (category < all || category >= category_count) return nullptr;
    dxg_crt_lock_1008b1f1(locale_lock);
    InterlockedIncrement(&dxg_crt_locale_gate_100e18c4);
    while (dxg_crt_locale_users_100e18c8 != 0) Sleep(1);
    char* result;
    if (category != all)
        result = expression ? set_category(category, expression) : categories_100b1d60[category].current;
    else if (!expression) result = query_all();
    else if (std::strncmp(expression, "LC_", 3) == 0) result = set_composite(expression);
    else result = set_all(expression);
    dxg_crt_unlock_1008b252(locale_lock);
    InterlockedDecrement(&dxg_crt_locale_gate_100e18c4);
    return result;
}

} // namespace nr::graphics
