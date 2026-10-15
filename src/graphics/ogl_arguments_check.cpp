#include "ogl_arguments.h"
#include <cassert>
#include <cstring>

namespace nr::graphics {
void check_ogl_arguments() {
    std::uint8_t saved[257];
    for (unsigned i = 0; i != 257; ++i) {
        saved[i] = ogl_multibyte_types_101942c0[i];
        ogl_multibyte_types_101942c0[i] = 0;
    }
    ogl_multibyte_types_101942c0[0x82] = 4;
    struct Case { const char* input; const char* values[5]; std::uint32_t size_extra; };
    const Case cases[] = {
        {"", {"", nullptr}, 0},
        {"p", {"p", nullptr}, 0},
        {"p  \t", {"p", nullptr}, 0},
        {" p", {"", "p", nullptr}, 0},
        {"\"p x\" a", {"p x", "a", nullptr}, 0},
        {"\"p x", {"p x", nullptr}, 0},
        {"p \"a b\" c", {"p", "a b", "c", nullptr}, 0},
        {"p \"\" \"x\"", {"p", "", "x", nullptr}, 0},
        {"p a\"b c\"d", {"p", "ab cd", nullptr}, 0},
        {"p \"a\"\"b\" c", {"p", "a\"b c", nullptr}, 0},
        {"p a\\\"b", {"p", "a\"b", nullptr}, 0},
        {"p a\\\\\"b c\"", {"p", "a\\b c", nullptr}, 0},
        {"p a\\\\\\\"b", {"p", "a\\\"b", nullptr}, 0},
        {"p a\\\\", {"p", "a\\\\", nullptr}, 0},
        {"p \"a b", {"p", "a b", nullptr}, 0},
        {"p \x81\" x", {"p", "\x81\"", "x", nullptr}, 0},
        {"p \x81\\ x", {"p", "\x81\\", "x", nullptr}, 0},
        {"\x81\" x", {"\x81\"", "x", nullptr}, 0},
        {"\"\x81@\" x", {"\x81@", "x", nullptr}, 1},
        {"\"\x81 \"", {"\x81 ", nullptr}, 1}
    };
    for (const auto& item : cases) {
        struct { char before[8]; char* values[8]; char after[8]; } slots;
        struct { std::uint8_t before[8], values[128], after[8]; } output;
        std::memset(&slots, 0xa5, sizeof(slots));
        std::memset(&output, 0xa5, sizeof(output));
        std::uint32_t expected_count = 1, expected_bytes = 0;
        for (const auto* value : item.values) {
            if (!value) break;
            ++expected_count;
            expected_bytes += static_cast<std::uint32_t>(std::strlen(value)) + 1;
        }
        std::uint32_t count = 0xdeadbeef, bytes = 0xdeadbeef;
        const auto* input = reinterpret_cast<const std::uint8_t*>(item.input);
        parse_ogl_arguments_1005efc8(input, nullptr, nullptr, &count, &bytes);
        assert(count == expected_count && bytes == expected_bytes + item.size_extra);
        parse_ogl_arguments_1005efc8(input, slots.values, output.values, &count, &bytes);
        assert(count == expected_count && bytes == expected_bytes);
        std::uint32_t offset = 0;
        for (unsigned i = 0; i != expected_count - 1; ++i) {
            assert(slots.values[i] == reinterpret_cast<char*>(output.values + offset));
            assert(std::strcmp(slots.values[i], item.values[i]) == 0);
            offset += static_cast<std::uint32_t>(std::strlen(item.values[i])) + 1;
        }
        assert(slots.values[expected_count - 1] == nullptr);
        const auto* raw_slots = reinterpret_cast<const std::uint8_t*>(&slots);
        for (unsigned i = 0; i != sizeof(slots); ++i)
            if (i < 8 || i >= 8 + expected_count * 4) assert(raw_slots[i] == 0xa5);
        const auto* raw_output = reinterpret_cast<const std::uint8_t*>(&output);
        for (unsigned i = 0; i != sizeof(output); ++i)
            if (i < 8 || i >= 8 + bytes) assert(raw_output[i] == 0xa5);
    }
    for (unsigned i = 0; i != 257; ++i) ogl_multibyte_types_101942c0[i] = saved[i];
}
}
