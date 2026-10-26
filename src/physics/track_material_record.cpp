#include "track_material_profile.h"

namespace nr::physics {

// Main 00510040, 61 bytes. Preserve raw bits and ordered overlapping copies.
void __cdecl write_track_material_record_00510040(const void* record) {
    const auto* words=static_cast<const volatile std::uint32_t*>(record);
    *reinterpret_cast<volatile std::uint32_t*>(&track_tire_wear_0074b9d8)=words[20];
    *reinterpret_cast<volatile std::uint32_t*>(&track_tire_heat_0074b9dc)=words[21];
    *reinterpret_cast<volatile std::uint32_t*>(&track_tire_wear_loss)=words[22];
    *reinterpret_cast<volatile std::uint32_t*>(&track_tire_wear_exp)=words[23];
    for (std::uint32_t index=0;index!=20;++index) {
        static_cast<volatile std::uint32_t*>(track_material_grips_0074fb30)[index]=words[index];
    }
}

}
