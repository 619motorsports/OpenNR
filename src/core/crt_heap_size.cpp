#include "crt_heap.h"


namespace nr2003::core {

std::uint32_t __cdecl crt_heap_size_006cc3be(void* allocation) {
    const auto mode = crt_heap_mode_00faeb6c;
    if (mode == 3) {
        void* owner = nullptr;
        std::uint32_t size = 0;
        crt_lock_006d0236(9);
        __try {
            owner = crt_small_heap_find_006d1301(allocation);
            if (owner) {
                const auto* size_field = reinterpret_cast<const std::uint32_t*>(
                    static_cast<const std::uint8_t*>(allocation) - sizeof(std::uint32_t));
                size = *size_field - 9;
            }
        } __finally {
            crt_unlock_006d0297(9);
        }
        if (owner) return size;
    } else if (mode == 2) {
        void* region = nullptr;
        void* page = nullptr;
        void* metadata = nullptr;
        std::uint32_t size = 0;
        crt_lock_006d0236(9);
        __try {
            metadata = crt_old_small_heap_find_006d247e(allocation, &region, &page);
            if (metadata) {
                size = static_cast<std::uint32_t>(
                    *static_cast<const std::uint8_t*>(metadata)) << 4;
            }
        } __finally {
            crt_unlock_006d0297(9);
        }
        if (metadata) return size;
    }
    return static_cast<std::uint32_t>(HeapSize(crt_heap_handle_00faeb68, 0, allocation));
}

}
