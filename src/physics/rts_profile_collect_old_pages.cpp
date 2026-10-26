#include "rts_profile_heap_backends.h"
#include <intrin.h>

namespace nr::physics {

#pragma optimize("", off)
// RTS 1001DF5F..1001E020, 194 bytes. Inactive regions retain the same node.
__declspec(noinline) void __cdecl rts_profile_collect_old_pages_1001df5f(std::uint32_t) {
    using Word = std::uint32_t;
    auto* remaining = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word sentinel = reinterpret_cast<Word>(rts_profile_old_region_1002cf20);
    Word node = *reinterpret_cast<const volatile Word*>(sentinel + 4u);
    for (;;) {
        if (*reinterpret_cast<const volatile Word*>(node + 0x10u) != 0xFFFFFFFFu) {
            Word released = 0;
            Word page = node + 0x2010u;
            Word offset = 0x3FF000u;
            for (;;) {
                if (*reinterpret_cast<const volatile Word*>(page) == 0xF0u) {
                    const Word memory = *reinterpret_cast<const volatile Word*>(node + 0x10u);
                    const Word status = static_cast<Word>(VirtualFree(
                        reinterpret_cast<void*>(memory + offset), 0x1000u, 0x4000u));
                    if (status != 0) {
                        auto* available = reinterpret_cast<volatile Word*>(page);
                        const Word original = *available;
                        *available = original | 0xFFFFFFFFu;
                        auto* empty_pages = reinterpret_cast<volatile Word*>(&rts_profile_old_empty_pages_10058d4c);
                        const Word count = *empty_pages;
                        *empty_pages = count - 1u;
                        const Word first = *reinterpret_cast<const volatile Word*>(node + 0xCu);
                        if (first == 0 || first > page) {
                            *reinterpret_cast<volatile Word*>(node + 0xCu) = page;
                        }
                        ++released;
                        const Word requested = *remaining;
                        *remaining = requested - 1u;
                        if (requested - 1u == 0) break;
                    }
                }
                offset -= 0x1000u;
                page -= 8u;
                if (static_cast<std::int32_t>(offset) < 0) break;
            }
            const Word current = node;
            node = *reinterpret_cast<const volatile Word*>(current + 4u);
            if (released != 0 &&
                *reinterpret_cast<const volatile Word*>(current + 0x18u) == 0xFFFFFFFFu) {
                Word index = 1;
                Word probe = current + 0x20u;
                while (*reinterpret_cast<const volatile Word*>(probe) == 0xFFFFFFFFu) {
                    ++index;
                    probe += 8u;
                    if (index >= 0x400u) break;
                }
                if (index == 0x400u) {
                    rts_profile_release_old_region_1001df09(reinterpret_cast<void*>(current));
                }
            }
        }
        if (node == *reinterpret_cast<const volatile Word*>(sentinel + 4u)) break;
        if (static_cast<std::int32_t>(*remaining) <= 0) break;
    }
}
#pragma optimize("", on)

}
