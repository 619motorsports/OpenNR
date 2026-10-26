#include "ogl_heap_selector.h"

namespace nr::graphics {

// rend_ogl.dll 10059DB0..10059DE7, 56 bytes. Scan left before reading the right public word.
__declspec(noinline) int __cdecl compare_ogl_selector_prefix_10059db0(
    const char* volatile left_home, const char* volatile right_home, std::uint32_t volatile count_home) {
    const auto limit = count_home;
    if (limit == 0) return 0;
    const auto left = reinterpret_cast<std::uintptr_t>(left_home);
    auto scanned = left;
    std::uint32_t length = 0;
    do {
        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(scanned);
        ++scanned;
        ++length;
        if (byte == 0) break;
    } while (length != limit);
    auto first = left;
    auto second = reinterpret_cast<std::uintptr_t>(right_home);
    do {
        const auto right = *reinterpret_cast<const volatile std::uint8_t*>(second);
        const auto left_byte = *reinterpret_cast<const volatile std::uint8_t*>(first);
        ++second;
        ++first;
        --length;
        if (right != left_byte) break;
    } while (length != 0);
    const auto right = *reinterpret_cast<const volatile std::uint8_t*>(second - 1u);
    const auto left_byte = *reinterpret_cast<const volatile std::uint8_t*>(first - 1u);
    return right > left_byte ? -1 : right < left_byte ? 1 : 0;
}

// rend_ogl.dll 10059D00..10059D7F, 128 bytes. Keep candidate and public needle reloads.
#pragma optimize("g",off)
__declspec(noinline) const char* __cdecl find_ogl_substring_10059d00(
    const char* volatile text_home, const char* volatile needle_home) {
    using U = std::uintptr_t;
    const U needle = reinterpret_cast<U>(needle_home);
    const auto first = *reinterpret_cast<const volatile std::uint8_t*>(needle);
    U candidate = reinterpret_cast<U>(text_home);
    if (first == 0) return reinterpret_cast<const char*>(candidate);
    const auto second = *reinterpret_cast<const volatile std::uint8_t*>(needle + 1u);
    if (second == 0) {
        // Keep the canonical call from rewriting the public needle home.
        const char* volatile result = find_ogl_character_1005c640(text_home, first);
        return result;
    }
    U cursor;
    U pattern;
    std::uint8_t byte;
    std::uint8_t following;
next_candidate:
    cursor = candidate;
    pattern = reinterpret_cast<U>(needle_home);
    byte = *reinterpret_cast<const volatile std::uint8_t*>(candidate);
    ++cursor;
compare_first:
    if (byte == first) goto compare_second;
    if (byte == 0) return nullptr;
    byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    ++cursor;
    goto compare_first;
compare_second:
    byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    ++cursor;
    if (byte != second) goto compare_first;
    candidate = cursor - 1u;
compare_pair:
    following = *reinterpret_cast<const volatile std::uint8_t*>(pattern + 2u);
    if (following == 0) return reinterpret_cast<const char*>(candidate - 1u);
    byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    cursor += 2u;
    if (byte != following) goto next_candidate;
    byte = *reinterpret_cast<const volatile std::uint8_t*>(pattern + 3u);
    if (byte == 0) return reinterpret_cast<const char*>(candidate - 1u);
    following = *reinterpret_cast<const volatile std::uint8_t*>(cursor - 1u);
    pattern += 2u;
    if (byte == following) goto compare_pair;
    goto next_candidate;
}
#pragma optimize("",on)

}
