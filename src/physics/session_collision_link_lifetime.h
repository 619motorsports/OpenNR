#pragma once
#include <cstdint>

namespace nr2003::physics {
void __fastcall release_collision_link_00577c30(void*,void*);
void* __cdecl return_collision_link_00577ca0(void*);
void* __fastcall delete_collision_link_00579980(void*,void*,std::uint32_t);
void __fastcall release_collision_query_group_0051767a(void*,void*);
void __fastcall release_collision_query_group_00517c5a(void*,void*);
void* __cdecl return_collision_query_record_00517c4a(void*);
void* __cdecl return_collision_query_record_00517e2a(void*);
void* __cdecl return_collision_query_record_0051717a(void*);
void* __cdecl return_collision_query_record_0051721a(void*,std::uint32_t);
void* __cdecl return_collision_query_record_005173fa(void*);
void* __cdecl return_collision_query_record_005174ca(void*);
void* __cdecl return_collision_query_record_0051759a(void*);
void* __cdecl return_collision_query_record_0051766a(void*);
void* __fastcall delete_collision_query_group_00519620(void*,void*,std::uint32_t);
void* __fastcall delete_collision_query_group_00519640(void*,void*,std::uint32_t);
void* __fastcall delete_collision_query_part_00519700(void*,void*,std::uint32_t);
void* __fastcall delete_collision_query_part_00519720(void*,void*,std::uint32_t);
void* __fastcall delete_collision_query_part_00519760(void*,void*,std::uint32_t);
void* __fastcall delete_collision_query_part_00519780(void*,void*,std::uint32_t);
void* __fastcall delete_collision_query_part_005197a0(void*,void*,std::uint32_t);
void* __fastcall delete_collision_query_part_005197d0(void*,void*,std::uint32_t);
extern const void* const collision_part_base_table_006ee620[4];
}

namespace nr2003::server {
void __fastcall release_collision_link_00577740(void*,void*);
void* __cdecl return_collision_link_005777b0(void*);
void* __fastcall delete_collision_link_00579490(void*,void*,std::uint32_t);
}
