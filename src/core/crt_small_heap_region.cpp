#include "crt_small_heap.h"

namespace nr2003::core {

CrtSmallHeader* __cdecl create_small_region_006d195e() {
    if (crt_small_count_00faeb5c == crt_small_capacity_00faeb48) {
        auto* expanded = static_cast<CrtSmallHeader*>(HeapReAlloc(crt_heap_handle_00faeb68, 0,
            crt_small_headers_00faeb60, (crt_small_capacity_00faeb48 * 5U + 0x50U) * 4U));
        if (!expanded) return nullptr;
        crt_small_capacity_00faeb48 += 16;
        crt_small_headers_00faeb60 = expanded;
    }
    auto* header = reinterpret_cast<CrtSmallHeader*>(reinterpret_cast<std::uintptr_t>(crt_small_headers_00faeb60)
        + crt_small_count_00faeb5c * 20U);
    header->region = static_cast<CrtSmallRegion*>(HeapAlloc(crt_heap_handle_00faeb68, HEAP_ZERO_MEMORY, 0x41C4));
    if (header->region) {
        header->reservation = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 0x100000, MEM_RESERVE, PAGE_READWRITE));
        if (header->reservation) {
            header->available_groups = 0xFFFFFFFF;
            header->first_bins = 0;
            header->second_bins = 0;
            ++crt_small_count_00faeb5c;
            header->region->active_group = -1;
            return header;
        }
        HeapFree(crt_heap_handle_00faeb68, 0, header->region);
    }
    return nullptr;
}

}
