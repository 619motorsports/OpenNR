#pragma once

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
static_assert(sizeof(CrtSmallGroup) == 0x204);
static_assert(sizeof(CrtSmallRegion) == 0x41C4);
static_assert(offsetof(CrtSmallRegion, first_masks) == 0x44);
static_assert(offsetof(CrtSmallRegion, second_masks) == 0xC4);
static_assert(offsetof(CrtSmallRegion, groups) == 0x144);
static_assert(sizeof(CrtSmallHeader) == 0x14);
static_assert(offsetof(CrtSmallHeader, reservation) == 0xC);
static_assert(offsetof(CrtSmallHeader, region) == 0x10);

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
