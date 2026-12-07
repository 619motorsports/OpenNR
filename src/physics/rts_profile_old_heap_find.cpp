#include "rts_ptr32_compat.h"
#include "rts_profile_heap_backends.h"
#include <intrin.h>

namespace nr::physics {
// RTS 1001E021..1001E077, 87 bytes. Capture each output home at its native epoch.
__declspec(noinline) void* __cdecl rts_profile_old_heap_find_1001e021(void*, void**, void**) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word pointer = homes[0];
    const Word sentinel = nr::physics::rts_ptr_to_u32(rts_profile_old_region_1002cf20);
    Word region = sentinel;
    for (;;) {
        const Word begin = *reinterpret_cast<const volatile Word*>(region + 16u);
        if (pointer > begin) {
            const Word end = *reinterpret_cast<const volatile Word*>(region + 20u);
            if (pointer < end) break;
        }
        region = *reinterpret_cast<const volatile Word*>(region);
        if (region == sentinel) return nullptr;
    }
    if (pointer & 15u) return nullptr;
    const Word offset = pointer & 0xFFFu;
    if (offset < 0x100u) return nullptr;
    const Word region_output = homes[1];
    *reinterpret_cast<volatile Word*>(region_output) = region;
    const Word page_output = homes[2];
    const Word page = pointer & 0xFFFFF000u;
    *reinterpret_cast<volatile Word*>(page_output) = page;
    return reinterpret_cast<void*>(page + ((offset - 0x100u) >> 4u) + 8u);
}
}
