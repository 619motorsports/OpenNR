#include "crt_strings.h"
#include <intrin.h>

namespace nr2003::core {
// Main 006C5B20..006C5B46, 39 bytes. Read the character BYTE after the complete forward scan.
__declspec(noinline) const char* __cdecl find_last_character_006c5b20(const char* text, std::int32_t target) {
#ifndef _WIN32
    if (text == nullptr) return nullptr;
    const auto needle = static_cast<std::uint8_t>(target);
    const char* found = nullptr;
    const auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    for (;;) {
        const auto byte = *cursor;
        if (byte == needle) found = reinterpret_cast<const char*>(const_cast<const std::uint8_t*>(cursor));
        if (byte == 0) break;
        ++cursor;
    }
    return found;
#else
    (void)text;
    (void)target;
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
#endif
}
}
