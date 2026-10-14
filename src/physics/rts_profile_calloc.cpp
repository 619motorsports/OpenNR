#include "rts_profile_thread_allocation.h"

namespace nr::physics {

// rts.dll 0x1001f6de, CRT calloc, including both original cleanup paths.
void* __cdecl rts_calloc(std::uint32_t count, std::uint32_t size) {
    // The original multiply wraps to 32 bits without an overflow check.
    const auto requested = count * size;
    auto rounded = requested;
    if (rounded <= 0xffffffe0) {
        if (rounded == 0) rounded = 1;
        rounded = (rounded + 15) & 0xfffffff0;
    }

    do {
        void* allocation = nullptr;
        if (rounded <= 0xffffffe0) {
            const auto mode = rts_profile_heap_mode_1005924c;
            if (mode == 3) {
                if (requested <= rts_profile_small_heap_threshold_10059244) {
                    rts_profile_lock_1001a7ec(9);
                    __try { allocation = rts_profile_small_heap_allocate_1001d1f8(requested); }
                    __finally { rts_profile_unlock_1001a84d(9); }
                    if (allocation != nullptr) rts_profile_fill_bytes_1001e930(allocation, 0, requested);
                }
            } else if (mode == 2 && rounded <= rts_profile_old_heap_threshold_1002ef44) {
                rts_profile_lock_1001a7ec(9);
                __try { allocation = rts_profile_old_heap_allocate_1001e0bd(rounded >> 4); }
                __finally { rts_profile_unlock_1001a84d(9); }
                if (allocation != nullptr) rts_profile_fill_bytes_1001e930(allocation, 0, rounded);
            }
            if (allocation != nullptr) return allocation;
            allocation = HeapAlloc(rts_profile_heap_handle_10059248, HEAP_ZERO_MEMORY, rounded);
        }
        if (allocation != nullptr) return allocation;
        if (rts_profile_new_handler_mode_10058d54 == 0) return nullptr;
    } while (rts_callnewh(rounded) != 0);
    return nullptr;
}

}
