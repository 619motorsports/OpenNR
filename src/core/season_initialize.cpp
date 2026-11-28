#include "season_lifetime.h"

#include "season_profile_fields.h"
#include "../graphics/startup_graphics_options.h"
#include "../physics/coefficient_loader.h"
#include <intrin.h>

extern "C" {
void __fastcall season_base_initialize(nr2003::core::SeriesProfileValue*, void*, std::int32_t,
    const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall season_base_uninitialize(nr2003::core::SeriesProfileValue*, void*);
void __fastcall season_base_found_file(nr2003::core::SeriesProfileValue*, void*, bool);
void __fastcall season_base_found_command(nr2003::core::SeriesProfileValue*, void*, bool);
}

namespace nr2003::core {

extern std::uint8_t main_zero_state_00761000[0x84f000];
std::int32_t __cdecl register_exit_006c4f40(void (__cdecl*)());

namespace {
using BoolProfile = graphics::ProfileSingleValueBool;
void destroy_profile(SeriesProfileValue& profile) { profile.destroy_005cfcd2(); }

template<class Profile, auto& Table, std::size_t Records, std::size_t Guard, std::size_t Count, std::uint8_t Bit>
void start_profile_bank() {
    GuardedProfileBank<Profile, main_zero_state_00761000, 0x00761000, Records, Guard, Count, Bit,
                       destroy_profile, register_exit_006c4f40>::start(&Table);
}

template<std::size_t Records, std::size_t Guard, std::size_t Count, std::uint8_t Bit>
void start_integer_profiles() {
    start_profile_bank<SeriesIntegerProfile, integer_profile_table_006ec710, Records, Guard, Count, Bit>();
}

template<std::size_t Records, std::size_t Guard, std::size_t Count, std::uint8_t Bit>
void start_bool_profiles() {
    start_profile_bank<BoolProfile, graphics::bool_profile_table_006ed680, Records, Guard, Count, Bit>();
}

constexpr std::size_t short_string_size = 24;

template<std::size_t Length>
struct StringMethods {
    using Profile = BoundedStringProfile<Length>;

    static Profile* __fastcall destroy(Profile* profile, void*, std::uint8_t flags) {
        destroy_profile(profile->value);
        if ((flags & 1u) && profile) memory_free_005cfccc(profile);
        return profile;
    }
    static __declspec(noinline) void __fastcall set(Profile* profile, void*, char* input, std::uint8_t) {
        auto* const destination = profile->destination;
        copy_profile_string(destination, input, Length, is_space_006c4cd1, copy_n_006c4b00);
        const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
        if (*reinterpret_cast<const volatile std::uint8_t*>(home + 1))
            copy_n_006c4b00(profile->current_value, destination, Length);
    }
    static void __fastcall restore(Profile* profile, void*) {
        copy_n_006c4b00(profile->destination, profile->default_value, Length);
    }
    static bool __fastcall equals(Profile* profile, void*) {
        return compare_n_006c4fe0(profile->destination, profile->default_value, Length) == 0;
    }
    static const char* __fastcall value(Profile* profile, void*, char*, std::uint32_t) { return profile->destination; }
    static const char* __fastcall default_value(Profile* profile, void*, char*, std::uint32_t) { return profile->default_value; }
    static const char* __fastcall current_value(Profile* profile, void*, char*, std::uint32_t) { return profile->current_value; }
    static __declspec(noinline) void __fastcall initialize(Profile* profile, void*, std::int32_t file,
            const char* section, const char* key, const char* description, char*, std::int32_t save_value,
            std::int32_t save_default) {
        profile->value.initialize_005cfcc6(file, section, key, description, save_value, save_default);
        const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
        auto* const destination = reinterpret_cast<char*>(home[4]);
        profile->destination = destination;
        copy_n_006c4b00(profile->default_value, destination, Length);
        copy_n_006c4b00(profile->current_value, profile->default_value, Length);
    }
    static void __fastcall reset(Profile* profile, void*) {
        copy_n_006c4b00(profile->default_value, profile->destination, Length);
    }

    inline static const void* const slots[] = {
        reinterpret_cast<const void*>(destroy),
        reinterpret_cast<const void*>(season_base_initialize), reinterpret_cast<const void*>(season_base_uninitialize),
        reinterpret_cast<const void*>(set), reinterpret_cast<const void*>(restore), reinterpret_cast<const void*>(equals),
        reinterpret_cast<const void*>(value), reinterpret_cast<const void*>(default_value), reinterpret_cast<const void*>(current_value),
        reinterpret_cast<const void*>(season_base_found_file), reinterpret_cast<const void*>(season_base_found_command),
        reinterpret_cast<const void*>(initialize), reinterpret_cast<const void*>(reset)
    };
};
static_assert(sizeof(StringMethods<short_string_size>::slots) == 0x34 &&
              sizeof(StringMethods<race_profile_string_size>::slots) == 0x34);
}

const void* startup_race_name_methods_006f2418() { return StringMethods<race_profile_string_size>::slots; }

void __cdecl start_integer_profile_bank_004fe0d0() { start_integer_profiles<0x00b6f160, 0x00b6f45b, 14, 1>(); }
void __cdecl start_integer_profile_bank_00589640() { start_integer_profiles<0x00d81a20, 0x00d7e3e1, 6, 1>(); }
void __cdecl start_integer_profile_bank_005897d0() { start_integer_profiles<0x00d7f8e0, 0x00d7e3e5, 2, 2>(); }
void __cdecl start_integer_profile_bank_00589950() { start_integer_profiles<0x00d80c40, 0x00d7e3e6, 8, 2>(); }
void __cdecl start_integer_profile_bank_00589ae0() { start_integer_profiles<0x00d84678, 0x00d7e3e6, 8, 0x10>(); }
void __cdecl start_integer_profile_bank_00589f90() { start_integer_profiles<0x00d83bb0, 0x00d7e3e3, 50, 8>(); }
void __cdecl start_integer_profile_bank_0058a010() { start_integer_profiles<0x00d80340, 0x00d7e3e3, 50, 0x10>(); }

void __cdecl start_bool_profile_bank_005895c0() { start_bool_profiles<0x00d7ffb8, 0x00d7e3e2, 6, 1>(); }
void __cdecl start_bool_profile_bank_00589750() { start_bool_profiles<0x00d847e8, 0x00d7e3e5, 2, 1>(); }
void __cdecl start_bool_profile_bank_005898d0() { start_bool_profiles<0x00d86c80, 0x00d7e3e6, 8, 1>(); }
void __cdecl start_bool_profile_bank_00589a60() { start_bool_profiles<0x00d844c0, 0x00d7e3e6, 8, 8>(); }

void __cdecl start_short_string_profile_bank_00589850() {
    start_profile_bank<BoundedStringProfile<short_string_size>, StringMethods<short_string_size>::slots,
                       0x00d80db0, 0x00d7e3e5, 6, 4>();
}

void __cdecl start_float_profile_bank_004fe150() {
    start_profile_bank<nr::physics::PhysicsFloatProfile, nr::physics::float_profile_table_006ed6e8,
                       0x00b6ee78, 0x00b6f45a, 15, 1>();
}
void __cdecl start_float_profile_bank_004fe1d0() {
    start_profile_bank<nr::physics::PhysicsFloatProfile, nr::physics::float_profile_table_006ed6e8,
                       0x00b6eb20, 0x00b6f45c, 15, 1>();
}

// NR2003.exe 00580AD0.
void __cdecl season_initialize_00580ad0() {
    initialize_profile_fields(season_name_profile_00d4ae00.value, season_name_profile_table_006ec8a4);
}

// NR2003.exe 00580B30.
void __cdecl season_initialize_00580b30() {
    initialize_profile_fields(season_year_profile_00d4add0.value, integer_profile_table_006ec710);
}

// NR2003.exe 00580B90.
void __cdecl season_initialize_00580b90() {
    initialize_profile_fields(season_event_count_profile_00d65c48.value, integer_profile_table_006ec710);
}

// NR2003.exe 00580BF0.
void __cdecl season_initialize_00580bf0() {
    for (auto& profile : season_track_profiles_00d5c2c8)
        initialize_profile_fields(profile.value, name_profile_table_006ef59c);
}

// NR2003.exe 00580C60.
void __cdecl season_initialize_00580c60() {
    for (auto& profile : season_event_name_profiles_00d667f8)
        initialize_profile_fields(profile.value, season_event_profile_table_006f6804);
}

// NR2003.exe 00580CD0.
void __cdecl season_initialize_00580cd0() {
    for (auto& profile : season_short_name_profiles_00d48c50)
        initialize_profile_fields(profile.value, season_event_profile_table_006f6804);
}

// NR2003.exe 00580D40.
void __cdecl season_initialize_00580d40() {
    for (auto& profile : season_artwork_profiles_00d520a8)
        initialize_profile_fields(profile.value, name_profile_table_006ef59c);
}

// NR2003.exe 00580DB0.
void __cdecl season_initialize_00580db0() {
    for (auto& profile : season_month_profiles_00d64fc8)
        initialize_profile_fields(profile.value, integer_profile_table_006ec710);
}

// NR2003.exe 00580E20.
void __cdecl season_initialize_00580e20() {
    for (auto& profile : season_day_profiles_00d65c78)
        initialize_profile_fields(profile.value, integer_profile_table_006ec710);
}

// NR2003.exe 00580E90.
void __cdecl season_initialize_00580e90() {
    for (auto& profile : season_lap_profiles_00d51528)
        initialize_profile_fields(profile.value, integer_profile_table_006ec710);
}

// NR2003.exe 00580F00.
void __cdecl season_initialize_00580f00() {
    for (auto& profile : season_grid_profiles_00d5e848)
        initialize_profile_fields(profile.value, integer_profile_table_006ec710);
}

// NR2003.exe 00580F70.
void __cdecl season_initialize_00580f70() {
    for (auto& profile : season_session_count_profiles_00d55b48)
        initialize_profile_fields(profile.value, integer_profile_table_006ec710);
}

// NR2003.exe 00580FE0.
void __cdecl season_initialize_00580fe0() {
    for (auto& event : season_session_day_profiles_00d4b028)
        for (auto& profile : event)
            initialize_profile_fields(profile.value, integer_profile_table_006ec710);
}

// NR2003.exe 00581050.
void __cdecl season_initialize_00581050() {
    for (auto& event : season_session_hour_profiles_00d566c8)
        for (auto& profile : event)
            initialize_profile_fields(profile.value, integer_profile_table_006ec710);
}

// NR2003.exe 005810C0.
void __cdecl season_initialize_005810c0() {
    for (auto& event : season_session_minute_profiles_00d5f3c8)
        for (auto& profile : event)
            initialize_profile_fields(profile.value, integer_profile_table_006ec710);
}

}
