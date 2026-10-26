#include "track_material_profile.h"

namespace nr::physics {

static_assert(sizeof(track_material_profiles_00b9cbc0) == 20 * sizeof(PhysicsFloatProfile));
static_assert(sizeof(track_material_override_profiles_00bc0bf8) == sizeof(track_material_profiles_00b9cbc0));

// Main 0050F980, 43 bytes. Leave the other packed fields untouched.
void __cdecl initialize_track_material_profiles_0050f980() {
    for (std::uint32_t index=0;index!=20;++index) {
        auto* record=static_cast<volatile std::uint8_t*>(track_material_profiles_00b9cbc0)+index*sizeof(PhysicsFloatProfile);
        *reinterpret_cast<volatile std::uint32_t*>(record+8)=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+12)=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+16)=0;
        record[28]=0;
        record[29]=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+30)=0;
        *reinterpret_cast<void** volatile*>(record)=float_profile_table_006ed6e8;
    }
}

// Main 0050FB70, 43 bytes. Publish the table after the sparse field stores.
void __cdecl initialize_track_material_override_profiles_0050fb70() {
    for (std::uint32_t index=0;index!=20;++index) {
        auto* record=static_cast<volatile std::uint8_t*>(track_material_override_profiles_00bc0bf8)+index*sizeof(PhysicsFloatProfile);
        *reinterpret_cast<volatile std::uint32_t*>(record+8)=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+12)=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+16)=0;
        record[28]=0;
        record[29]=0;
        *reinterpret_cast<volatile std::uint32_t*>(record+30)=0;
        *reinterpret_cast<void** volatile*>(record)=float_profile_table_006ed6e8;
    }
}

}
