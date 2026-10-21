#pragma once
#include "../menus/bff_tree.h"

namespace nr2003::core {
using SessionRaceNode = menus::ResourceNodeBase;
struct SessionRaceTree {
    volatile std::uint32_t count;
    SessionRaceNode sentinel;
};
static_assert(sizeof(SessionRaceTree) == 20);
static_assert(offsetof(SessionRaceTree, sentinel) == 4);

extern SessionRaceTree session_race_primary_00d7cb48;
extern SessionRaceTree session_race_secondary_00d7cb34;
extern volatile std::uint8_t session_race_active_00d7cb5c;
extern volatile std::uint8_t session_race_allocator_guard_00fa9d15;
extern std::uint8_t session_race_allocator_00fa9d00[];

void __fastcall free_session_race_nodes_00587670(SessionRaceTree*, void*, SessionRaceNode*);
void* __cdecl session_race_allocator_00587700();
void __cdecl session_race_allocator_exit_00587730();
}
