#include "rts_profile_heap_backends.h"

namespace nr::physics {

#pragma optimize("", off)
// RTS 1001DF09..1001DF5E, 86 bytes. Reload links after the release callback.
__declspec(noinline) std::uint32_t __cdecl rts_profile_release_old_region_1001df09(void* region) {
    using Word = std::uint32_t;
    const Word node = reinterpret_cast<Word>(region);
    const Word memory = *reinterpret_cast<const volatile Word*>(node + 0x10u);
    Word result = static_cast<Word>(VirtualFree(reinterpret_cast<void*>(memory), 0, 0x8000u));
    const Word current = reinterpret_cast<Word>(
        *reinterpret_cast<std::uint32_t* volatile*>(&rts_profile_old_current_1002ef40));
    if (current == node) {
        result = *reinterpret_cast<const volatile Word*>(node + 4u);
        *reinterpret_cast<std::uint32_t* volatile*>(&rts_profile_old_current_1002ef40) =
            reinterpret_cast<std::uint32_t*>(result);
    }
    const Word sentinel = reinterpret_cast<Word>(rts_profile_old_region_1002cf20);
    if (node != sentinel) {
        const Word previous = *reinterpret_cast<const volatile Word*>(node + 4u);
        const Word next = *reinterpret_cast<const volatile Word*>(node);
        *reinterpret_cast<volatile Word*>(previous) = next;
        const Word current_next = *reinterpret_cast<const volatile Word*>(node);
        const Word current_previous = *reinterpret_cast<const volatile Word*>(node + 4u);
        *reinterpret_cast<volatile Word*>(current_next + 4u) = current_previous;
        const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        return static_cast<Word>(HeapFree(heap, 0, reinterpret_cast<void*>(node)));
    }
    auto* memory_field = reinterpret_cast<volatile Word*>(sentinel + 0x10u);
    const Word original = *memory_field;
    *memory_field = original | 0xFFFFFFFFu;
    return result;
}
#pragma optimize("", on)

}
