#pragma once
#include "../platform/msvc_alias.h"
#include "../menus/bff_tree.h"

namespace nr2003::core {
using SessionRaceNode = menus::ResourceNodeBase;
struct SessionRaceTree {
    volatile std::uint32_t count;
    SessionRaceNode sentinel;
};
NR_ASSERT_LAYOUT_32((sizeof(SessionRaceTree) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(SessionRaceTree, sentinel) == 4), "");

extern SessionRaceTree session_race_primary_00d7cb48;
extern SessionRaceTree session_race_secondary_00d7cb34;
extern volatile std::uint8_t session_race_active_00d7cb5c;
extern volatile std::uint8_t session_race_allocator_guard_00fa9d15;
extern std::uint8_t session_race_allocator_00fa9d00[];

void __fastcall free_session_race_nodes_00587670(SessionRaceTree*, void*, SessionRaceNode*);
void* __cdecl session_race_allocator_00587700();
void __cdecl session_race_allocator_exit_00587730();
}

namespace nr2003::server {
extern core::SessionRaceTree session_race_primary_00d7bbb8;
extern core::SessionRaceTree session_race_secondary_00d7bba4;
extern volatile std::uint8_t session_race_active_00d7bbcc;
extern std::uint8_t session_race_allocator_00fa8d60[];
extern volatile std::uint8_t session_race_allocator_guard_00fa8d75;

void __cdecl close_session_race_005869c0();
void __fastcall free_session_race_nodes_00587180(core::SessionRaceTree*, void*, core::SessionRaceNode*);
void* __cdecl session_race_allocator_00587210();
void __cdecl session_race_allocator_exit_00587240();
}
