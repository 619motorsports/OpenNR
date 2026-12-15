#include "sound_variant_profile.h"
#include "../core/crt_startup.h"
#include "../network/tapi_static_startup.h"

namespace nr2003::menus {

void __cdecl initialize_sound_variant_profile_00593a60() {
    auto& profile = sound_variant_profile_00d8c328;
    nr2003::core::construct_profile_005cfd02(&profile.value, nullptr, 0,
        sound_variant_section_00750b88, sound_variant_key_00750b74, sound_variant_description_00d8c401, 2, 2);
    auto* variant = reinterpret_cast<std::uint32_t*>(&sound_resource_variant_00d8c3fc);
    const auto value = *static_cast<volatile std::uint32_t*>(variant);
    static_cast<volatile decltype(profile.destination)&>(profile.destination) = variant;
    static_cast<volatile std::uint32_t&>(profile.default_value) = value;
    static_cast<volatile std::uint32_t&>(profile.current_value) = value;
    static_cast<volatile decltype(profile.value.table)&>(profile.value.table) = nr2003::core::integer_profile_table_006ec710;
}

void __cdecl destroy_sound_variant_profile_00593ac0() {
    sound_variant_profile_00d8c328.value.destroy_005cfcd2();
}

std::int32_t __cdecl register_sound_variant_profile_exit_00593ab0() {
    return nr2003::core::register_exit_006c4f40(destroy_sound_variant_profile_00593ac0);
}

std::int32_t __cdecl start_sound_variant_profile_00593a50() {
    initialize_sound_variant_profile_00593a60();
    return register_sound_variant_profile_exit_00593ab0();
}

}
