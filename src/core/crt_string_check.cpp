#include "crt_strings.h"

#include <array>
#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_string_search() {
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
            if (value != 0) {
                const char single[] = {static_cast<char>(value), 0};
                assert(find_string_006c5910(input, single) == expected);
            }
        }
    }
}

}
