#include "crc32.h"

#include <cassert>
#include <initializer_list>

namespace nr2003 {
namespace network {

void check_crc32() {
    assert(crc32_005f75c0(nullptr, 0, 0xFFFFFFFFu) == 0);
    const std::uint8_t text[]{'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    assert(crc32_005f75c0(text, 9, 0xFFFFFFFFu) == 0x340BC6D9u);
    const auto partial = crc32_005f75c0(text, 4, 0xFFFFFFFFu);
    assert(crc32_005f75c0(text + 4, 5, partial) == 0x340BC6D9u);
    const std::uint8_t packet[]{'1', '2', '3', '4', '5', '6', '7', '8', '9',
                              0x26, 0x39, 0xF4, 0xCB};
    assert(crc32_005f75c0(packet, 13, 0xFFFFFFFFu) == 0xDEBB20E3u);
    for (unsigned byte = 0; byte < 256; ++byte) {
        const auto input = static_cast<std::uint8_t>(byte);
        for (const auto seed : {0u, 0xFFFFFFFFu, 0x12345678u}) {
            auto expected = seed ^ input;
            for (int bit = 0; bit < 8; ++bit) {
                expected = (expected >> 1) ^ ((expected & 1) ? 0xEDB88320u : 0u);
            }
            assert(crc32_005f75c0(&input, 1, seed) == expected);
        }
    }
}

}
}
