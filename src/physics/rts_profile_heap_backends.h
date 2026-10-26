#pragma once

#include "rts_profile_heap_startup.h"

namespace nr::physics {

extern std::uint32_t rts_profile_small_heap_group_1005922c;
extern std::uint32_t rts_profile_old_empty_pages_10058d4c;
void* __cdecl rts_profile_create_small_region_1001d501();
std::int32_t __cdecl rts_profile_commit_small_group_1001d5b2(void*);
void* __cdecl rts_profile_move_bytes_1001f3a0(void*, const void*, std::uint32_t);
void* __cdecl rts_profile_allocate_old_slot_1001e2c5(void*, std::uint32_t, std::uint32_t);
void __cdecl rts_profile_collect_old_pages_1001df5f(std::uint32_t);
std::uint32_t __cdecl rts_profile_release_old_region_1001df09(void*);

}
