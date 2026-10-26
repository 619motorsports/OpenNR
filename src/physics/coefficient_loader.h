#pragma once

#include "coefficient_table.h"
#include "core/series_profiles.h"

namespace nr::physics {

#pragma pack(push, 1)
struct PhysicsFloatProfile {
    nr2003::core::SeriesProfileValue base;
    float* destination;
    float default_value;
    float current_value;

    PhysicsFloatProfile();
    void __thiscall construct_004ffac0();
    PhysicsFloatProfile* __thiscall delete_00422ff0(std::uint8_t flags);
    std::uint32_t __thiscall initialize_00402980(std::int32_t file_id, const char* section, const char* key,
                                      const char* description, float* output,
                                      std::int32_t save_first, std::int32_t save_second);
    void __thiscall reset_default_004029c0();
    std::uint32_t __thiscall set_value_004029d0(char* input, bool parsed);
    void __thiscall restore_default_00402a10();
    bool __thiscall equals_default_00402a20();
    const char* __thiscall value_string_00402a40(char* output, std::uint32_t capacity);
    const char* __thiscall default_string_00402a70(char* output, std::uint32_t capacity);
    const char* __thiscall parsed_string_00402aa0(char* output, std::uint32_t capacity);
};
#pragma pack(pop)

static_assert(sizeof(PhysicsFloatProfile) == 0x2E);
static_assert(offsetof(PhysicsFloatProfile, destination) == 0x22);
static_assert(offsetof(PhysicsFloatProfile, default_value) == 0x26);
static_assert(offsetof(PhysicsFloatProfile, current_value) == 0x2A);

extern void* float_profile_table_006ed6e8[13];
extern PhysicsFloatProfile general_profiles_00b91618[144];
extern PhysicsFloatProfile track_profiles_00b8fbf8[144];
extern std::uint8_t track_enabled_00b8fb20[144];
extern float track_overrides_00b93050[144];
extern char track_section_00b915d8[64];

void __cdecl load_ai_coefficients_0050ee70(const char* track);
void __cdecl load_category_coefficients_00529b90();
void __cdecl initialize_pit_lane_profiles_004ffe10();

}
