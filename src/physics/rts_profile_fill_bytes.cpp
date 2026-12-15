#include "rts_profile_heap_startup.h"
#include <cstring>
#include <intrin.h>

namespace nr::physics {
// RTS 1001E930..1001E987, 88 bytes. Read the fill BYTE only for a nonzero count.
__declspec(noinline) void* __cdecl rts_profile_fill_bytes_1001e930(void* dest_arg, std::int32_t value_arg, std::uint32_t count_arg) {
#ifndef _WIN32
    return std::memset(dest_arg, value_arg, count_arg);
#else
    (void)dest_arg; (void)value_arg; (void)count_arg;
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
#endif
}
}
