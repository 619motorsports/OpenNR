#include "rts_profile_heap_backends.h"

namespace nr::physics {

// RTS 1001D501..1001D5B1, 177 bytes. Reload global count only after entry-array growth.
#pragma runtime_checks("", off)
#pragma optimize("", off)
__declspec(noinline) void* __cdecl rts_profile_create_small_region_1001d501() {
    using Word = std::uint32_t;
    Word count = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_count_1005923c);
    const Word capacity = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_capacity_10059228);
    if (count == capacity) {
        const Word bytes = (capacity * 5u + 80u) * 4u;
        void* const entries = *reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240);
        const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        void* const resized = HeapReAlloc(heap, 0, entries, bytes);
        if (resized == nullptr) return nullptr;
        *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_capacity_10059228) += 16u;
        *reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240) = resized;
        count = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_count_1005923c);
    }
    const Word entries = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_entries_10059240);
    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    const Word region = entries + count * 20u;
    void* const metadata = HeapAlloc(heap, 8, 0x41c4u);
    *reinterpret_cast<volatile Word*>(region + 16u) = reinterpret_cast<Word>(metadata);
    if (metadata == nullptr) return nullptr;
    void* const reserved = VirtualAlloc(nullptr, 0x100000u, 0x2000u, 4);
    *reinterpret_cast<volatile Word*>(region + 12u) = reinterpret_cast<Word>(reserved);
    if (reserved == nullptr) {
        void* const released = *reinterpret_cast<void* volatile*>(region + 16u);
        const HANDLE release_heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        HeapFree(release_heap, 0, released);
        return nullptr;
    }
    *reinterpret_cast<volatile Word*>(region + 8u) |= 0xffffffffu;
    *reinterpret_cast<volatile Word*>(region) = 0;
    *reinterpret_cast<volatile Word*>(region + 4u) = 0;
    *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_count_1005923c) += 1u;
    const Word final_metadata = *reinterpret_cast<const volatile Word*>(region + 16u);
    *reinterpret_cast<volatile Word*>(final_metadata) |= 0xffffffffu;
    return reinterpret_cast<void*>(region);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
