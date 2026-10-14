#pragma once

#include "crt_heap.h"

namespace nr2003::core {

struct CrtOldSmallPage {
    std::int32_t free_units;
    std::int32_t largest_free;
};
struct CrtOldSmallHeader {
    CrtOldSmallHeader* next;
    CrtOldSmallHeader* previous;
    CrtOldSmallPage* current_page;
    CrtOldSmallPage* commit_page;
    std::uint8_t* reservation;
    std::uint8_t* end;
    CrtOldSmallPage pages[1024];
    std::uint8_t trailing[8];
};
static_assert(sizeof(CrtOldSmallPage) == 8);
static_assert(sizeof(CrtOldSmallHeader) == 0x2020);
static_assert(offsetof(CrtOldSmallHeader, reservation) == 0x10);
static_assert(offsetof(CrtOldSmallHeader, pages) == 0x18);
static_assert(offsetof(CrtOldSmallHeader, trailing) == 0x2018);

extern CrtOldSmallHeader crt_old_small_header_0075db18;
extern CrtOldSmallHeader* crt_old_small_cursor_0075fb38;
extern std::uint32_t crt_old_small_empty_pages_00f9f4d0;
CrtOldSmallHeader* __cdecl create_old_small_region_006d2222();
void __cdecl release_old_small_region_006d2366(CrtOldSmallHeader*);
void __cdecl trim_old_small_heap_006d23bc(std::int32_t);
void* __cdecl allocate_old_small_page_006d2722(void*, std::uint32_t, std::uint32_t);
void check_crt_old_small_regions();
void check_crt_old_small_heap_data();

}
