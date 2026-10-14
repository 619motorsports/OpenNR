#include "ogl_crt_error.h"
#include <cassert>
#include <cstring>

namespace nr::graphics {

void check_ogl_crt_strings() {
    alignas(4) char source[40];
    alignas(4) char destination[64];
    for (unsigned source_offset = 0; source_offset < 4; ++source_offset) {
        for (unsigned destination_offset = 0; destination_offset < 4; ++destination_offset) {
            for (unsigned length = 0; length < 18; ++length) {
                std::memset(source, 0x81, sizeof(source));
                for (unsigned i = 0; i < length; ++i)
                    source[source_offset + i] = static_cast<char>(i % 2 ? 0x80 : 'a' + i);
                source[source_offset + length] = 0;
                const auto input = source + source_offset;
                auto output = destination + destination_offset;
                assert(ogl_strlen_1005d2d0(input) == length);
                std::memset(destination, 0x55, sizeof(destination));
                assert(ogl_strcpy_1005fed0(output, input) == output);
                assert(std::memcmp(output, input, length + 1) == 0);
                assert(destination[destination_offset + length + 1] == 0x55);
                std::memset(destination, 0x55, sizeof(destination));
                output[0] = 'x'; output[1] = 'y'; output[2] = 0;
                assert(ogl_strcat_1005fee0(output, input) == output);
                assert(output[0] == 'x' && output[1] == 'y');
                assert(std::memcmp(output + 2, input, length + 1) == 0);
                assert(output[length + 3] == 0x55);
                for (unsigned count = 0; count < 25; ++count) {
                    std::memset(destination, 0x55, sizeof(destination));
                    assert(ogl_strncpy_10059c00(output, input, count) == output);
                    for (unsigned i = 0; i < count; ++i)
                        assert(output[i] == (i < length ? input[i] : 0));
                    assert(output[count] == 0x55);
                    if (destination_offset) assert(output[-1] == 0x55);
                }
            }
        }
    }
    assert(ogl_strncpy_10059c00(nullptr, nullptr, 0) == nullptr);
}

}
