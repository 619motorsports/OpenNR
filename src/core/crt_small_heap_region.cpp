#include "crt_small_heap.h"

namespace nr2003::core {

const CrtSmallHeapState main_small_heap{
    crt_heap_handle_00faeb68, crt_small_capacity_00faeb48, crt_small_deferred_group_00faeb4c,
    crt_small_cursor_00faeb50, crt_small_deferred_00faeb58, crt_small_count_00faeb5c, crt_small_headers_00faeb60
};

// Main 006D195E, Server 006D146E.
CrtSmallHeader* create_small_region(const CrtSmallHeapState& state) {
    if (state.count == state.capacity) {
        auto* expanded = static_cast<CrtSmallHeader*>(HeapReAlloc(state.heap, 0,
            state.headers, (state.capacity * 5U + 0x50U) * 4U));
        if (!expanded) return nullptr;
        state.capacity += 16;
        state.headers = expanded;
    }
    auto* header = state.headers + state.count;
    header->region = static_cast<CrtSmallRegion*>(HeapAlloc(state.heap, HEAP_ZERO_MEMORY, 0x41C4));
    if (header->region) {
        header->reservation = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 0x100000, MEM_RESERVE, PAGE_READWRITE));
        if (header->reservation) {
            header->available_groups = 0xFFFFFFFF;
            header->first_bins = 0;
            header->second_bins = 0;
            ++state.count;
            header->region->active_group = -1;
            return header;
        }
        HeapFree(state.heap, 0, header->region);
    }
    return nullptr;
}

CrtSmallHeader* __cdecl create_small_region_006d195e() { return create_small_region(main_small_heap); }

}
