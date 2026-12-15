#include "discovery_configuration.h"
#include "core/crt_startup.h"

namespace nr2003::network {

void __cdecl initialize_discovery_port_profile_005cc4c0() {
    auto& profile = discovery_port_profile_00f5a384;
    nr2003::core::construct_profile_005cfd02(&profile.value, nullptr, 0,
        discovery_port_section_00753c54, discovery_port_key_00753c40, discovery_port_description_00753c20, 2, 2);
    const auto value = static_cast<volatile std::uint32_t&>(discovery_port_override_00f5bbd8);
    static_cast<volatile decltype(profile.destination)&>(profile.destination) = &discovery_port_override_00f5bbd8;
    static_cast<volatile std::uint32_t&>(profile.default_value) = value;
    static_cast<volatile std::uint32_t&>(profile.current_value) = value;
    static_cast<volatile decltype(profile.value.table)&>(profile.value.table) = nr2003::core::integer_profile_table_006ec710;
}

void __cdecl destroy_discovery_port_profile_005cc520() {
    discovery_port_profile_00f5a384.value.destroy_005cfcd2();
}

std::int32_t __cdecl register_discovery_port_profile_exit_005cc510() {
    return nr2003::core::register_exit_006c4f40(destroy_discovery_port_profile_005cc520);
}

std::int32_t __cdecl start_discovery_port_profile_005cc4b0() {
    initialize_discovery_port_profile_005cc4c0();
    return register_discovery_port_profile_exit_005cc510();
}

}
