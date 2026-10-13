#include "crt_heap.h"

namespace nr2003::core {

void* __cdecl crt_allocate_006c683a(std::uint32_t size) {
    return crt_allocate_with_handler_006c684c(size, crt_new_handler_mode_00f9f4d4);
}

void* __cdecl crt_allocate_with_handler_006c684c(std::uint32_t size, std::int32_t enabled) {
    if (size > 0xFFFFFFE0) return nullptr;
    do {
        auto* allocation = crt_heap_allocate_006c6878(size);
        if (allocation) return allocation;
        if (enabled == 0) return nullptr;
    } while (crt_call_new_handler_006d2a77(size) != 0);
    return nullptr;
}

void* __cdecl crt_heap_allocate_006c6878(std::uint32_t size) {
    void* allocation = nullptr;
    const auto mode = crt_heap_mode_00faeb6c;
    if (mode == 3) {
        if (size <= crt_small_heap_threshold_00faeb64) {
            crt_lock_006d0236(9);
            __try { allocation = crt_small_heap_allocate_006d1655(size); }
            __finally { crt_unlock_006d0297(9); }
            if (allocation) return allocation;
        }
    } else if (mode == 2) {
        size = size == 0 ? 16 : (size + 15) & 0xFFFFFFF0;
        if (size <= crt_old_small_heap_threshold_0075fb3c) {
            crt_lock_006d0236(9);
            __try { allocation = crt_old_small_heap_allocate_006d251a(size >> 4); }
            __finally { crt_unlock_006d0297(9); }
            if (allocation) return allocation;
        }
        return HeapAlloc(crt_heap_handle_00faeb68, 0, size);
    }
    if (size == 0) size = 1;
    return HeapAlloc(crt_heap_handle_00faeb68, 0, (size + 15) & 0xFFFFFFF0);
}

}
