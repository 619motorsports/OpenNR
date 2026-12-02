#include "crt_strings.h"

#include <cstring>

namespace {
bool has_zero_byte(std::uint32_t word) {
    return ((word - 0x01010101u) & ~word & 0x80808080u) != 0;
}
}

// Align the scan so a word load cannot cross a page.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
static const char* __cdecl find_character_006c5ca0(const char* input, std::int32_t character) {
#else
namespace nr2003::core {
const char* __cdecl find_character_006c6190(const char* input, std::int32_t character) {
#endif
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

// The substring scan is byte-identical in stock Main and Server.
// Resume at the second byte after a failed match.
#if defined(NR2003_SERVER_FOREGROUND)
const char* __cdecl find_string_006c5420(const char* input, const char* pattern) {
#else
const char* __cdecl find_string_006c5910(const char* input, const char* pattern) {
#endif
    const auto first = pattern[0];
    if (!first) return input;
    const auto second = pattern[1];
#if defined(NR2003_SERVER_FOREGROUND)
    if (!second) return find_character_006c5ca0(input, static_cast<std::uint8_t>(first));
#else
    if (!second) return find_character_006c6190(input, static_cast<std::uint8_t>(first));
#endif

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
