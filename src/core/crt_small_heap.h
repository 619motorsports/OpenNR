#pragma once
#include "../platform/msvc_alias.h"

#include "crt_heap.h"

namespace nr2003::core {

struct CrtSmallBin { void* next; void* previous; };
struct CrtSmallGroup {
    std::uint32_t allocation_count;
    CrtSmallBin bins[64];
};
struct CrtSmallRegion {
    std::int32_t active_group;
    std::uint8_t bin_group_counts[64];
    std::uint32_t first_masks[32];
    std::uint32_t second_masks[32];
    CrtSmallGroup groups[32];
};
struct CrtSmallHeader {
    std::uint32_t first_bins;
    std::uint32_t second_bins;
    std::uint32_t available_groups;
    std::uint8_t* reservation;
    CrtSmallRegion* region;
};
NR_ASSERT_LAYOUT_32((sizeof(CrtSmallGroup) == 0x204), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtSmallRegion) == 0x41C4), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtSmallRegion, first_masks) == 0x44), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtSmallRegion, second_masks) == 0xC4), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtSmallRegion, groups) == 0x144), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtSmallHeader) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtSmallHeader, reservation) == 0xC), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtSmallHeader, region) == 0x10), "");

struct CrtSmallHeapState {
    HANDLE& heap;
    std::uint32_t& capacity;
    std::uint32_t& deferred_group;
    CrtSmallHeader*& cursor;
    CrtSmallHeader*& deferred;
    std::uint32_t& count;
    CrtSmallHeader*& headers;
};

extern const CrtSmallHeapState main_small_heap;
CrtSmallHeader* create_small_region(const CrtSmallHeapState&);
void* allocate_small_block(const CrtSmallHeapState&, std::uint32_t);
void free_small_block(const CrtSmallHeapState&, CrtSmallHeader*, void*);

extern std::uint32_t crt_small_capacity_00faeb48;
extern std::uint32_t crt_small_deferred_group_00faeb4c;
extern CrtSmallHeader* crt_small_cursor_00faeb50;
extern CrtSmallHeader* crt_small_deferred_00faeb58;
extern std::uint32_t crt_small_count_00faeb5c;
extern CrtSmallHeader* crt_small_headers_00faeb60;
std::int32_t __cdecl initialize_small_heap_006d12b9(std::uint32_t);
CrtSmallHeader* __cdecl create_small_region_006d195e();
std::int32_t __cdecl commit_small_group_006d1a0f(CrtSmallHeader*);
void check_crt_small_regions();

}
