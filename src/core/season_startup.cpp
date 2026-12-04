#include "season_startup.h"
#include "crt_formatted_output.h"
#include "task_thread.h"
#include <cstring>

namespace nr2003::core {
namespace {
template <class Profile>
void init_string_profile(Profile& profile, char* destination, std::size_t capacity,
                         const char* section, const char* key, const char* comment) {
    destination[0] = '\0';
    profile.value.initialize_005cfcc6(0x3c, section, key, comment, 2, 0);
    profile.destination = destination;
    copy_n_006c4b00(profile.default_value, destination, capacity);
    copy_n_006c4b00(profile.current_value, profile.default_value, capacity);
}

void init_int_profile(SeriesIntegerProfile& profile, std::uint32_t& destination,
                      const char* section, const char* key, const char* comment) {
    destination = 0;
    profile.value.initialize_005cfcc6(0x3c, section, key, comment, 2, 0);
    profile.destination = &destination;
    profile.default_value = destination;
    profile.current_value = destination;
}
} // namespace

// NR2003.exe 00581710..00581CB8.
void __cdecl begin_00581710() {
    for (int i = 0; i < 64; ++i) {
        format_006c4f81(season_event_labels_00d68ab0[i], season_text_0074fe80, i + 1);
    }
    for (int i = 0; i < 8; ++i) {
        format_006c4f81(season_day_labels_00d68990[i], season_text_0074fe88, i + 1);
        format_006c4f81(season_hour_labels_00d47dc8[i], season_text_0074fe98, i + 1);
        format_006c4f81(season_minute_labels_00d68a28[i], season_text_0074fea8, i + 1);
    }

    init_string_profile(season_name_profile_00d4ae00, season_name_00d68eb8, 0x100,
                        season_text_0074fed4, season_text_0074fecc, season_text_0074feb8);
    init_int_profile(season_year_profile_00d4add0, season_year_00d68fb8,
                     season_text_0074fef8, season_text_0074fef0, season_text_0074fedc);
    init_int_profile(season_event_count_profile_00d65c48, season_event_count_00d68fbc,
                     season_text_0074ff2c, season_text_0074ff20, season_text_0074ff00);

    for (int i = 0; i < 64; ++i) {
        const char* event_label = season_event_labels_00d68ab0[i];
        init_string_profile(season_track_profiles_00d5c2c8[i], season_track_names_00d54228[i], 0x20,
                            event_label, season_text_0074ff54, season_text_0074ff34);
        init_string_profile(season_event_name_profiles_00d667f8[i], season_event_names_00d5dc48[i], 0x30,
                            event_label, season_text_0074ff78, season_text_0074ff64);
        init_string_profile(season_short_name_profiles_00d48c50[i], season_short_names_00d48050[i], 0x30,
                            event_label, season_text_0074ff98, season_text_0074ff80);
        init_string_profile(season_artwork_profiles_00d520a8[i], season_artwork_names_00d50c28[i], 0x20,
                            event_label, season_text_0074ffcc, season_text_0074ffa4);

        init_int_profile(season_month_profiles_00d64fc8[i], season_months_00d65b48[i],
                         event_label, season_text_0074fff8, season_text_0074ffdc);
        init_int_profile(season_day_profiles_00d65c78[i], season_days_00d47e50[i],
                         event_label, season_text_00750018, season_text_00750000);
        init_int_profile(season_lap_profiles_00d51528[i], season_laps_00d54a28[i],
                         event_label, season_text_00750040, season_text_0075001c);
        init_int_profile(season_grid_profiles_00d5e848[i], season_grids_00d47f50[i],
                         event_label, season_text_00750074, season_text_00750050);
        init_int_profile(season_session_count_profiles_00d55b48[i], season_session_counts_00d51428[i],
                         event_label, season_text_007500a4, season_text_00750084);

        for (int j = 0; j < 8; ++j) {
            init_int_profile(season_session_day_profiles_00d4b028[i][j], season_session_days_00d55328[i][j],
                             event_label, season_day_labels_00d68990[j], season_text_007500b0);
            init_int_profile(season_session_hour_profiles_00d566c8[i][j], season_session_hours_00d53a28[i][j],
                             event_label, season_hour_labels_00d47dc8[j], season_text_007500d4);
            init_int_profile(season_session_minute_profiles_00d5f3c8[i][j], season_session_minutes_00d54b28[i][j],
                             event_label, season_minute_labels_00d68a28[j], season_text_00750100);
        }
    }

    std::memset(season_reset_values_00d55b28, 0, sizeof(season_reset_values_00d55b28));
}

}
