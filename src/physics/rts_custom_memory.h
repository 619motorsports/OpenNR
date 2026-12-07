#pragma once
#include "../platform/msvc_alias.h"

#include "rts_profile_locale.h"

namespace nr::physics {

struct RtsCustomBlock {
    volatile std::uint32_t tag;
    RtsCustomBlock* volatile next;
    RtsCustomBlock* volatile previous;
};

#pragma pack(push, 1)
struct RtsCustomRegion {
    volatile std::uint32_t allocation_flags;
    volatile std::uint8_t flags;
    std::uint8_t unknown_05[4];
    volatile std::uint32_t allocated_blocks;
    std::uint8_t unknown_0d[4];
    RtsCustomBlock* volatile last_free;
    RtsCustomBlock* volatile first_free;
    RtsCustomBlock* volatile free_classes[16];
    void* volatile begin;
    void* volatile end;

    void __thiscall release_block_1000bd50(RtsCustomBlock*);
    void __thiscall coalesce_block_1000baa0(RtsCustomBlock*);
    std::uint32_t __thiscall allocate_first_block_1000be10(RtsCustomBlock**, std::uint32_t);
    std::uint32_t __thiscall allocate_from_block_1000be80(RtsCustomBlock*, std::uint32_t);
    void __thiscall split_block_1000b930(RtsCustomBlock*, std::uint32_t);
    void __thiscall visit_memory_1000bec0();
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RtsCustomRegion) == 0x61), "");
NR_ASSERT_LAYOUT_32((sizeof(RtsCustomBlock) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsCustomRegion, flags) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsCustomRegion, allocated_blocks) == 9), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsCustomRegion, last_free) == 0x11), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsCustomRegion, first_free) == 0x15), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsCustomRegion, free_classes) == 0x19), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsCustomRegion, begin) == 0x59), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsCustomRegion, end) == 0x5d), "");

using RtsMemoryPredicate = std::uint8_t (__cdecl*)();
using RtsMemoryOperation = void (__cdecl*)(std::int32_t*, std::uint32_t*);
using RtsMemoryDispatch = void (__cdecl*)(RtsMemoryOperation, void**, std::uint32_t*);
extern RtsMemoryPredicate rts_memory_unavailable_1002bb94;
extern RtsMemoryPredicate rts_memory_dispatch_enabled_1002bb98;
extern RtsMemoryPredicate rts_memory_direct_enabled_1002bb9c;
extern RtsMemoryDispatch rts_memory_dispatch_1002bba0;
extern RtsCustomRegion rts_custom_regions_1003f010[256];
extern std::uint8_t rts_custom_global_mode_10045110;
extern std::uint8_t rts_custom_heap_enabled_10045111;
extern std::uint32_t* rts_custom_large_head_1004511c;
extern std::uint32_t rts_custom_allocated_bytes_10045124;
extern std::uint32_t rts_custom_missing_provider_1004512c;
extern std::uint32_t rts_custom_global_bytes_1003ef7c;
extern std::uint32_t rts_custom_empty_region_limit_1002b4a0;
extern std::uint32_t rts_custom_region_bytes_1002b49c;
extern std::uint32_t rts_custom_large_threshold_1002b4a4;
extern std::uint32_t rts_custom_peak_bytes_10045128;

std::uint8_t __cdecl rts_memory_default_unavailable_10014650();
std::uint8_t __cdecl rts_memory_default_dispatch_enabled_10014660();
std::uint8_t __cdecl rts_memory_default_direct_enabled_10014670();
void __cdecl rts_memory_default_dispatch_10014680(RtsMemoryOperation, void**, std::uint32_t*);
void __cdecl rts_memory_operation_1000c110(std::int32_t*, std::uint32_t*);
std::int32_t __cdecl rts_memory_allocate_direct_1000c050(void**, std::uint32_t);
std::uint32_t __cdecl rts_custom_allocate_1000b5e0(void**, std::uint32_t, std::uint32_t);
void* __cdecl rts_custom_global_allocate_1000cb00(std::uint32_t, std::uint32_t*);
std::uint32_t __cdecl rts_custom_allocate_large_1000b480(void**, std::uint32_t);
RtsCustomBlock* __cdecl rts_custom_find_free_1000b560(RtsCustomRegion**, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_custom_create_region_1000b2b0(RtsCustomRegion**, std::uint32_t, std::uint8_t, std::uint32_t);
std::int32_t __cdecl rts_memory_initialize_direct_1000bf10(std::uint32_t);
void __cdecl rts_memory_shutdown_direct_1000bf40();
std::int32_t __cdecl rts_memory_trim_direct_1000bf70(std::uint32_t);
std::uint32_t __cdecl rts_memory_available_1000c410(std::uint32_t, std::uint32_t*);
std::uint32_t __cdecl rts_memory_query_total_1000c100();
std::uint32_t __cdecl rts_memory_windows_version_10014b60();
void __cdecl rts_memory_query_regions_1000c830(std::uint32_t*, void*, std::int32_t*,
    std::uint32_t, std::int32_t, const void*, const void*);
extern std::uint32_t rts_custom_reserved_bytes_10045114;
extern std::uint32_t rts_custom_physical_bytes_10045118;
void __cdecl rts_memory_query_direct_1000c270(void*);
std::int32_t __cdecl rts_memory_resize_direct_1000c290(void**, std::uint32_t);
void __cdecl rts_memory_release_direct_1000c2f0(void*);
void __cdecl rts_memory_set_mode_direct_1000c300(std::uint32_t);
void __cdecl rts_custom_visit_regions_1000b890();
std::int32_t __cdecl rts_custom_start_heap_1000b1f0();
void __cdecl rts_custom_stop_heap_1000b290();
void __cdecl rts_custom_release_regions_1000b430();
void __cdecl rts_custom_release_large_list_1000b460();
void __cdecl rts_memory_initialize_touch_1000c8f0();
void __cdecl rts_memory_stop_touch_1000c930();
void __cdecl rts_memory_touch_1000c940(bool);
struct RtsMemoryRegionRecord {
    volatile std::uint32_t base;
    volatile std::uint32_t bytes;
};
struct RtsMemoryTouchStats {
    volatile std::int32_t pages;
    volatile std::uint32_t tick_low;
    volatile std::uint32_t tick_high;
};
NR_ASSERT_LAYOUT_32((sizeof(RtsMemoryRegionRecord) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(RtsMemoryTouchStats) == 12), "");
extern std::uint32_t rts_memory_touch_enabled_1003df58;
extern std::int32_t rts_memory_region_count_1003df5c;
extern RtsMemoryRegionRecord rts_memory_regions_1003df60[512];
extern RtsMemoryTouchStats rts_memory_initial_touch_stats_1003ef64;
extern RtsMemoryTouchStats rts_memory_incremental_touch_stats_1003ef70;
extern char rts_memory_core_profile_1002b5d4[9];
// Genuine native boundaries and an unowned profile output, not host substitutes.
extern std::uint8_t rts_memory_report_peak_10045120[];
const char* __cdecl rts_memory_start_directory_10008040();
std::int32_t __cdecl rts_memory_change_directory_10007ee0(const char*);
std::int32_t __cdecl rts_memory_load_profiles_10010b50(std::int32_t, const char*);
void __cdecl rts_memory_write_peak_report_1000b8c0();
std::int32_t __cdecl rts_memory_allocate_extended_direct_1000c310(void**, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl rts_memory_free_direct_1000c200(void*);
void __cdecl rts_custom_global_free_1000cb10(void*, std::uint32_t);
void __cdecl rts_custom_free_large_1000b500(std::uint32_t*);
void __cdecl rts_custom_free_small_1000b710(void*);
RtsCustomRegion* __cdecl rts_custom_find_region_1000b860(RtsCustomBlock*);
void __cdecl rts_custom_release_region_1000b410(RtsCustomRegion*);
std::int32_t __cdecl rts_custom_size_class_1000b3f0(std::uint32_t);
bool check_rts_custom_memory_pure();

}
