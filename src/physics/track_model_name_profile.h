#pragma once
#include "../platform/msvc_alias.h"
#include "core/series_profiles.h"

namespace nr::physics {
#pragma pack(push, 1)
struct TrackModelNameProfile {
    nr2003::core::SeriesProfileValue value;
    volatile nr2003::core::ProfileFieldPtr<char*> destination;
    char default_value[64];
    char current_value[64];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TrackModelNameProfile) == 0xa6), "");
NR_ASSERT_LAYOUT_32((offsetof(TrackModelNameProfile, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(TrackModelNameProfile, default_value) == 0x26), "");
NR_ASSERT_LAYOUT_32((offsetof(TrackModelNameProfile, current_value) == 0x66), "");

TrackModelNameProfile* __fastcall delete_track_model_name_profile_00451800(TrackModelNameProfile*, void*, std::uint8_t);
}
