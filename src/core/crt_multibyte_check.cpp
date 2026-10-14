#include "crt_multibyte.h"
#include "crt_arguments.h"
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
