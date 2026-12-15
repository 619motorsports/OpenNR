#pragma once
#include "../platform/msvc_alias.h"

#include "game_main.h"
#include "series_profiles.h"

namespace nr2003::core {

#pragma pack(push, 1)
struct SeasonNameProfile {
    SeriesProfileValue value;
    ProfileFieldPtr<char*> destination;
    char default_value[256];
    char current_value[256];
};
struct SeasonEventNameProfile {
    SeriesProfileValue value;
    ProfileFieldPtr<char*> destination;
    char default_value[48];
    char current_value[48];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SeasonNameProfile) == 0x226), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonNameProfile, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonNameProfile, default_value) == 0x26), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonNameProfile, current_value) == 0x126), "");
NR_ASSERT_LAYOUT_32((sizeof(SeasonEventNameProfile) == 0x86), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonEventNameProfile, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonEventNameProfile, default_value) == 0x26), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonEventNameProfile, current_value) == 0x56), "");

extern char season_event_labels_00d68ab0[64][16];
extern char season_day_labels_00d68990[8][16];
extern char season_hour_labels_00d47dc8[8][16];
extern char season_minute_labels_00d68a28[8][16];
extern char season_name_00d68eb8[256];
extern SeasonNameProfile season_name_profile_00d4ae00;
extern std::uint32_t season_year_00d68fb8;
extern SeriesIntegerProfile season_year_profile_00d4add0;
extern std::uint32_t season_event_count_00d68fbc;
extern SeriesIntegerProfile season_event_count_profile_00d65c48;
extern char season_track_names_00d54228[64][32];
extern SeriesNameProfile season_track_profiles_00d5c2c8[64];
extern char season_event_names_00d5dc48[64][48];
extern SeasonEventNameProfile season_event_name_profiles_00d667f8[64];
extern char season_short_names_00d48050[64][48];
extern SeasonEventNameProfile season_short_name_profiles_00d48c50[64];
extern char season_artwork_names_00d50c28[64][32];
extern SeriesNameProfile season_artwork_profiles_00d520a8[64];
extern std::uint32_t season_months_00d65b48[64];
extern SeriesIntegerProfile season_month_profiles_00d64fc8[64];
extern std::uint32_t season_days_00d47e50[64];
extern SeriesIntegerProfile season_day_profiles_00d65c78[64];
extern std::uint32_t season_laps_00d54a28[64];
extern SeriesIntegerProfile season_lap_profiles_00d51528[64];
extern std::uint32_t season_grids_00d47f50[64];
extern SeriesIntegerProfile season_grid_profiles_00d5e848[64];
extern std::uint32_t season_session_counts_00d51428[64];
extern SeriesIntegerProfile season_session_count_profiles_00d55b48[64];
extern std::uint32_t season_session_days_00d55328[64][8];
extern SeriesIntegerProfile season_session_day_profiles_00d4b028[64][8];
extern std::uint32_t season_session_hours_00d53a28[64][8];
extern SeriesIntegerProfile season_session_hour_profiles_00d566c8[64][8];
extern std::uint32_t season_session_minutes_00d54b28[64][8];
extern SeriesIntegerProfile season_session_minute_profiles_00d5f3c8[64][8];
extern std::uint32_t season_reset_values_00d55b28[8];
extern char season_text_0074fe80[8];
extern char season_text_0074fe88[13];
extern char season_text_0074fe98[14];
extern char season_text_0074fea8[16];
extern char season_text_0074feb8[19];
extern char season_text_0074fecc[5];
extern char season_text_0074fed4[7];
extern char season_text_0074fedc[20];
extern char season_text_0074fef0[5];
extern char season_text_0074fef8[7];
extern char season_text_0074ff00[31];
extern char season_text_0074ff20[10];
extern char season_text_0074ff2c[7];
extern char season_text_0074ff34[29];
extern char season_text_0074ff54[15];
extern char season_text_0074ff64[18];
extern char season_text_0074ff78[5];
extern char season_text_0074ff80[24];
extern char season_text_0074ff98[10];
extern char season_text_0074ffa4[38];
extern char season_text_0074ffcc[13];
extern char season_text_0074ffdc[26];
extern char season_text_0074fff8[6];
extern char season_text_00750000[24];
extern char season_text_00750018[4];
extern char season_text_0075001c[36];
extern char season_text_00750040[13];
extern char season_text_00750050[35];
extern char season_text_00750074[13];
extern char season_text_00750084[32];
extern char season_text_007500a4[12];
extern char season_text_007500b0[36];
extern char season_text_007500d4[41];
extern char season_text_00750100[43];

}
