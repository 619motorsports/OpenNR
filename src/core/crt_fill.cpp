#include "crt_heap.h"
#include <intrin.h>

namespace nr2003::core {
// Main 006D5D40..006D5D97, 88 bytes. Read the fill BYTE only for a nonzero count.
__declspec(noinline) void* __cdecl crt_fill_006d5d40(void*, std::int32_t, std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[2];
    Word destination = homes[0];
    if (remaining) {
        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
        if (remaining >= 4) {
            Word alignment = (0u - destination) & 3u;
            remaining -= alignment;
            while (alignment) {
                *reinterpret_cast<volatile std::uint8_t*>(destination) = byte;
                ++destination;
                --alignment;
            }
            const Word value = static_cast<Word>(byte) * 0x01010101u;
            Word words = remaining >> 2;
            while (words) {
                *reinterpret_cast<volatile Word*>(destination) = value;
                destination += 4u;
                --words;
            }
            remaining &= 3u;
        }
        while (remaining) {
            *reinterpret_cast<volatile std::uint8_t*>(destination) = byte;
            ++destination;
            --remaining;
        }
    }
    return reinterpret_cast<void*>(homes[0]);
}
}
