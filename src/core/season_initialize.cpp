#include "season_lifetime.h"

#include "season_profile_fields.h"

namespace nr2003::core {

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
