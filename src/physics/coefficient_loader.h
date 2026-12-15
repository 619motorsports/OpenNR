#pragma once
#include "../platform/msvc_alias.h"

#include "coefficient_table.h"
#include "core/series_profiles.h"

namespace nr::physics {

#pragma pack(push, 1)
struct PhysicsFloatProfile {
    nr2003::core::SeriesProfileValue base;
    nr2003::core::ProfileFieldPtr<float*> destination;
    float default_value;
    float current_value;

    PhysicsFloatProfile();
    PhysicsFloatProfile* __thiscall delete_00422ff0(std::uint8_t flags);
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(PhysicsFloatProfile) == 0x2E), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicsFloatProfile, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicsFloatProfile, default_value) == 0x26), "");
NR_ASSERT_LAYOUT_32((offsetof(PhysicsFloatProfile, current_value) == 0x2A), "");

extern void* float_profile_table_006ed6e8[13];
extern PhysicsFloatProfile general_profiles_00b91618[144];
extern PhysicsFloatProfile track_profiles_00b8fbf8[144];
extern std::uint8_t track_enabled_00b8fb20[144];
extern float track_overrides_00b93050[144];
extern char track_section_00b915d8[64];

std::int32_t __cdecl start_general_profiles_0050ec50();
void __cdecl initialize_general_profiles_0050ec60();
std::int32_t __cdecl register_general_profiles_0050ec90();
void __cdecl destroy_general_profiles_0050eca0();
std::int32_t __cdecl start_track_profiles_0050ecc0();
void __cdecl initialize_track_profiles_0050ecd0();
std::int32_t __cdecl register_track_profiles_0050ed00();
void __cdecl destroy_track_profiles_0050ed10();

void __cdecl load_ai_coefficients_0050ee70(const char* track);
void __cdecl load_category_coefficients_00529b90();
void __cdecl initialize_pit_lane_profiles_004ffe10();

}

namespace nr2003::server {
void __cdecl load_ai_coefficients_0050e980(const char* track);
void __cdecl load_category_coefficients_005296a0();
void __cdecl initialize_pit_lane_profiles_004ff920();
}
