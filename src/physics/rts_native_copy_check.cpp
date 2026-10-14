#include "rts_native_crt_startup.h"
#include <array>
#include <cassert>
#include <cstring>

namespace nr::physics {

void check_rts_native_copy() {
    assert(rts_memcpy_1001b3f0(nullptr, nullptr, 0) == nullptr);
    for (std::uint32_t alignment = 0; alignment < 4; ++alignment) {
        for (std::int32_t displacement = -64; displacement <= 64; ++displacement) {
            for (std::uint32_t length = 0; length <= 128; ++length) {
                std::array<std::uint8_t, 320> actual;
                for (std::uint32_t i = 0; i < actual.size(); ++i) actual[i] = static_cast<std::uint8_t>(i * 13 + length);
                auto expected = actual;
                const auto source = 96 + alignment;
                const auto destination = static_cast<std::uint32_t>(source + displacement);
                std::memmove(expected.data() + destination, expected.data() + source, length);
                assert(rts_memcpy_1001b3f0(actual.data() + destination, actual.data() + source, length) == actual.data() + destination);
                assert(actual == expected);
                std::uint32_t flags;
                __asm {
                    pushfd
                    pop flags
                }
                assert((flags & 0x400) == 0);
            }
        }
    }
}

}
