#include "rts_profile_heap_startup.h"

namespace nr::physics {
#pragma optimize("", off)
// RTS 1001C78F..1001C836, 168 bytes. Retain cached API pointers and live fields.
__declspec(noinline) std::uint32_t __cdecl rts_profile_destroy_heap_1001c78f() {
    using Word = std::uint32_t;
    const Word mode = *reinterpret_cast<const volatile Word*>(&rts_profile_heap_mode_1005924c);
    if (mode == 3) {
        const auto count = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_small_heap_count_1005923c);
        const auto free_entry = &HeapFree;
        if (count > 0) {
            const Word entries = reinterpret_cast<Word>(*reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240));
            const auto release = &VirtualFree;
            Word cell = entries + 12u;
            Word index = 0;
            for (;;) {
                const Word first = *reinterpret_cast<const volatile Word*>(cell);
                release(reinterpret_cast<void*>(first), 0x100000u, 0x4000u);
                const Word second = *reinterpret_cast<const volatile Word*>(cell);
                release(reinterpret_cast<void*>(second), 0, 0x8000u);
                const Word metadata = *reinterpret_cast<const volatile Word*>(cell + 4u);
                const HANDLE current = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
                free_entry(current, 0, reinterpret_cast<void*>(metadata));
                cell += 20u;
                ++index;
                const auto live_count = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_small_heap_count_1005923c);
                if (static_cast<std::int32_t>(index) >= live_count) break;
            }
        }
        const Word entries = reinterpret_cast<Word>(*reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240));
        const HANDLE current = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        free_entry(current, 0, reinterpret_cast<void*>(entries));
    } else if (mode == 2) {
        const Word sentinel = reinterpret_cast<Word>(rts_profile_old_region_1002cf20);
        Word node = sentinel;
        do {
            const Word region = *reinterpret_cast<const volatile Word*>(node + 16u);
            if (region) VirtualFree(reinterpret_cast<void*>(region), 0, 0x8000u);
            node = *reinterpret_cast<const volatile Word*>(node);
        } while (node != sentinel);
    }
    const HANDLE current = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    return static_cast<Word>(HeapDestroy(current));
}
#pragma optimize("", on)
}
