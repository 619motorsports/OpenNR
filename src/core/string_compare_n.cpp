#include "crt_strings.h"
#include <intrin.h>

namespace nr2003::core {
// Main 006C4FE0..006C5017, 56 bytes. Scan the first string before reading the second pointer home.
__declspec(noinline) std::int32_t __cdecl compare_n_006c4fe0(const char*, const char*, std::size_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[2];
    if (!remaining) return 0;
    const Word first = homes[0];
    Word cursor = first;
    Word scanned = 0;
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        ++cursor;
        ++scanned;
        --remaining;
    } while (remaining && byte != 0);
    Word right = homes[1];
    Word left = first;
    do {
        const auto second_byte = *reinterpret_cast<const volatile std::uint8_t*>(right);
        ++right;
        const auto first_byte = *reinterpret_cast<const volatile std::uint8_t*>(left);
        ++left;
        --scanned;
        if (second_byte != first_byte) break;
    } while (scanned);
    const auto second_byte = *reinterpret_cast<const volatile std::uint8_t*>(right - 1u);
    const auto first_byte = *reinterpret_cast<const volatile std::uint8_t*>(left - 1u);
    return first_byte == second_byte ? 0 : first_byte < second_byte ? -1 : 1;
}
}
