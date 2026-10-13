#include "crt_small_heap.h"

namespace nr2003::core {

void* __cdecl crt_small_heap_find_006d1301(void* allocation) {
    const auto count = crt_small_count_00faeb5c;
    auto position = reinterpret_cast<std::uintptr_t>(crt_small_headers_00faeb60);
    const auto end = position + count * 20U;
    while (position < end) {
        auto* header = reinterpret_cast<CrtSmallHeader*>(position);
        if (reinterpret_cast<std::uintptr_t>(allocation) -
            reinterpret_cast<std::uintptr_t>(header->reservation) < 0x100000U) return header;
        position += 20;
    }
    return nullptr;
}

}
