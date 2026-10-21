#pragma once
#include "core/series_profiles.h"

namespace nr::physics {
#pragma pack(push, 1)
struct TrackModelNameProfile {
    nr2003::core::SeriesProfileValue value;
    char* volatile destination;
    char default_value[64];
    char current_value[64];
};
#pragma pack(pop)
static_assert(sizeof(TrackModelNameProfile) == 0xa6);
static_assert(offsetof(TrackModelNameProfile, destination) == 0x22);
static_assert(offsetof(TrackModelNameProfile, default_value) == 0x26);
static_assert(offsetof(TrackModelNameProfile, current_value) == 0x66);

TrackModelNameProfile* __fastcall delete_track_model_name_profile_00451800(TrackModelNameProfile*, void*, std::uint8_t);
void __fastcall initialize_track_model_name_profile_0040e810(TrackModelNameProfile*, void*,
    std::int32_t, const char*, const char*, const char*, char*, std::int32_t, std::int32_t);
void __fastcall reset_track_model_name_default_0040e860(TrackModelNameProfile*, void*);
void __fastcall set_track_model_name_0040e880(TrackModelNameProfile*, void*, char*, bool);
void __fastcall restore_track_model_name_default_0040e910(TrackModelNameProfile*, void*);
bool __fastcall track_model_name_equals_default_0040e930(TrackModelNameProfile*, void*);
const char* __fastcall track_model_name_value_0040e950(TrackModelNameProfile*, void*, char*, std::uint32_t);
const char* __fastcall track_model_name_default_0040e960(TrackModelNameProfile*, void*, char*, std::uint32_t);
const char* __fastcall track_model_name_parsed_0040e970(TrackModelNameProfile*, void*, char*, std::uint32_t);
}
