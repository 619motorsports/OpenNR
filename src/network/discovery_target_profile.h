#pragma once

#include "discovery_configuration.h"

namespace nr2003::network {

#pragma pack(push, 1)
struct DiscoveryTargetProfile {
    core::SeriesProfileValue base;
    char* destination;
    char default_value[128];
    char current_value[128];

    DiscoveryTargetProfile* __thiscall delete_00423020(std::uint8_t flags);
    void __thiscall initialize_00422e30(std::int32_t file_id, const char* section, const char* key,
        const char* description, char* output, std::int32_t save_first, std::int32_t save_second);
    void __thiscall reset_default_00422e90();
    void __thiscall set_value_00422eb0(char* input, bool parsed);
    void __thiscall restore_default_00422f50();
    bool __thiscall equals_default_00422f70();
    const char* __thiscall value_string_00422f90(char*, std::uint32_t);
    const char* __thiscall default_string_00422fa0(char*, std::uint32_t);
    const char* __thiscall parsed_string_00422fb0(char*, std::uint32_t);
};
#pragma pack(pop)

static_assert(sizeof(DiscoveryTargetProfile) == 0x126);
static_assert(offsetof(DiscoveryTargetProfile, destination) == 0x22);
static_assert(offsetof(DiscoveryTargetProfile, default_value) == 0x26);
static_assert(offsetof(DiscoveryTargetProfile, current_value) == 0xA6);

alignas(4) extern DiscoveryTargetProfile discovery_target_profile_00f5a5e8;
extern void* discovery_target_profile_table_006ed758[13];
extern const char discovery_target_description_00753be0[31];
extern const char discovery_target_key_00753c00[15];
extern const char discovery_target_section_00753c10[15];

void __cdecl initialize_discovery_target_profile_005cc430();
void __cdecl destroy_discovery_target_profile_005cc4a0();
std::int32_t __cdecl register_discovery_target_profile_exit_005cc490();
std::int32_t __cdecl start_discovery_target_profile_005cc420();
bool check_discovery_target_profile();

}
