#pragma once
#include "../platform/msvc_alias.h"

#include "series_profiles.h"

namespace nr2003::server {

inline constexpr int season_event_capacity = 64;
inline constexpr int season_session_capacity = 8;
inline constexpr int season_label_size = 16;

#pragma pack(push, 1)
template<std::size_t Length>
struct SeasonStringProfile {
    core::SeriesProfileValue value;
    core::ProfileFieldPtr<char*> destination;
    char default_value[Length];
    char current_value[Length];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(SeasonStringProfile<32>) == 0x66), "");
NR_ASSERT_LAYOUT_32((sizeof(SeasonStringProfile<48>) == 0x86), "");
NR_ASSERT_LAYOUT_32((sizeof(SeasonStringProfile<256>) == 0x226), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonStringProfile<256>, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonStringProfile<256>, default_value) == 0x26), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonStringProfile<32>, current_value) == 0x46), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonStringProfile<48>, current_value) == 0x56), "");
NR_ASSERT_LAYOUT_32((offsetof(SeasonStringProfile<256>, current_value) == 0x126), "");
NR_ASSERT_LAYOUT_32((offsetof(core::SeriesIntegerProfile, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(core::SeriesIntegerProfile, default_value) == 0x26), "");

extern char season_event_labels_00d67b20[season_event_capacity][season_label_size];
extern char season_day_labels_00d67a00[season_session_capacity][season_label_size];
extern char season_hour_labels_00d46e38[season_session_capacity][season_label_size];
extern char season_minute_labels_00d67a98[season_session_capacity][season_label_size];
extern char season_name_00d67f28[256];
extern SeasonStringProfile<256> season_name_profile_00d49e70;
extern std::uint32_t season_year_00d68028;
extern core::SeriesIntegerProfile season_year_profile_00d49e40;
extern std::uint32_t season_event_count_00d6802c;
extern core::SeriesIntegerProfile season_event_count_profile_00d64cb8;
extern char season_track_names_00d53298[season_event_capacity][32];
extern SeasonStringProfile<32> season_track_profiles_00d5b338[season_event_capacity];
extern char season_event_names_00d5ccb8[season_event_capacity][48];
extern SeasonStringProfile<48> season_event_name_profiles_00d65868[season_event_capacity];
extern char season_short_names_00d470c0[season_event_capacity][48];
extern SeasonStringProfile<48> season_short_name_profiles_00d47cc0[season_event_capacity];
extern char season_artwork_names_00d4fc98[season_event_capacity][32];
extern SeasonStringProfile<32> season_artwork_profiles_00d51118[season_event_capacity];
extern std::uint32_t season_months_00d64bb8[season_event_capacity];
extern core::SeriesIntegerProfile season_month_profiles_00d64038[season_event_capacity];
extern std::uint32_t season_days_00d46ec0[season_event_capacity];
extern core::SeriesIntegerProfile season_day_profiles_00d64ce8[season_event_capacity];
extern std::uint32_t season_laps_00d53a98[season_event_capacity];
extern core::SeriesIntegerProfile season_lap_profiles_00d50598[season_event_capacity];
extern std::uint32_t season_grids_00d46fc0[season_event_capacity];
extern core::SeriesIntegerProfile season_grid_profiles_00d5d8b8[season_event_capacity];
extern std::uint32_t season_session_counts_00d50498[season_event_capacity];
extern core::SeriesIntegerProfile season_session_count_profiles_00d54bb8[season_event_capacity];
extern std::uint32_t season_session_days_00d54398[season_event_capacity][season_session_capacity];
extern core::SeriesIntegerProfile season_session_day_profiles_00d4a098[season_event_capacity][season_session_capacity];
extern std::uint32_t season_session_hours_00d52a98[season_event_capacity][season_session_capacity];
extern core::SeriesIntegerProfile season_session_hour_profiles_00d55738[season_event_capacity][season_session_capacity];
extern std::uint32_t season_session_minutes_00d53b98[season_event_capacity][season_session_capacity];
extern core::SeriesIntegerProfile season_session_minute_profiles_00d5e438[season_event_capacity][season_session_capacity];
extern std::uint32_t season_reset_values_00d54b98[season_session_capacity];

bool scan_track_profile_position(const char* text, float (&position)[3]);
bool scan_track_profile_values(const char* text, float* values, unsigned count);
void scan_track_profile_pit_position(const char* text, float* x, float* y, float* z);
void scan_track_profile_checkpoint(const char* text, float (&coordinates)[4], std::int32_t& flag);
bool scan_track_profile_integer_pair(const char* text, std::int32_t& first, std::int32_t& second);
void start_inner_loop_track_profiles();

// Server CRT table 0071CBBC..0071CBF8, in traversal order.
void __cdecl season_startup_005805d0();
void __cdecl season_startup_00580630();
void __cdecl season_startup_00580690();
void __cdecl season_startup_005806f0();
void __cdecl season_startup_00580760();
void __cdecl season_startup_005807d0();
void __cdecl season_startup_00580840();
void __cdecl season_startup_005808b0();
void __cdecl season_startup_00580920();
void __cdecl season_startup_00580990();
void __cdecl season_startup_00580a00();
void __cdecl season_startup_00580a70();
void __cdecl season_startup_00580ae0();
void __cdecl season_startup_00580b50();
void __cdecl season_startup_00580bc0();
void __cdecl begin_00581220();

}
