#include "crt_strings.h"

#include <cstring>

namespace nr2003::core {

namespace {
bool has_zero_byte(std::uint32_t word) {
    return ((word - 0x01010101u) & ~word & 0x80808080u) != 0;
}
}

// NR2003.exe 006C6190. Align the scan so a word load cannot cross a page.
const char* __cdecl find_character_006c6190(const char* input, std::int32_t character) {
    const auto target = static_cast<std::uint8_t>(character);
    auto* cursor = reinterpret_cast<const std::uint8_t*>(input);
    while (reinterpret_cast<std::uintptr_t>(cursor) & 3u) {
        if (*cursor == target) return reinterpret_cast<const char*>(cursor);
        if (!*cursor) return nullptr;
        ++cursor;
    }
    const auto repeated = 0x01010101u * target;
    for (;; cursor += 4) {
        std::uint32_t word;
        std::memcpy(&word, cursor, sizeof(word));
        if (!has_zero_byte(word ^ repeated) && !has_zero_byte(word)) continue;

        for (unsigned lane = 0; lane != 4; ++lane, word >>= 8) {
            const auto value = static_cast<std::uint8_t>(word);
            if (value == target) return reinterpret_cast<const char*>(cursor + lane);
            if (!value) return nullptr;
        }
    }
}

// NR2003.exe 006C5910. Resume at the second byte after a failed match.
const char* __cdecl find_string_006c5910(const char* input, const char* pattern) {
    const auto first = pattern[0];
    if (!first) return input;
    const auto second = pattern[1];
    if (!second) return find_character_006c6190(input, static_cast<std::uint8_t>(first));

    for (auto* start = input; *start; ++start) {
        if (start[0] != first || start[1] != second) continue;
        auto* expected = pattern + 2;
        auto* current = start + 2;
        while (*expected && *current == *expected) {
            ++current;
            ++expected;
        }
        if (!*expected) return start;
    }
    return nullptr;
}

}
