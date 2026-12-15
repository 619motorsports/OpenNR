#include "discovery_timing_profiles.h"
#include "core/crt_startup.h"
#include "tapi_fields.h"

namespace nr2003::network {

void __cdecl initialize_discovery_send_profile_005cc540() {
    auto& profile = *reinterpret_cast<nr::physics::PhysicsFloatProfile*>(discovery_send_profile_storage_00f5a22c);
    nr2003::core::construct_profile_005cfd02(&profile.base, nullptr, 0,
        discovery_send_section_00753c94, discovery_send_key_00753c84, discovery_send_description_00753c64, 2, 2);
    const auto value = read_tapi_field<std::uint32_t>(reinterpret_cast<const std::uint8_t*>(&discovery_send_frequency_00753b5c), 0);
    static_cast<volatile decltype(profile.destination)&>(profile.destination) = &discovery_send_frequency_00753b5c;
    auto* defaults = reinterpret_cast<volatile std::uint32_t*>(discovery_send_profile_storage_00f5a22c + 0x26);
    defaults[0] = value;
    defaults[1] = value;
    static_cast<volatile decltype(profile.base.table)&>(profile.base.table) = nr::physics::float_profile_table_006ed6e8;
}

void __cdecl destroy_discovery_send_profile_005cc5a0() {
    reinterpret_cast<nr::physics::PhysicsFloatProfile*>(discovery_send_profile_storage_00f5a22c)->base.destroy_005cfcd2();
}

std::int32_t __cdecl register_discovery_send_profile_exit_005cc590() {
    return nr2003::core::register_exit_006c4f40(destroy_discovery_send_profile_005cc5a0);
}

std::int32_t __cdecl start_discovery_send_profile_005cc530() {
    initialize_discovery_send_profile_005cc540();
    return register_discovery_send_profile_exit_005cc590();
}

void __cdecl initialize_discovery_request_profile_005cc5c0() {
    auto& profile = *reinterpret_cast<nr::physics::PhysicsFloatProfile*>(discovery_request_profile_storage_00f5a3b4);
    nr2003::core::construct_profile_005cfd02(&profile.base, nullptr, 0,
        discovery_request_section_00753cd8, discovery_request_key_00753cc0, discovery_request_description_00753ca4, 2, 2);
    const auto value = read_tapi_field<std::uint32_t>(reinterpret_cast<const std::uint8_t*>(&discovery_request_frequency_00f5bb50), 0);
    static_cast<volatile decltype(profile.destination)&>(profile.destination) = &discovery_request_frequency_00f5bb50;
    auto* defaults = reinterpret_cast<volatile std::uint32_t*>(discovery_request_profile_storage_00f5a3b4 + 0x26);
    defaults[0] = value;
    defaults[1] = value;
    static_cast<volatile decltype(profile.base.table)&>(profile.base.table) = nr::physics::float_profile_table_006ed6e8;
}

void __cdecl destroy_discovery_request_profile_005cc620() {
    reinterpret_cast<nr::physics::PhysicsFloatProfile*>(discovery_request_profile_storage_00f5a3b4)->base.destroy_005cfcd2();
}

std::int32_t __cdecl register_discovery_request_profile_exit_005cc610() {
    return nr2003::core::register_exit_006c4f40(destroy_discovery_request_profile_005cc620);
}

std::int32_t __cdecl start_discovery_request_profile_005cc5b0() {
    initialize_discovery_request_profile_005cc5c0();
    return register_discovery_request_profile_exit_005cc610();
}

}
