#include "ogl_heap_realloc.h"
#include <cassert>

namespace nr::graphics {
void check_ogl_memory_copy() {
    alignas(16) std::uint8_t bytes[256];
    std::uint8_t expected[256];
    std::uint8_t captured[128];
    for (unsigned input = 16; input < 48; ++input) {
        for (unsigned output = 16; output < 48; ++output) {
            for (unsigned count = 0; count <= 128; ++count) {
                for (unsigned index = 0; index < 256; ++index) bytes[index] = expected[index] = static_cast<std::uint8_t>(index * 37 + count);
                for (unsigned index = 0; index < count; ++index) captured[index] = expected[input + index];
                for (unsigned index = 0; index < count; ++index) expected[output + index] = captured[index];
                assert(copy_ogl_memory_10061590(bytes + output, bytes + input, count) == bytes + output);
                for (unsigned index = 0; index < 256; ++index) assert(bytes[index] == expected[index]);
            }
        }
    }
    assert(copy_ogl_memory_10061590(nullptr, nullptr, 0) == nullptr);
}
}


