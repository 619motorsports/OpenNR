#include "rts_profile_heap_startup.h"

namespace nr::physics {
// RTS 1001CE5C..1001CEA3, 72 bytes. Read the threshold home after allocation publication.
__declspec(noinline) std::int32_t __cdecl rts_profile_initialize_small_heap_1001ce5c(std::uint32_t volatile threshold_home) {
    using Word = std::uint32_t;
    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    void* const entries = HeapAlloc(heap, 0, 0x140u);
    *reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240) = entries;
    if (!entries) return 0;
    const Word threshold = threshold_home;
    const Word unused = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_unused_10059238);
    *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_unused_10059238) = unused & 0u;
    const Word count = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_count_1005923c);
    *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_count_1005923c) = count & 0u;
    *reinterpret_cast<void* volatile*>(&rts_profile_small_heap_cursor_10059230) = entries;
    *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_threshold_10059244) = threshold;
    *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_capacity_10059228) = 16u;
    return 1;
}
}
