#include "game_server_discovery_advertisement.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr2003::core {

bool check_game_server_discovery_limits() {
    constexpr std::uint8_t first[] = {0x00, 0x0a, 0x80, 0xff};
    constexpr std::uint8_t second[] = {0x01, 0x0f, 0x55, 0x7f};
    std::array<char, 24> output;
    output.fill(static_cast<char>(0xcc));

    format_server_discovery_limits_00546ea0(
        output.data(), 0x13, first, second, 0x123456abu);

    constexpr char expected[] = "00010a0f8055ff7fab";
    if (std::memcmp(output.data(), expected, sizeof(expected)) != 0) return false;
    for (std::size_t index = 19; index != output.size(); ++index)
        if (static_cast<std::uint8_t>(output[index]) != 0xcc) return false;
    return true;
}

}
