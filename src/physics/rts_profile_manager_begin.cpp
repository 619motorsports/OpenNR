#include "rts_profile_construction.h"

namespace nr::physics {

// rts.dll 0x100103b0, ProfileManager::Begin.
void __cdecl rts_ProfileManager_Begin() {
    if (rts_profiles_initialized_1004ce74 != 0) return;
    rts_profiles_initializing_1004ce75 = 1;
    auto* value = *rts_profile_deferred_head_10010340();
    while (value != nullptr) {
        rts_register_profile_10010500(value);
        const auto* bytes = reinterpret_cast<const unsigned char*>(value);
        value = *reinterpret_cast<nr2003::core::SeriesProfileValue* const*>(bytes + 0x1e);
    }
    rts_profiles_initializing_1004ce75 = 0;
    rts_profiles_initialized_1004ce74 = 1;
}

}
