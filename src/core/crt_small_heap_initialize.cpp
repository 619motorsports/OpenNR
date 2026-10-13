#include "crt_small_heap.h"

namespace nr2003::core {

std::int32_t __cdecl initialize_small_heap_006d12b9(std::uint32_t threshold) {
    crt_small_headers_00faeb60 = static_cast<CrtSmallHeader*>(HeapAlloc(crt_heap_handle_00faeb68, 0, 0x140));
    if (!crt_small_headers_00faeb60) return 0;
    crt_small_deferred_00faeb58 = nullptr;
    crt_small_count_00faeb5c = 0;
    crt_small_cursor_00faeb50 = crt_small_headers_00faeb60;
    crt_small_heap_threshold_00faeb64 = threshold;
    crt_small_capacity_00faeb48 = 16;
    return 1;
}

}
