#include "track_model_name_profile.h"
#include "core/crt_strings.h"
#include "runtime/rts.h"

namespace nr::physics {
TrackModelNameProfile* __fastcall delete_track_model_name_profile_00451800(
    TrackModelNameProfile* profile, void*, std::uint8_t flags) {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(profile)->destroy_005cfcd2();
    const auto current_flags = *static_cast<volatile std::uint8_t*>(&flags);
    if ((current_flags & 1u) != 0 && profile != nullptr) ::_memFree(profile);
    return profile;
}

}
