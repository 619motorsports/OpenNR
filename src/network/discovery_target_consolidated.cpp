#include "discovery_target_profile.h"
#include "core/car_resources.h"
#include "core/crt_strings.h"
#include "core/crt_startup.h"

// === src/network/discovery_target_profile_lifetime.cpp ===
namespace nr2003::network {

DiscoveryTargetProfile* __thiscall DiscoveryTargetProfile::delete_00423020(std::uint8_t flags) {
    auto* self = this;
    base.destroy_005cfcd2();
    if ((flags & 1) && self)
        core::memory_free_005cfccc(self);
    return self;
}

}

// === src/network/discovery_target_profile_startup.cpp ===
namespace nr2003::network {

void __cdecl initialize_discovery_target_profile_005cc430() {
    auto& profile = discovery_target_profile_00f5a5e8;
    core::construct_profile_005cfd02(&profile.base, nullptr, 0, discovery_target_section_00753c10,
        discovery_target_key_00753c00, discovery_target_description_00753be0, 2, 2);
    static_cast<volatile decltype(profile.destination)&>(profile.destination) = discovery_target_text_00f5bb58;
    static_cast<volatile decltype(profile.base.table)&>(profile.base.table) = const_cast<void**>(discovery_target_profile_table_006ed758);
    core::copy_n_006c4b00(profile.default_value, discovery_target_text_00f5bb58, 128);
    core::copy_n_006c4b00(profile.current_value, profile.default_value, 128);
}

void __cdecl destroy_discovery_target_profile_005cc4a0() {
    discovery_target_profile_00f5a5e8.base.destroy_005cfcd2();
}

std::int32_t __cdecl register_discovery_target_profile_exit_005cc490() {
    return core::register_exit_006c4f40(destroy_discovery_target_profile_005cc4a0);
}

std::int32_t __cdecl start_discovery_target_profile_005cc420() {
    initialize_discovery_target_profile_005cc430();
    return register_discovery_target_profile_exit_005cc490();
}

}

// === src/network/discovery_target_profile_data.cpp ===
namespace nr2003::network {

const char discovery_target_description_00753be0[31] = "IP address of race list server";
const char discovery_target_key_00753c00[15] = "bcast_listserv";
const char discovery_target_section_00753c10[15] = "Communications";

}
