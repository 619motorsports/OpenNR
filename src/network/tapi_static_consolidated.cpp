#include "tapi_static_startup.h"
#include "physics/track_coordinates.h"
#include "tapi_modem.h"
#include "core/crt_startup.h"

// === src/network/tapi_static_data.cpp ===
namespace nr2003::network {

const float tapi_phase_numerator_006e97d4 = 524287.0f;
const float tapi_frame_numerator_006e97dc = 511.0f;
const float tapi_phase_denominator_006f7964 = 300.0f;
const float tapi_frame_denominator_006f7968 = 0x1.921fb6p+1f;
const char tapi_rate_description_0075397c[34] = "Assume modems connect at this bps";
const char tapi_rate_key_007539a0[25] = "assumedModemConnectSpeed";
const char tapi_rate_section_007539bc[15] = "Communications";

}

// === src/network/tapi_static_timing.cpp ===
namespace nr2003::network {

using nr::physics::track_one_006e97d8;

void __cdecl initialize_tapi_phase_scale_005c8590() {
    tapi_phase_scale_00f57514 = tapi_phase_numerator_006e97d4 / tapi_phase_denominator_006f7964;
}

void __cdecl initialize_tapi_phase_inverse_005c85c0() {
    tapi_phase_inverse_00f542f8 = track_one_006e97d8 / tapi_phase_scale_00f57514;
}

void __cdecl initialize_tapi_frame_scale_005c85f0() {
    tapi_frame_scale_00f57510 = tapi_frame_numerator_006e97dc / tapi_frame_denominator_006f7968;
}

void __cdecl initialize_tapi_frame_inverse_005c8620() {
    tapi_frame_inverse_00f54900 = track_one_006e97d8 / tapi_frame_scale_00f57510;
}

void __cdecl start_tapi_phase_scale_005c8580() { initialize_tapi_phase_scale_005c8590(); }
void __cdecl start_tapi_phase_inverse_005c85b0() { initialize_tapi_phase_inverse_005c85c0(); }
void __cdecl start_tapi_frame_scale_005c85e0() { initialize_tapi_frame_scale_005c85f0(); }
void __cdecl start_tapi_frame_inverse_005c8610() { initialize_tapi_frame_inverse_005c8620(); }

}

// === src/network/tapi_static_records.cpp ===
namespace nr2003::network {

void __cdecl initialize_tapi_records_005c8650() {
    detail::initialize_tapi_record_bank(reinterpret_cast<std::uint8_t*>(&tapi_record_storage_00f54908));
}

void __cdecl start_tapi_records_005c8640() { initialize_tapi_records_005c8650(); }

}

// === src/network/tapi_static_profile.cpp ===
namespace nr2003::network {

void __cdecl initialize_tapi_rate_profile_005c86c0() {
    auto& profile = tapi_rate_profile_00f57538;
    nr2003::core::construct_profile_005cfd02(&profile.value, nullptr, 0,
        tapi_rate_section_007539bc, tapi_rate_key_007539a0, tapi_rate_description_0075397c, 2, 0);
    const auto rate = static_cast<volatile std::uint32_t&>(assumed_modem_rate_00f575a8);
    static_cast<volatile decltype(profile.destination)&>(profile.destination) = &assumed_modem_rate_00f575a8;
    static_cast<volatile std::uint32_t&>(profile.default_value) = rate;
    static_cast<volatile std::uint32_t&>(profile.current_value) = rate;
    static_cast<volatile decltype(profile.value.table)&>(profile.value.table) = nr2003::core::integer_profile_table_006ec710;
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
