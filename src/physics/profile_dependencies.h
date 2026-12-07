#pragma once
#include "../platform/msvc_alias.h"

#include "coefficient_loader.h"

namespace nr::physics {

#pragma pack(push, 4)
struct PitLaneRecord {
    std::int32_t index;
    float values[15];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(PitLaneRecord) == 0x40), "");
NR_ASSERT_LAYOUT_32((offsetof(PitLaneRecord, values) == 4), "");

extern const char* category_sections_0071e840[5];
extern std::int32_t category_coefficient_indices_0074bc14[2];
extern float category_coefficients_00bd79e0[5][2];
extern char category_profile_filename_0074bcc8[12];
extern CoefficientRecord pit_lane_parameters_00748d80[15];
extern PitLaneRecord pit_lane_records_00b6f480[2];
extern char pit_lane_sections_00b6f508[2][32];
extern std::uint8_t pit_lane_construction_00b6f468;
extern std::uint8_t pit_lane_initialized_00b6fac8;
extern std::uint8_t pit_lane_profile_storage_00b6f560[30 * 0x2E];

void __cdecl destroy_pit_lane_profiles_004fff10();
void check_profile_dependency_data();

}

namespace nr2003::server {
extern const char* category_sections_0071d840[5];
extern std::int32_t category_coefficient_indices_0074ac7c[2];
extern nr::physics::CoefficientRecord pit_lane_parameters_00747de8[15];
}
