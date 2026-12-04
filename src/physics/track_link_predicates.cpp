#include "track_links.h"
#include <intrin.h>

namespace nr::physics {

// Main 0051236A..005123BC, 83 bytes. Reload the count and bounds home after each rejected edge.
__declspec(noinline) std::uint8_t __cdecl track_bounds_overlap_0051236a(const void*, const void*) {
    using Word = std::uint32_t;
    using Query = std::uint8_t (__cdecl*)(Word, Word, Word, Word, const void*);
    const auto query = reinterpret_cast<Query>(&track_line_bounds_overlap_005123ca);
    auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word polygon = home[0];
    auto count = *reinterpret_cast<const volatile std::int32_t*>(polygon);
    if (count <= 0) return 0;
    Word index = 0;
    Word cursor = polygon + 4u;
    do {
        const Word next = index + 1u;
        const auto wrapped = static_cast<Word>(static_cast<std::int32_t>(next) % count);
        const Word bounds = home[1];
        const Word first_y = *reinterpret_cast<const volatile Word*>(cursor + 0x20u);
        const Word second_y = *reinterpret_cast<const volatile Word*>(polygon + 4u * wrapped + 0x24u);
        const Word second_x = *reinterpret_cast<const volatile Word*>(polygon + 4u * wrapped + 4u);
        const Word first_x = *reinterpret_cast<const volatile Word*>(cursor);
        if (query(first_x, first_y, second_x, second_y, reinterpret_cast<const void*>(bounds))) return 1;
        count = *reinterpret_cast<const volatile std::int32_t*>(polygon);
        index = next;
        cursor += 4u;
    } while (static_cast<std::int32_t>(index) < count);
    return 0;
}


}

