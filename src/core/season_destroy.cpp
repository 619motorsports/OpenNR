#include "season_lifetime.h"

namespace nr2003::core {

// NR2003.exe 00580B10.
void __cdecl season_destroy_00580b10() {
    season_name_profile_00d4ae00.value.destroy_005cfcd2();
}

// NR2003.exe 00580B70.
void __cdecl season_destroy_00580b70() {
    season_year_profile_00d4add0.value.destroy_005cfcd2();
}

// NR2003.exe 00580BD0.
void __cdecl season_destroy_00580bd0() {
    season_event_count_profile_00d65c48.value.destroy_005cfcd2();
}

// NR2003.exe 00580C30.
void __cdecl season_destroy_00580c30() {
    for (int event = 63; event >= 0; --event)
        season_track_profiles_00d5c2c8[event].value.destroy_005cfcd2();
}

// NR2003.exe 00580CA0.
void __cdecl season_destroy_00580ca0() {
    for (int event = 63; event >= 0; --event)
        season_event_name_profiles_00d667f8[event].value.destroy_005cfcd2();
}

// NR2003.exe 00580D10.
void __cdecl season_destroy_00580d10() {
    for (int event = 63; event >= 0; --event)
        season_short_name_profiles_00d48c50[event].value.destroy_005cfcd2();
}

// NR2003.exe 00580D80.
void __cdecl season_destroy_00580d80() {
    for (int event = 63; event >= 0; --event)
        season_artwork_profiles_00d520a8[event].value.destroy_005cfcd2();
}

// NR2003.exe 00580DF0.
void __cdecl season_destroy_00580df0() {
    for (int event = 63; event >= 0; --event)
        season_month_profiles_00d64fc8[event].value.destroy_005cfcd2();
}

// NR2003.exe 00580E60.
void __cdecl season_destroy_00580e60() {
    for (int event = 63; event >= 0; --event)
        season_day_profiles_00d65c78[event].value.destroy_005cfcd2();
}

// NR2003.exe 00580ED0.
void __cdecl season_destroy_00580ed0() {
    for (int event = 63; event >= 0; --event)
        season_lap_profiles_00d51528[event].value.destroy_005cfcd2();
}

// NR2003.exe 00580F40.
void __cdecl season_destroy_00580f40() {
    for (int event = 63; event >= 0; --event)
        season_grid_profiles_00d5e848[event].value.destroy_005cfcd2();
}

// NR2003.exe 00580FB0.
void __cdecl season_destroy_00580fb0() {
    for (int event = 63; event >= 0; --event)
        season_session_count_profiles_00d55b48[event].value.destroy_005cfcd2();
}

// NR2003.exe 00581020.
void __cdecl season_destroy_00581020() {
    for (int event = 63; event >= 0; --event)
        for (int session = 7; session >= 0; --session)
            season_session_day_profiles_00d4b028[event][session].value.destroy_005cfcd2();
}

// NR2003.exe 00581090.
void __cdecl season_destroy_00581090() {
    for (int event = 63; event >= 0; --event)
        for (int session = 7; session >= 0; --session)
            season_session_hour_profiles_00d566c8[event][session].value.destroy_005cfcd2();
}

// NR2003.exe 00581100.
void __cdecl season_destroy_00581100() {
    for (int event = 63; event >= 0; --event)
        for (int session = 7; session >= 0; --session)
            season_session_minute_profiles_00d5f3c8[event][session].value.destroy_005cfcd2();
}

}
