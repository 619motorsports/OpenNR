#include "ogl_heap_selector.h"
#include <array>
#include <cassert>
#include <cstring>

namespace nr::graphics {

void check_ogl_selector_strings() {
    assert(compare_ogl_selector_prefix_10059db0(nullptr, nullptr, 0) == 0);
    for (unsigned first = 0; first != 256; ++first) {
        for (unsigned second = 0; second != 256; ++second) {
            const char left[4]{static_cast<char>(first), 0, 0, 0};
            const char right[4]{static_cast<char>(second), 0, 0, 0};
            const int native = std::strncmp(left, right, 2);
            const int expected = (native > 0) - (native < 0);
            assert(compare_ogl_selector_prefix_10059db0(left, right, 2) == expected);
        }
    }
    for (unsigned count = 0; count != 5; ++count) {
        const int expected = count < 3 ? 0 : -1;
        assert(compare_ogl_selector_prefix_10059db0("abc", "abd", count) == expected);
        assert(compare_ogl_selector_prefix_10059db0("abd", "abc", count) == -expected);
    }

    const char text[] = "aaaaabABABA__GLOBAL_HEAP_SELECTED,test;PATH";
    const char high_bytes[]{'a', 1, 0x7f, static_cast<char>(0x80), 'b', static_cast<char>(0xff), 'c', 0};
    struct SubstringCase { const char* needle; int offset; };
    const SubstringCase cases[]{
        {"", 0}, {"a", 0}, {"b", 5}, {"aaab", 2}, {"aaaaab", 0},
        {"AB", 6}, {"ABA", 6}, {"BAB", 7}, {"BA__", 9}, {"__GLOBAL", 11},
        {"HEAP", 20}, {"SELECTED", 25}, {",test", 33}, {";", 38}, {"PATH", 39},
        {"missing", -1}, {"ABABAB", -1}
    };
    for (unsigned alignment = 0; alignment != 4; ++alignment) {
        alignas(4) std::array<char, 128> storage;
        storage.fill('!');
        char* input = storage.data() + 4 + alignment;
        assert((reinterpret_cast<std::uintptr_t>(input) & 3) == alignment);
        for (const char* source : {text, high_bytes}) {
            std::memset(input, 0, 64);
            std::memcpy(input, source, std::strlen(source) + 1);
            const auto saved = storage;
            for (int character = 0; character != 256; ++character) {
                assert(find_ogl_character_1005c640(input, character) == std::strchr(input, character));
            }
            for (int character : {-1, -128, 0x180, 0x100}) {
                assert(find_ogl_character_1005c640(input, character) ==
                    std::strchr(input, static_cast<unsigned char>(character)));
            }
            assert(storage == saved);
        }
        std::memset(input, 0, 64);
        std::memcpy(input, text, sizeof(text));
        const auto saved = storage;
        for (const auto& item : cases) {
            std::array<char, 64> needle{};
            std::memcpy(needle.data(), item.needle, std::strlen(item.needle) + 1);
            const auto saved_needle = needle;
            const auto expected = item.offset < 0 ? nullptr : input + item.offset;
            assert(find_ogl_substring_10059d00(input, needle.data()) == expected);
            assert(needle == saved_needle);
        }
        assert(storage == saved);
    }
}

}
