#pragma once
#include <cstdint>

namespace nr2003::core {
using PhysicalBankLookup=unsigned char* (__cdecl*)(int);
using PhysicalBankNext=bool (__cdecl*)(void**);
std::uint32_t __fastcall begin_physical_contact_pass_005789c0(void*,void*,PhysicalBankLookup,PhysicalBankNext);

void __fastcall build_selected_physical_contacts_005790c0(void*,void*,std::uint32_t);
std::uint32_t __fastcall collect_physical_contact_candidates_005796e0(void*,void*,std::uint32_t*,void*);
std::uint32_t __fastcall collect_physical_neighbors_005792d0(void*,void*,std::uint32_t*,void*);
std::uint32_t __cdecl create_physical_contact_link_00578450(
    std::uint32_t,std::uint32_t,std::uint32_t);
void __fastcall clear_unused_physical_contacts_0051887a(void*);
std::uint32_t __fastcall build_physical_contact_lists_00578700(void*,void*,std::uint32_t);

std::int32_t __fastcall query_physical_contact_candidates_00517e9a(
    void*,void*,std::uint32_t*,std::uint32_t*,std::uint32_t,std::uint32_t,
    std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t*,std::uint32_t,void*);

extern const void* const contact_part_table_006f46a8[4];
extern const void* const contact_part_table_006f46b8[4];
extern const void* const contact_part_table_006f46c8[4];
extern const void* const contact_part_table_006f46d8[4];
extern const void* const contact_part_table_006f46e8[4];
extern const void* const contact_part_table_006f46f8[4];

std::uint32_t __cdecl gather_physical_contact_geometry_005155ba(
    std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*,
    std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t,std::uint32_t,
    std::uint32_t,std::uint32_t,std::uint32_t);
extern const void* const contact_group_table_006f4660[6];
extern const void* const contact_group_table_006f4678[6];
extern const std::uint8_t contact_track_limit_006f6094[];
extern std::uint8_t contact_distance_limit_00c74e18[];
}
