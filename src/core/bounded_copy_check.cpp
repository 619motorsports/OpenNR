#include "crt_startup.h"

#include <array>
#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_bounded_copy() {
    assert(copy_n_006c4b00(nullptr, nullptr, 0) == nullptr);
    alignas(4) std::array<char, 96> source;
    alignas(4) std::array<char, 96> destination;
    std::array<char, 96> expected;
    for (std::size_t source_offset = 0; source_offset != 4; ++source_offset) {
        for (std::size_t destination_offset = 0; destination_offset != 4; ++destination_offset) {
            for (std::size_t count = 0; count <= 64; ++count) {
                for (std::size_t terminator = 0; terminator <= 64; ++terminator) {
                    for (std::size_t index = 0; index != source.size(); ++index)
                        source[index] = static_cast<char>(0x80 + index);
                    source[source_offset + terminator] = 0;
                    destination.fill(static_cast<char>(0x55));
                    expected = destination;
                    bool padding = false;
                    for (std::size_t index = 0; index != count; ++index) {
                        const char value = padding ? 0 : source[source_offset + index];
                        expected[destination_offset + index] = value;
                        padding = padding || value == 0;
                    }
                    auto* result = copy_n_006c4b00(destination.data() + destination_offset,
                        source.data() + source_offset, count);
                    assert(result == destination.data() + destination_offset);
                    assert(std::memcmp(destination.data(), expected.data(), destination.size()) == 0);
                }
            }
        }
    }
    destination.fill('x');
    destination[3] = 0;
    assert(copy_n_006c4b00(destination.data(), destination.data(), 12) == destination.data());
    assert(destination[0] == 'x' && destination[2] == 'x');
    for (std::size_t index = 3; index < 12; ++index) assert(destination[index] == 0);
    assert(destination[12] == 'x');
}

}
