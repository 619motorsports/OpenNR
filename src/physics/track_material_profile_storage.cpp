#include "track_material_profile.h"

namespace nr::physics {

// Original loader-zero storage. The original startup callbacks remain separate.
alignas(4) std::uint8_t track_wear_profile_00ba72b8[0x2E]{};
alignas(4) std::uint8_t track_heat_profile_00ba7288[0x2E]{};
alignas(4) std::uint8_t track_loss_profile_00bcf6fc[0x2E]{};
alignas(4) std::uint8_t track_exponent_profile_00bc0bc8[0x2E]{};
alignas(4) std::uint8_t track_wear_override_profile_00bb3f60[0x2E]{};
alignas(4) std::uint8_t track_heat_override_profile_00ba721c[0x2E]{};
alignas(4) std::uint8_t track_loss_override_profile_00ba7250[0x2E]{};
alignas(4) std::uint8_t track_exponent_override_profile_00bcf6c0[0x2E]{};
alignas(4) std::uint8_t track_material_profiles_00b9cbc0[20 * 0x2E]{};
alignas(4) std::uint8_t track_material_override_profiles_00bc0bf8[20 * 0x2E]{};
std::uint32_t track_material_overrides_00ba7170[20]{};
char track_material_section_00ba71d8[64]{};
float track_wear_override_00bad914{};
float track_heat_override_00bad924{};
float track_loss_override_00ba72e8{};
float track_exponent_override_00bad91c{};

}
