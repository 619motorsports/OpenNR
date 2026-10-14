#include "ogl_text_wrappers.h"

#include <array>
#include <cassert>

namespace nr::graphics {

void check_ogl_memory_fill() {
    std::array<unsigned char, 48> bytes;
    for (std::uint32_t offset = 0; offset != 4; ++offset) {
        for (std::uint32_t count = 0; count != 33; ++count) {
            for (int value = 0; value != 256; ++value) {
                bytes.fill(0xa5);
                auto* start = bytes.data() + 4 + offset;
                assert(zero_ogl_memory_1005ffc0(start, value, count) == start);
                for (std::uint32_t index = 0; index != bytes.size(); ++index) {
                    const auto expected = index >= 4 + offset && index < 4 + offset + count
                        ? static_cast<unsigned char>(value) : 0xa5;
                    assert(bytes[index] == expected);
                }
            }
        }
    }
    assert(zero_ogl_memory_1005ffc0(nullptr, 42, 0) == nullptr);
    for (int value : {-1, 0x1234}) {
        bytes.fill(0xa5);
        assert(zero_ogl_memory_1005ffc0(bytes.data() + 1, value, 19) == bytes.data() + 1);
        for (std::uint32_t index = 0; index != bytes.size(); ++index) {
            const auto expected = index >= 1 && index < 20
                ? static_cast<unsigned char>(value) : 0xa5;
            assert(bytes[index] == expected);
        }
    }
}

}
