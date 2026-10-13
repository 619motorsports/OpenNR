#include "crt_heap.h"

namespace nr2003::core {

void* __cdecl crt_callocate_006d2a92(std::uint32_t count, std::uint32_t size) {
    const auto requested = count * size;
    auto rounded = requested;
    if (rounded <= 0xFFFFFFE0) {
        if (rounded == 0) rounded = 1;
        rounded = (rounded + 15) & 0xFFFFFFF0;
    }
    do {
        void* allocation = nullptr;
        if (rounded <= 0xFFFFFFE0) {
            const auto mode = crt_heap_mode_00faeb6c;
            if (mode == 3) {
                if (requested <= crt_small_heap_threshold_00faeb64) {
                    crt_lock_006d0236(9);
                    __try { allocation = crt_small_heap_allocate_006d1655(requested); }
                    __finally { crt_unlock_006d0297(9); }
                    if (allocation) crt_fill_006d5d40(allocation, 0, requested);
                }
            } else if (mode == 2 && rounded <= crt_old_small_heap_threshold_0075fb3c) {
                crt_lock_006d0236(9);
                __try { allocation = crt_old_small_heap_allocate_006d251a(rounded >> 4); }
                __finally { crt_unlock_006d0297(9); }
                if (allocation) crt_fill_006d5d40(allocation, 0, rounded);
            }
            if (allocation) return allocation;
            allocation = HeapAlloc(crt_heap_handle_00faeb68, HEAP_ZERO_MEMORY, rounded);
        }
        if (allocation) return allocation;
        if (crt_new_handler_mode_00f9f4d4 == 0) return nullptr;
    } while (crt_call_new_handler_006d2a77(rounded) != 0);
    return nullptr;
}

}
