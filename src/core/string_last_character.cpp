#include "crt_strings.h"
#include <intrin.h>

namespace nr2003::core {
// Main 006C5B20..006C5B46, 39 bytes. Read the character BYTE after the complete forward scan.
__declspec(noinline) const char* __cdecl find_last_character_006c5b20(const char*, std::int32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word cursor = homes[0];
    Word remaining = 0xFFFFFFFFu;
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        ++cursor;
        --remaining;
    } while (remaining && byte != 0);
    Word scanned = 0u - (remaining + 1u);
    --cursor;
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        --cursor;
        --scanned;
        if (byte == character) break;
    } while (scanned);
    ++cursor;
    byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    return byte == character ? reinterpret_cast<const char*>(cursor) : nullptr;
}
}
