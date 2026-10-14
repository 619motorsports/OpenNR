#include "context_protected.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_context_protected_xor() {
    std::uint8_t left[32], right[32], output[32];
    for (std::size_t i = 0; i < 32; ++i) {
        left[i] = static_cast<std::uint8_t>(i * 17 + 3);
        right[i] = static_cast<std::uint8_t>(i * 11 + 0x80);
    }
    for (std::uint32_t bytes = 0; bytes <= 17; ++bytes) {
        std::memset(output, 0xA5, sizeof(output));
        xor_bytes_00425e80(nullptr, nullptr, output + 1, left + 3, right + 2, bytes);
        for (std::size_t i = 0; i < 32; ++i) {
            const auto expected = i >= 1 && i < bytes + 1 ? left[i + 2] ^ right[i + 1] : 0xA5;
            assert(output[i] == expected);
        }
    }
    std::memcpy(output, left, sizeof(output));
    xor_bytes_00425e80(nullptr, nullptr, output, output, right, 17);
    for (std::size_t i = 0; i < 32; ++i)
        assert(output[i] == (i < 17 ? left[i] ^ right[i] : left[i]));
    std::memcpy(output, right, sizeof(output));
    xor_bytes_00425e80(nullptr, nullptr, output, left, output, 17);
    for (std::size_t i = 0; i < 32; ++i)
        assert(output[i] == (i < 17 ? left[i] ^ right[i] : right[i]));
    xor_bytes_00425e80(nullptr, nullptr, nullptr, nullptr, nullptr, 0);
}

}
