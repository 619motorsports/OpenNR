#include "../platform/ptr32.h"
#include "crt_heap_startup.h"

#pragma runtime_checks("", off)
// Optimized imports can cache the live mode-two VirtualFree target.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006D0F82..006D1029. Keep cached targets and late region reads distinct.
__declspec(noinline) void __cdecl crt_destroy_heap_006d0f82() {
    using Word = std::uint32_t;
    auto* const mode = static_cast<const volatile std::int32_t*>(&crt_heap_mode_00faeb6c);
    auto* const count = reinterpret_cast<const volatile std::int32_t*>(&crt_small_count_00faeb5c);
    auto* const headers = reinterpret_cast<const volatile Word*>(&crt_small_headers_00faeb60);
    auto* const heap = static_cast<HANDLE const volatile*>(&crt_heap_handle_00faeb68);
    const auto selected_mode = *mode;
    if (selected_mode == 3) {
        const auto initial_count = *count;
        auto* const volatile free_heap = &HeapFree;
        if (initial_count > 0) {
            Word cursor = *headers;
            auto* const volatile free_virtual = &VirtualFree;
            cursor += 12u;
            Word index = 0;
            do {
                auto reservation = *reinterpret_cast<const volatile Word*>(cursor);
                free_virtual(reinterpret_cast<void*>(reservation), 0x100000, 0x4000);
                reservation = *reinterpret_cast<const volatile Word*>(cursor);
                free_virtual(reinterpret_cast<void*>(reservation), 0, 0x8000);
                const auto region = *reinterpret_cast<const volatile Word*>(cursor + 4u);
                const auto handle = *heap;
                free_heap(handle, 0, reinterpret_cast<void*>(region));
                cursor += 20u;
                ++index;
            } while (static_cast<std::int32_t>(index) < *count);
        }
        const auto storage = *headers;
        const auto handle = *heap;
        free_heap(handle, 0, reinterpret_cast<void*>(storage));
    } else if (selected_mode == 2) {
        const Word head = nr::platform::ptr_to_u32(&crt_old_small_header_0075db18);
        Word cursor = head;
        do {
            const auto reservation = *reinterpret_cast<const volatile Word*>(cursor + 16u);
            if (reservation != 0)
                VirtualFree(reinterpret_cast<void*>(reservation), 0, 0x8000);
            cursor = *reinterpret_cast<const volatile Word*>(cursor);
        } while (cursor != head);
    }
    const auto handle = *heap;
    HeapDestroy(handle);
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
