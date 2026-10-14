#pragma once

#include "rts_profile_heap.h"

namespace nr::physics {

extern std::uint32_t rts_profile_small_heap_capacity_10059228;
extern void* rts_profile_small_heap_cursor_10059230;
extern std::uint32_t rts_profile_small_heap_unused_10059238;
extern std::int32_t rts_profile_small_heap_count_1005923c;
extern void* rts_profile_small_heap_entries_10059240;
extern const char rts_profile_heap_global_selection_10025690[23];
extern const char rts_profile_heap_selection_name_100256a8[21];
extern "C" {
extern std::uint32_t rts_profile_old_region_1002cf20[2056];
extern std::uint32_t* rts_profile_old_current_1002ef40;
}

void __cdecl rts_profile_heap_image_version_1001c5bd(std::uint32_t*);
std::int32_t __cdecl rts_profile_select_heap_1001c5ea();
std::int32_t __cdecl rts_profile_initialize_heap_1001c732(std::int32_t);
void __cdecl rts_profile_destroy_heap_1001c78f();
std::int32_t __cdecl rts_profile_initialize_small_heap_1001ce5c(std::uint32_t);
void* __cdecl rts_profile_initialize_old_region_1001ddc5();
// The original stack probe takes its byte count in EAX.
void __cdecl rts_profile_stack_probe_10016bd0();
void* __cdecl rts_profile_fill_bytes_1001e930(void*, std::int32_t, std::uint32_t);

std::int32_t __cdecl rts_profile_compare_span_10016900(const char*, const char*, std::uint32_t);
char* __cdecl rts_profile_find_text_100178e0(const char*, const char*);
char* __cdecl rts_profile_find_character_10016c70(const char*, std::int32_t);
std::int32_t __cdecl rts_profile_parse_integer_10021a31(const char*, char**, std::int32_t);

}
