#include "track_material_profile.h"

#include <cassert>
#include <cstring>

namespace nr::physics {

void check_track_material_profile() {
    std::uint32_t saved_grips[20];
    std::uint32_t saved_tire_values[4];
    std::memcpy(saved_grips, track_material_grips_0074fb30, sizeof(saved_grips));
    std::memcpy(&saved_tire_values[0], &track_tire_wear_0074b9d8, 4);
    std::memcpy(&saved_tire_values[1], &track_tire_heat_0074b9dc, 4);
    std::memcpy(&saved_tire_values[2], &track_tire_wear_loss, 4);
    std::memcpy(&saved_tire_values[3], &track_tire_wear_exp, 4);
    alignas(4) std::uint32_t saved_fpu[27]{};
    const std::uint16_t fixture_control = 0x027F;
    __asm {
        FNSAVE saved_fpu
        FLDCW fixture_control
        FLD1
    }

    std::uint32_t record[24];
    for (std::uint32_t index = 0; index != 24; ++index) {
        record[index] = 0x3F000000U + index * 0x10000U;
    }
    write_track_material_record_00510040(record);
    for (std::uint32_t index = 0; index != 20; ++index) {
        assert(track_material_grips_0074fb30[index] == record[index]);
    }
    std::uint32_t tire_value_bits{};
    std::memcpy(&tire_value_bits, &track_tire_wear_0074b9d8, 4);
    assert(tire_value_bits == record[20]);
    std::memcpy(&tire_value_bits, &track_tire_heat_0074b9dc, 4);
    assert(tire_value_bits == record[21]);
    std::memcpy(&tire_value_bits, &track_tire_wear_loss, 4);
    assert(tire_value_bits == record[22]);
    std::memcpy(&tire_value_bits, &track_tire_wear_exp, 4);
    assert(tire_value_bits == record[23]);

    const std::uint32_t indices[4] = {0, 19, 20, 0xFFFFFFFFU};
    for (const auto material_index : indices) {
        std::uint32_t value_bits{};
        __asm {
            PUSH material_index
            CALL track_material_grip_005100c0
            ADD ESP, 4
            FSTP dword ptr value_bits
        }
        assert(value_bits == (material_index < 20 ? record[material_index] : 0x3F800000U));
        __asm {
            PUSH material_index
            CALL track_material_auxiliary_005100e0
            ADD ESP, 4
            FSTP dword ptr value_bits
        }
        assert(value_bits == (material_index < 20 ? track_material_auxiliary_006f65c0[material_index] : 0U));
    }
    assert(track_material_scales_006f6570[0] == 0x3F4CCCCDU);
    assert(track_material_descriptions_0074fae0[19] == nullptr);
    assert(std::strcmp(track_material_keys_0074f7d8[19], "track_wheel_grip") == 0);
    assert(track_profile_sentinel_006f4610 == 0xCCEB79A3U);

    std::uint16_t control_after{};
    std::uint32_t live_bits{};
    __asm {
        FNSTCW control_after
        FSTP dword ptr live_bits
        FRSTOR saved_fpu
    }
    std::memcpy(track_material_grips_0074fb30, saved_grips, sizeof(saved_grips));
    std::memcpy(&track_tire_wear_0074b9d8, &saved_tire_values[0], 4);
    std::memcpy(&track_tire_heat_0074b9dc, &saved_tire_values[1], 4);
    std::memcpy(&track_tire_wear_loss, &saved_tire_values[2], 4);
    std::memcpy(&track_tire_wear_exp, &saved_tire_values[3], 4);
    assert(control_after == fixture_control);
    assert(live_bits == 0x3F800000U);
}

}
