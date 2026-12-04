#include "rts_profile_heap_backends.h"
#include <intrin.h>

namespace nr::physics {

#pragma optimize("", off)
// RTS 1001E078..1001E0BC, 69 bytes. Keep the BYTE clear and late counter read.
__declspec(noinline) void __cdecl rts_profile_old_heap_free_1001e078(void*, void*, void*) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word region = homes[0];
    const Word page = homes[1];
    const Word memory = *reinterpret_cast<const volatile Word*>(region + 0x10u);
    const auto index = static_cast<std::int32_t>(page - memory) >> 12;
    const Word slot = region + static_cast<Word>(index) * 8u + 0x18u;
    const Word allocation = homes[2];
    const Word released = *reinterpret_cast<const volatile std::uint8_t*>(allocation);
    auto* available = reinterpret_cast<volatile Word*>(slot);
    const Word previous = *available;
    *available = previous + released;
    auto* allocation_byte = reinterpret_cast<volatile std::uint8_t*>(allocation);
    const auto original = *allocation_byte;
    *allocation_byte = static_cast<std::uint8_t>(original & 0u);
    const bool empty = *available == 0xF0u;
    *reinterpret_cast<volatile Word*>(slot + 4u) = 0xF1u;
    if (empty) {
        auto* count = &rts_profile_old_empty_pages_10058d4c;
        const Word previous_count = *reinterpret_cast<volatile Word*>(count);
        *reinterpret_cast<volatile Word*>(count) = previous_count + 1u;
        if (*reinterpret_cast<const volatile Word*>(count) == 0x20u) {
            rts_profile_collect_old_pages_1001df5f(0x10u);
        }
    }
}
#pragma optimize("", on)

}
