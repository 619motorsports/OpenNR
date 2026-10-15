#include "rts_deferred_loader.h"

namespace nr::physics {

// rts.dll 0x10017b04, 164 bytes. The actual thread record owns the tokenizer cursor at offset 24.
char* __cdecl rts_strtok_10017b04(char* text, const char* delimiters) {
    auto* thread = rts_getptd();
    std::uint32_t words[8]{};
    auto* accepted = reinterpret_cast<std::uint8_t*>(words);
    auto* set = reinterpret_cast<const volatile std::uint8_t*>(delimiters);
    std::uint8_t character;
    do {
        character = *set++;
        accepted[character >> 3] |= static_cast<std::uint8_t>(1U << (character & 7));
    } while (character != 0);
    auto* saved = reinterpret_cast<char* volatile*>(reinterpret_cast<std::uintptr_t>(thread) + 24);
    if (text == nullptr) text = *saved;
    auto* cursor = reinterpret_cast<volatile std::uint8_t*>(text);
    for (;;) {
        character = *cursor;
        if ((accepted[character >> 3] & (1U << (character & 7))) == 0 || character == 0) break;
        ++cursor;
    }
    auto* token = cursor;
    for (;;) {
        character = *cursor;
        if (character == 0) break;
        if ((accepted[character >> 3] & (1U << (character & 7))) != 0) {
            *cursor &= 0;
            ++cursor;
            break;
        }
        ++cursor;
    }
    *saved = reinterpret_cast<char*>(const_cast<std::uint8_t*>(cursor));
    return token != cursor ? reinterpret_cast<char*>(const_cast<std::uint8_t*>(token)) : nullptr;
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
