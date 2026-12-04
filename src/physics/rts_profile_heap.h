#pragma once

#include "rts_profile_locale.h"

namespace nr::physics {

extern std::uint32_t rts_profile_small_heap_threshold_10059244;
extern HANDLE rts_profile_heap_handle_10059248;
extern std::int32_t rts_profile_heap_mode_1005924c;
extern std::uint32_t rts_profile_old_heap_threshold_1002ef44;

void* __cdecl rts_profile_small_heap_allocate_1001d1f8(std::uint32_t);
void* __cdecl rts_profile_old_heap_allocate_1001e0bd(std::uint32_t);
void* __cdecl rts_profile_small_heap_find_1001cea4(void*);
void __cdecl rts_profile_small_heap_free_1001cecf(void*, void*);
void* __cdecl rts_profile_old_heap_find_1001e021(void*, void**, void**);
void __cdecl rts_profile_old_heap_free_1001e078(void*, void*, void*);

}
