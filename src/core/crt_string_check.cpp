#include "crt_strings.h"

#include <array>
#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_string_search() {
    assert(compare_n_006c4fe0(nullptr, nullptr, 0) == 0);
    for (unsigned left = 0; left < 256; ++left) {
        for (unsigned right = 0; right < 256; ++right) {
            const char first[] = {static_cast<char>(left), 'x', 0};
            const char second[] = {static_cast<char>(right), 'x', 0};
            const auto expected = left < right ? -1 : left > right ? 1 : 0;
            assert(compare_n_006c4fe0(first, second, 0) == 0);
            assert(compare_n_006c4fe0(first, second, 1) == expected);
            assert(compare_n_006c4fe0(first, second, 3) == expected);
        }
    }
    const char first[] = {'a', 'b', 'c', 'd'};
    const char second[] = {'a', 'b', 'c', 'e'};
    assert(compare_n_006c4fe0(first, second, 3) == 0);
    assert(compare_n_006c4fe0(first, second, 4) == -1);
    assert(compare_n_006c4fe0(second, first, 4) == 1);
    assert(compare_n_006c4fe0("ab", "aba", 64) == -1);
    assert(compare_n_006c4fe0("aba", "ab", 64) == 1);
    alignas(4) std::array<char, 96> storage{};
    const char text[] = "ababcababacaba-KH0";
    const char* patterns[] = {"", "a", "ab", "abc", "bc", "aba", "ababac", "caba", "cabax", "x", "-KH0", "-kh0"};
    const int positions[] = {0, 0, 0, 2, 3, 0, 5, 4, -1, -1, 14, -1};
    assert(find_string_006c5910(nullptr, "") == nullptr);
    for (unsigned alignment = 0; alignment != 4; ++alignment) {
        storage.fill(0);
        char* input = storage.data() + alignment;
        std::memcpy(input, text, sizeof(text));
        for (unsigned index = 0; index != sizeof(positions) / sizeof(positions[0]); ++index) {
            const char* expected = positions[index] < 0 ? nullptr : input + positions[index];
            assert(find_string_006c5910(input, patterns[index]) == expected);
        }
        storage.fill(0);
        for (unsigned index = 0; index != 64; ++index)
            input[index] = static_cast<char>(0x80 + index);
        for (int value = 0; value != 256; ++value) {
            const char* expected = value == 0 ? input + 64 : value >= 128 && value < 192 ? input + value - 128 : nullptr;
            assert(find_character_006c6190(input, value) == expected);
            assert(find_character_006c6190(input, value + 0x100) == expected);
            assert(find_last_character_006c5b20(input, value) == expected);
            assert(find_last_character_006c5b20(input, value + 0x100) == expected);
            if (value != 0) {
                const char single[] = {static_cast<char>(value), 0};
                assert(find_string_006c5910(input, single) == expected);
            }
        }
    }
    const char repeated[] = "abaca";
    assert(find_last_character_006c5b20(repeated, 'a') == repeated + 4);
    assert(find_last_character_006c5b20(repeated, 'b') == repeated + 1);
    assert(find_last_character_006c5b20(repeated, 'x') == nullptr);
    assert(find_last_character_006c5b20(repeated, 0) == repeated + 5);
    const char empty[] = "";
    assert(find_last_character_006c5b20(empty, 0) == empty);
    assert(find_last_character_006c5b20(empty, 'a') == nullptr);
    unsigned flags;
    __asm {
        pushfd
        pop flags
    }
    assert((flags & 0x400U) == 0);
}

}
