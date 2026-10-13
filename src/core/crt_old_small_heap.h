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
void check_crt_old_small_heap_data();

}
