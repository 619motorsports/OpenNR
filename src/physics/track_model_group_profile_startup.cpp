#include "track_model_group_profile.h"
#include "core/series_profiles.h"
#include "core/crt_startup.h"

namespace nr::physics {
alignas(4) std::uint8_t track_model_profiles_00bd2388[51 * 0xa6]{};

#pragma pack(push, 1)
struct TrackProfileInitializationWord {
    volatile std::uint32_t value;
};
#pragma pack(pop)
static_assert(sizeof(TrackProfileInitializationWord) == 4);
static_assert(alignof(TrackProfileInitializationWord) == 1);

void __cdecl initialize_track_model_profiles_00525b50() {
    for (unsigned index = 0; index != 51; ++index) {
        auto* profile = track_model_profiles_00bd2388 + index * 0xa6;
        reinterpret_cast<TrackProfileInitializationWord*>(profile + 8)->value = 0;
        reinterpret_cast<TrackProfileInitializationWord*>(profile + 0xc)->value = 0;
        reinterpret_cast<TrackProfileInitializationWord*>(profile + 0x10)->value = 0;
        *reinterpret_cast<volatile std::uint8_t*>(profile + 0x1c) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(profile + 0x1d) = 0;
        reinterpret_cast<TrackProfileInitializationWord*>(profile + 0x1e)->value = 0;
        reinterpret_cast<TrackProfileInitializationWord*>(profile)->value =
            reinterpret_cast<std::uintptr_t>(track_model_profile_table_006efa4c);
    }
}

void __cdecl destroy_track_model_profiles_00525b90() {
    for (unsigned index = 51; index != 0; --index) {
        auto* profile = track_model_profiles_00bd2388 + (index - 1) * 0xa6;
        reinterpret_cast<nr2003::core::SeriesProfileValue*>(profile)->destroy_005cfcd2();
    }
}

std::int32_t __cdecl register_track_model_profiles_00525b80() {
    return nr2003::core::register_exit_006c4f40(destroy_track_model_profiles_00525b90);
}

std::int32_t __cdecl start_track_model_profiles_00525b40() {
    initialize_track_model_profiles_00525b50();
    return register_track_model_profiles_00525b80();
}
}
