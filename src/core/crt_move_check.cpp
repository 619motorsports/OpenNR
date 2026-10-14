#include "crt_memory.h"

#include <array>
#include <cassert>
#include <cstring>

namespace nr2003::core {

void check_crt_move() {
    const auto routines = {crt_move_006c5390, crt_move_006d3fa0};
    for (const auto routine : routines) {
        assert(routine(nullptr, nullptr, 0) == nullptr);
        for (unsigned alignment = 0; alignment < 4; ++alignment) {
            for (int displacement = -64; displacement <= 64; ++displacement) {
                for (unsigned length = 0; length <= 128; ++length) {
                    std::array<std::uint8_t, 320> actual;
                    for (unsigned i = 0; i < actual.size(); ++i) actual[i] = static_cast<std::uint8_t>(i * 13U + length);
                    auto expected = actual;
                    const auto source = 96U + alignment;
                    const auto destination = source + displacement;
                    std::memmove(expected.data() + destination, expected.data() + source, length);
                    assert(routine(actual.data() + destination, actual.data() + source, length)
                        == actual.data() + destination);
                    assert(actual == expected);
                    unsigned flags;
                    __asm {
                        pushfd
                        pop flags
                    }
                    assert((flags & 0x400U) == 0);
                }
            }
        }
    }
}

}
