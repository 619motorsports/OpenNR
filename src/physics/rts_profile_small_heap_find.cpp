#include "rts_ptr32_compat.h"
#include "rts_profile_heap_backends.h"
#include <intrin.h>

namespace nr::physics {
// RTS 1001CEA4..1001CECE, 43 bytes. Reload the public pointer for each entry.
__declspec(noinline) void* __cdecl rts_profile_small_heap_find_1001cea4(void*) {
    using Word = std::uint32_t;
    const Word count = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_count_1005923c);
    Word entry = nr::physics::rts_ptr_to_u32(*reinterpret_cast<void* volatile*>(&rts_profile_small_heap_entries_10059240));
    const Word end = entry + count * 20u;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    while (entry < end) {
        const Word pointer = home[0];
        const Word begin = *reinterpret_cast<const volatile Word*>(entry + 12u);
        if (pointer - begin < 0x100000u) return reinterpret_cast<void*>(entry);
        entry += 20u;
    }
    return nullptr;
}
}
