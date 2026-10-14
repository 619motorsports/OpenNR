#include "tapi_static_startup.h"
#include "tapi_modem.h"
#include "core/crt_startup.h"

namespace nr2003::network {

void __cdecl initialize_tapi_rate_profile_005c86c0() {
    auto& profile = tapi_rate_profile_00f57538;
    nr2003::core::construct_profile_005cfd02(&profile.value, nullptr, 0,
        tapi_rate_section_007539bc, tapi_rate_key_007539a0, tapi_rate_description_0075397c, 2, 0);
    const auto rate = static_cast<volatile std::uint32_t&>(assumed_modem_rate_00f575a8);
    static_cast<std::uint32_t* volatile&>(profile.destination) = &assumed_modem_rate_00f575a8;
    static_cast<volatile std::uint32_t&>(profile.default_value) = rate;
    static_cast<volatile std::uint32_t&>(profile.current_value) = rate;
    static_cast<void** volatile&>(profile.value.table) = nr2003::core::integer_profile_table_006ec710;
}

void __cdecl destroy_tapi_rate_profile_005c8720() {
    tapi_rate_profile_00f57538.value.destroy_005cfcd2();
}

std::int32_t __cdecl register_tapi_rate_profile_exit_005c8710() {
    return nr2003::core::register_exit_006c4f40(destroy_tapi_rate_profile_005c8720);
}

std::int32_t __cdecl start_tapi_rate_profile_005c86b0() {
    initialize_tapi_rate_profile_005c86c0();
    return register_tapi_rate_profile_exit_005c8710();
}

}
