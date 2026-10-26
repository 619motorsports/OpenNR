#include "rts_profile_heap.h"
#include <intrin.h>

namespace nr::physics {

// RTS 100191FC..100192F7, 252 bytes. Both protected allocations release lock 9 on unwind.
__declspec(noinline) void* __cdecl rts_profile_allocate_heap_100191fc(std::uint32_t) {
    using Word = std::uint32_t;
    auto* size_home = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word mode = *reinterpret_cast<const volatile Word*>(&rts_profile_heap_mode_1005924c);
    Word size;
    if (mode == 3u) {
        size = *size_home;
        const Word threshold = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_threshold_10059244);
        if (size <= threshold) {
            rts_profile_lock_1001a7ec(9);
            void* result = nullptr;
            __try {
                result = rts_profile_small_heap_allocate_1001d1f8(size);
            } __finally {
                rts_profile_unlock_1001a84d(9);
            }
            if (result != nullptr) return result;
        }
    } else if (mode == 2u) {
        const Word requested = *size_home;
        size = requested != 0u ? (requested + 15u) & 0xFFFFFFF0u : 16u;
        *size_home = size;
        const Word threshold = *reinterpret_cast<const volatile Word*>(&rts_profile_old_heap_threshold_1002ef44);
        if (size <= threshold) {
            rts_profile_lock_1001a7ec(9);
            void* result = nullptr;
            __try {
                result = rts_profile_old_heap_allocate_1001e0bd(size >> 4);
            } __finally {
                if (AbnormalTermination()) {
                    const Word unwind_size = *size_home;
                    (void)unwind_size;
                }
                rts_profile_unlock_1001a84d(9);
            }
            if (result != nullptr) return result;
        }
        const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        return HeapAlloc(heap, 0, size);
    }
    size = *size_home;
    if (size == 0u) size = 1u;
    size = (size + 15u) & 0xFFFFFFF0u;
    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    return HeapAlloc(heap, 0, size);
}

}
