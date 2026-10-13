#include "crc32.h"

#include <array>

namespace nr2003 {
namespace network {
namespace {

constexpr std::array<std::uint32_t, 256> make_crc_table() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t index = 0; index < table.size(); ++index) {
        auto value = index;
        for (int bit = 0; bit < 8; ++bit) {
            value = (value >> 1) ^ ((value & 1) ? 0xEDB88320u : 0u);
        }
        table[index] = value;
    }
    return table;
}

constexpr auto crc_table = make_crc_table();

}

std::uint32_t crc32_005f75c0(const std::uint8_t* bytes, std::uint32_t length,
                           std::uint32_t seed) {
    if (length == 0) {
        return 0;
    }
    do {
        seed = (seed >> 8) ^ crc_table[static_cast<std::uint8_t>(*bytes++ ^ seed)];
    } while (--length != 0);
    return seed;
}

}
}
