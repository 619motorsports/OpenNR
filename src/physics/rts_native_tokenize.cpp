#include "rts_deferred_loader.h"

namespace nr::physics {

// 10017B04. The private CRT keeps one continuation pointer per thread.
char* __cdecl rts_strtok_10017b04(char* text, const char* separators) {
    auto* const thread = static_cast<std::uint8_t*>(rts_getptd());
    auto& next = *reinterpret_cast<char**>(thread + 0x18);
    std::uint8_t bits[32]{};
    std::uint8_t ch;
    do {
        ch = static_cast<std::uint8_t>(*separators++);
        bits[ch >> 3] |= static_cast<std::uint8_t>(1u << (ch & 7));
    } while (ch);
    const auto is_separator = [&](std::uint8_t byte) {
        return (bits[byte >> 3] & (1u << (byte & 7))) != 0;
    };

    auto* cursor = text ? text : next;
    while (*cursor && is_separator(static_cast<std::uint8_t>(*cursor))) ++cursor;
    auto* const first = cursor;
    while (*cursor && !is_separator(static_cast<std::uint8_t>(*cursor))) ++cursor;
    if (*cursor) *cursor++ = '\0';
    next = cursor;
    return first != cursor ? first : nullptr;
}

// rts.dll 0x10017bb0, 62 bytes. The complete local bitmap holds all 256 possible BYTE values.
std::uint32_t __cdecl rts_strspn_10017bb0(const char* text, const char* accepted) {
    std::uint32_t bits[8]{};
    auto* set = reinterpret_cast<const volatile std::uint8_t*>(accepted);
    for (;;) {
        const auto character = *set;
        if (character == 0) break;
        ++set;
        bits[character >> 5] |= 1U << (character & 31);
    }
    auto* cursor = reinterpret_cast<const volatile std::uint8_t*>(text);
    std::uint32_t length = 0;
    for (;;) {
        const auto character = *cursor;
        if (character == 0) return length;
        ++cursor;
        if ((bits[character >> 5] & (1U << (character & 31))) == 0) return length;
        ++length;
    }
}

}
