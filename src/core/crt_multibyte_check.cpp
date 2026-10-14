#include "crt_multibyte.h"
#include "crt_arguments.h"
#include "crt_scan.h"
#include "network/crt_thread.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_multibyte() {
    const auto saved_error = GetLastError();
    auto* thread = get_thread_data_006cfaf9();
    const auto saved_thread = *thread;
    const auto saved_default = crt_multibyte_default_00f9f550;
    const auto saved_codepage = crt_multibyte_codepage_00fae910;
    const auto saved_active = crt_multibyte_active_00fae92c;
    const auto saved_lcid = crt_multibyte_lcid_00faeb44;
    const auto saved_ready = crt_multibyte_initialized_00fafca8;
    const auto saved_map = locale_map_api_00f9f3c0;
    const auto saved_type = locale_type_api_00f9f558;
    std::uint32_t saved_fullwidth[3];
    std::uint8_t saved_types[257], saved_case[256];
    std::memcpy(saved_fullwidth, crt_multibyte_fullwidth_00fae920, sizeof(saved_fullwidth));
    std::memcpy(saved_types, crt_multibyte_type_00faea40, sizeof(saved_types));
    std::memcpy(saved_case, crt_multibyte_case_00fae940, sizeof(saved_case));
    assert(saved_ready == 0);
    assert(crt_resolve_multibyte_codepage_006d617e(-2) == static_cast<std::int32_t>(GetOEMCP()));
    assert(crt_multibyte_default_00f9f550 == 1);
    assert(crt_resolve_multibyte_codepage_006d617e(-3) == static_cast<std::int32_t>(GetACP()));
    assert(crt_resolve_multibyte_codepage_006d617e(-4) == static_cast<std::int32_t>(locale_codepage_00f9f3b8));
    assert(crt_resolve_multibyte_codepage_006d617e(1252) == 1252 && crt_multibyte_default_00f9f550 == 0);
    const std::int32_t pages[] = {932, 936, 949, 950, 0, 1252};
    const std::int32_t locales[] = {0x411, 0x804, 0x412, 0x404, 0, 0};
    for (unsigned i = 0; i < 6; ++i) assert(crt_multibyte_locale_006d61c8(pages[i]) == locales[i]);
    crt_reset_multibyte_006d61fb();
    assert(crt_multibyte_codepage_00fae910 == 0 && crt_multibyte_active_00fae92c == 0 && crt_multibyte_lcid_00faeb44 == 0);
    for (const auto value : crt_multibyte_fullwidth_00fae920) assert(value == 0);
    for (const auto value : crt_multibyte_type_00faea40) assert(value == 0);
    crt_initialize_multibyte_006d63b9();
    assert(crt_multibyte_initialized_00fafca8 == 1 && crt_multibyte_codepage_00fae910 == GetACP());
    std::uint8_t initialized_types[257], initialized_case[256];
    std::memcpy(initialized_types, crt_multibyte_type_00faea40, sizeof(initialized_types));
    std::memcpy(initialized_case, crt_multibyte_case_00fae940, sizeof(initialized_case));
    crt_initialize_multibyte_006d63b9();
    assert(std::memcmp(initialized_types, crt_multibyte_type_00faea40, sizeof(initialized_types)) == 0);
    assert(std::memcmp(initialized_case, crt_multibyte_case_00fae940, sizeof(initialized_case)) == 0);
    check_crt_arguments();
    check_crt_environment_vector();
    const auto saved_locale = locale_identifier_00f9f3a8;
    const auto saved_locale_codepage = locale_codepage_00f9f3b8;
    const auto saved_width = multibyte_width_0075d45c;
    auto* saved_ctype = ctype_table_0075d250;
    const auto saved_lead = default_ctype_0075d258[130];
    const auto saved_readers = locale_readers_00faec90;
    ctype_table_0075d250 = default_ctype_0075d258 + 1;
    for (std::int32_t character = -1; character < 256; ++character)
        assert(classify_character_006cbb7b(character, UINT32_MAX) == ctype_table_0075d250[character]);
    locale_identifier_00f9f3a8 = 0x409;
    locale_codepage_00f9f3b8 = 1252;
    multibyte_width_0075d45c = 1;
    assert(classify_character_006cbb7b(0x141, C1_UPPER) == C1_UPPER);
    assert(classify_character_006cbb7b(0x120, C1_SPACE) == C1_SPACE);
    const auto saved_ascii_lead = default_ctype_0075d258['A' + 1];
    default_ctype_0075d258['A' + 1] |= 0x8000;
    std::uint16_t pair_types[2];
    assert(locale_character_type_006d67bf(1, "AB", 2, pair_types, 0, 0, 1) != 0);
    assert(classify_character_006cbb7b(0x4142, C1_LOWER) == (pair_types[0] & pair_types[1]));
    default_ctype_0075d258['A' + 1] = saved_ascii_lead;
    wchar_t guarded[] = {0x55, 0x55, 0x55};
    const char accented[] = {static_cast<char>(0xe9), 0};
    assert(crt_multibyte_character_006d6678(guarded + 1, accented, 1) == 1 && guarded[1] == 0xe9);
    assert(crt_multibyte_character_006d6678(nullptr, accented, 1) == 1);
    assert(crt_multibyte_character_006d6678(guarded + 1, nullptr, 1) == 0 && guarded[1] == 0xe9);
    locale_codepage_00f9f3b8 = 932;
    multibyte_width_0075d45c = 2;
    default_ctype_0075d258[130] |= 0x8000;
    const char space[] = {static_cast<char>(0x81), 0x40, 0};
    assert(classify_character_006cbb7b(0x8140, C1_SPACE) == C1_SPACE);
    assert(crt_multibyte_character_006d6678(guarded + 1, space, 2) == 2 && guarded[1] == 0x3000);
    assert(crt_multibyte_character_006d6678(guarded + 1, space, 1) == -1 && thread->errno_value == 42);
    assert(crt_multibyte_character_006d6678(guarded + 1, space, UINT32_MAX) == -1 && guarded[1] == 0x3000);
    assert(guarded[0] == 0x55 && guarded[2] == 0x55 && locale_readers_00faec90 == saved_readers);
    default_ctype_0075d258[130] = saved_lead;
    ctype_table_0075d250 = saved_ctype;
    multibyte_width_0075d45c = saved_width;
    locale_codepage_00f9f3b8 = saved_locale_codepage;
    locale_identifier_00f9f3a8 = saved_locale;
    crt_multibyte_default_00f9f550 = saved_default;
    crt_multibyte_codepage_00fae910 = saved_codepage;
    crt_multibyte_active_00fae92c = saved_active;
    crt_multibyte_lcid_00faeb44 = saved_lcid;
    crt_multibyte_initialized_00fafca8 = saved_ready;
    locale_map_api_00f9f3c0 = saved_map;
    locale_type_api_00f9f558 = saved_type;
    std::memcpy(crt_multibyte_fullwidth_00fae920, saved_fullwidth, sizeof(saved_fullwidth));
    std::memcpy(crt_multibyte_type_00faea40, saved_types, sizeof(saved_types));
    std::memcpy(crt_multibyte_case_00fae940, saved_case, sizeof(saved_case));
    *thread = saved_thread;
    SetLastError(saved_error);
}

}
