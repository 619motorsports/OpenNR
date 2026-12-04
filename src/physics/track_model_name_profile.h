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
}
