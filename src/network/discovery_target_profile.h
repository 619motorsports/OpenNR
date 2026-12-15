#pragma once
#include "../platform/msvc_alias.h"

#include "discovery_configuration.h"

namespace nr2003::network {

#pragma pack(push, 1)
struct DiscoveryTargetProfile {
    core::SeriesProfileValue base;
    core::ProfileFieldPtr<char*> destination;
    char default_value[128];
    char current_value[128];

    DiscoveryTargetProfile* __thiscall delete_00423020(std::uint8_t flags);
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(DiscoveryTargetProfile) == 0x126), "");
NR_ASSERT_LAYOUT_32((offsetof(DiscoveryTargetProfile, destination) == 0x22), "");
NR_ASSERT_LAYOUT_32((offsetof(DiscoveryTargetProfile, default_value) == 0x26), "");
NR_ASSERT_LAYOUT_32((offsetof(DiscoveryTargetProfile, current_value) == 0xA6), "");

NR_ALIGNAS_32(4) extern DiscoveryTargetProfile discovery_target_profile_00f5a5e8;
extern void* const discovery_target_profile_table_006ed758[13];
extern const char discovery_target_description_00753be0[31];
extern const char discovery_target_key_00753c00[15];
extern const char discovery_target_section_00753c10[15];

void __cdecl initialize_discovery_target_profile_005cc430();
void __cdecl destroy_discovery_target_profile_005cc4a0();
std::int32_t __cdecl register_discovery_target_profile_exit_005cc490();
std::int32_t __cdecl start_discovery_target_profile_005cc420();
bool check_discovery_target_profile();

}
