#include "startup_graphics_options.h"

extern "C" __declspec(dllimport) nr2003::core::SeriesProfileValue* __fastcall root_profile_value_constructor(
    nr2003::core::SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);

// Original 005CFD02 bridge: ECX plus six stack arguments, actual RTS constructor IAT.
#pragma comment(linker, "/alternatename:__imp_@root_profile_value_constructor@32=__imp_??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")

namespace nr2003::graphics {

// NR2003.exe 0043FA90, 10 bytes.
void __cdecl renderer_profile_startup_0043fa90() {
    renderer_profile_construct_0043faa0();
    renderer_profile_register_0043fb00();
}

// NR2003.exe 0043FAA0..0043FAFE.
void __cdecl renderer_profile_construct_0043faa0() {
    auto& profile = renderer_profile_00894ef0;
    root_profile_value_constructor(&profile.value, nullptr, 10, renderer_section_0072c8b4,
        renderer_key_0072c8a4, renderer_description_0072c888, 2, 2);
    profile.destination = renderer_filename_0072c6f8;
    profile.value.table = core::season_name_profile_table_006ec8a4;
    core::copy_n_006c4b00(profile.default_value, renderer_filename_0072c6f8, 256);
    core::copy_n_006c4b00(profile.current_value, profile.default_value, 256);
}

// NR2003.exe 0043FB00, 12 bytes.
void __cdecl renderer_profile_register_0043fb00() {
    core::register_exit_006c4f40(renderer_profile_destroy_0043fb10);
}

// NR2003.exe 0043FB10, 10 bytes.
void __cdecl renderer_profile_destroy_0043fb10() { renderer_profile_00894ef0.value.destroy_005cfcd2(); }

// NR2003.exe 00442D30, 10 bytes.
void __cdecl sequences_profile_startup_00442d30() {
    sequences_profile_construct_00442d40();
    sequences_profile_register_00442d90();
}

// NR2003.exe 00442D40..00442D82.
void __cdecl sequences_profile_construct_00442d40() {
    auto& profile = sequences_profile_00895a60;
    root_profile_value_constructor(&profile.value, nullptr, 10, sequences_section_0072d72c,
        sequences_key_0072d720, sequences_description_0072d700, 2, 2);
    const auto initial = sequences_enabled_0072d590;
    profile.destination = &sequences_enabled_0072d590;
    profile.default_value = initial;
    profile.parsed_value = initial;
    profile.value.table = bool_profile_table_006ed680;
}

// NR2003.exe 00442D90, 12 bytes.
void __cdecl sequences_profile_register_00442d90() {
    core::register_exit_006c4f40(sequences_profile_destroy_00442da0);
}

// NR2003.exe 00442DA0, 10 bytes.
void __cdecl sequences_profile_destroy_00442da0() { sequences_profile_00895a60.value.destroy_005cfcd2(); }

// NR2003.exe 00442DB0, 10 bytes.
void __cdecl menu_animations_profile_startup_00442db0() {
    menu_animations_profile_construct_00442dc0();
    menu_animations_profile_register_00442e10();
}

// NR2003.exe 00442DC0..00442E02.
void __cdecl menu_animations_profile_construct_00442dc0() {
    auto& profile = menu_animations_profile_00895b90;
    root_profile_value_constructor(&profile.value, nullptr, 10, menu_animations_section_0072d784,
        menu_animations_key_0072d768, menu_animations_description_0072d740, 2, 2);
    const auto initial = menu_animations_enabled_0072d591;
    profile.destination = &menu_animations_enabled_0072d591;
    profile.default_value = initial;
    profile.parsed_value = initial;
    profile.value.table = bool_profile_table_006ed680;
}

// NR2003.exe 00442E10, 12 bytes.
void __cdecl menu_animations_profile_register_00442e10() {
    core::register_exit_006c4f40(menu_animations_profile_destroy_00442e20);
}

// NR2003.exe 00442E20, 10 bytes.
void __cdecl menu_animations_profile_destroy_00442e20() { menu_animations_profile_00895b90.value.destroy_005cfcd2(); }

}
