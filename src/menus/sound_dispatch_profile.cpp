#include "sound_dispatch_source.h"
#include "../network/tapi_static_startup.h"

namespace nr2003::menus {

alignas(4) char streaming_profile_description_00733528[64] =
    "set to 1 to enable SPCC streaming (reduces memory footprint)";
alignas(4) char streaming_profile_key_00733568[16] = "EnableStreaming";
alignas(4) char streaming_profile_section_00733578[8] = "SPCC";

void __cdecl initialize_streaming_profile_00452f00() {
    auto* profile = reinterpret_cast<nr2003::graphics::ProfileSingleValueBool*>(sound_dispatch_profile_008a3940);
    nr2003::core::construct_profile_005cfd02(&profile->value, nullptr, 10,
        streaming_profile_section_00733578, streaming_profile_key_00733568, streaming_profile_description_00733528, 2, 2);
    const auto initial = *static_cast<volatile std::uint8_t*>(sound_dispatch_enabled_00732a3a);
    static_cast<volatile decltype(profile->destination)&>(profile->destination) = sound_dispatch_enabled_00732a3a;
    static_cast<volatile std::uint8_t&>(profile->default_value) = initial;
    static_cast<volatile std::uint8_t&>(profile->parsed_value) = initial;
    static_cast<volatile decltype(profile->value.table)&>(profile->value.table) = nr2003::graphics::bool_profile_table_006ed680;
}

void __cdecl dispose_streaming_profile_00452f60() {
    reinterpret_cast<nr2003::graphics::ProfileSingleValueBool*>(sound_dispatch_profile_008a3940)->value.destroy_005cfcd2();
}

std::int32_t __cdecl register_streaming_profile_exit_00452f50() {
    return nr2003::core::register_exit_006c4f40(dispose_streaming_profile_00452f60);
}

std::int32_t __cdecl start_streaming_profile_00452ef0() {
    initialize_streaming_profile_00452f00();
    return register_streaming_profile_exit_00452f50();
}

}
