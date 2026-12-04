#pragma once

#include "rts_initialized_loader.h"

namespace nr::physics {

extern std::uint32_t rts_profile_file_tree_storage_1004ce58[5];
extern std::uint8_t rts_profile_file_tree_guard_1004ce6c;
extern std::uint8_t rts_profile_file_pool_guard_10058f35;
extern std::uint8_t rts_profile_node_pool_guard_10058f37;

// Only native address identities are proven. These owners remain undefined and unsized.
extern std::uint8_t rts_profile_node_pool_storage_10058ee0[];
extern std::uint8_t rts_profile_file_pool_storage_10058f00[];
extern std::uint8_t rts_profile_section_pool_storage_10058f20[];

void* __fastcall rts_profile_leftmost_node_100024a0(void*);
void __cdecl rts_profile_file_tree_exit_100103a0();
void* __cdecl rts_profile_section_pool_100126a0();
void* __cdecl rts_profile_file_pool_100126d0();
void __cdecl rts_profile_node_pool_exit_10012730();
void __cdecl rts_profile_file_pool_exit_10012740();

}
