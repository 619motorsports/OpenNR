#include "adapter_discovery.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_adapter_formatters() {
    constexpr char digits[] = "0123456789ABCDEF";
    char digit = '#';
    assert(format_hex_digit_005c83d0(&digit, -1) == 0 && digit == '#');
    assert(format_hex_digit_005c83d0(&digit, 16) == 0 && digit == '#');
    assert(format_hex_digit_005c83d0(&digit, INT32_MAX) == 0 && digit == '#');
    for (std::int32_t value = 0; value != 16; ++value) {
        assert(format_hex_digit_005c83d0(&digit, value) == 1);
        assert(digit == digits[value]);
    }
    char output[] = {'#', '#', '#', '#'};
    assert(format_hex_bytes_005c8370(output, nullptr, 0) == 1 && output[0] == 0 && output[1] == '#');
    for (unsigned value = 0; value != 256; ++value) {
        auto byte = static_cast<std::uint8_t>(value);
        assert(format_hex_bytes_005c8370(output, &byte, 1) == 1);
        assert(output[0] == digits[value >> 4] && output[1] == digits[value & 15]);
        assert(output[2] == 0 && output[3] == '#');
    }
    const std::uint8_t address[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0, 0, 1};
    char network[12], node[16];
    std::memset(network, '#', sizeof(network));
    std::memset(node, '#', sizeof(node));
    assert(format_ipx_005c8320(network, node, address) == 1);
    assert(std::strcmp(network, "12345678") == 0);
    assert(std::strcmp(node, "9ABCDEF00001") == 0);
    assert(network[9] == '#' && node[13] == '#');
    std::uint8_t parsed[10]{};
    assert(parse_ipx_005c8160(parsed, network, node) == 1);
    assert(std::memcmp(parsed, address, 10) == 0);
}

}
