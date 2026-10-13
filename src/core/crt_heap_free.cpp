#include "crt_heap.h"

namespace nr2003::core {

void __cdecl crt_free_006c6751(void* allocation) {
    if (!allocation) return;
    void* owner = nullptr;
    const auto mode = crt_heap_mode_00faeb6c;
    if (mode == 3) {
        crt_lock_006d0236(9);
        __try {
            owner = crt_small_heap_find_006d1301(allocation);
            if (owner) crt_small_heap_free_006d132c(owner, allocation);
        } __finally { crt_unlock_006d0297(9); }
        if (owner) return;
    } else if (mode == 2) {
        void* region;
        void* map;
        crt_lock_006d0236(9);
        __try {
            owner = crt_old_small_heap_find_006d247e(allocation, &region, &map);
            if (owner) crt_old_small_heap_free_006d24d5(region, map, owner);
        } __finally { crt_unlock_006d0297(9); }
        if (owner) return;
    }
    HeapFree(crt_heap_handle_00faeb68, 0, allocation);
}

}
