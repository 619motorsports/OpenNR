#include "adapter_discovery.h"

namespace nr2003::network {

int __cdecl format_hex_digit_005c83d0(char* output, std::int32_t value) {
    if (value >= 0 && value <= 16) {
        if (value < 10) {
            *output = static_cast<char>(value + '0');
            return 1;
        }
        if (value < 16) {
            *output = static_cast<char>(value + '7');
            return 1;
        }
    }
    return 0;
}

int __cdecl format_hex_bytes_005c8370(char* output, const std::uint8_t* bytes, std::int32_t count) {
    auto remaining = static_cast<std::uint32_t>(count);
    while (remaining != 0) {
        const auto byte = *bytes;
        --remaining;
        auto* low_digit = output + 1;
        if (format_hex_digit_005c83d0(output, byte >> 4) == 0) return 0;
        output += 2;
        ++bytes;
        if (format_hex_digit_005c83d0(low_digit, byte & 0xF) == 0) return 0;
    }
    *output = 0;
    return 1;
}

int __cdecl format_ipx_005c8320(char* network, char* node, const std::uint8_t* address) {
    *network = 0;
    *node = 0;
    if (format_hex_bytes_005c8370(network, address, 4) != 0
        && format_hex_bytes_005c8370(node, address + 4, 6) != 0) return 1;
    return 0;
}

}
