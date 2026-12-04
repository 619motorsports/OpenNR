#include "address_enumeration.h"

#include <cstring>

namespace nr2003::network {

int __cdecl parse_ipv4_005c8050(std::uint32_t* output, const char* text, std::uint16_t* port) {
    if (port_disabled_00f542e2 == 0) {
        if (port != nullptr) *port = 0;
        std::uint32_t octet = 0;
        std::uint32_t address = 0;
        int count = 0;
        int digits = 0;
        for (;;) {
            char next;
            while ((next = *text) != '.' && next != '\0' && next != ':') {
                if (next < '0' || next > '9') {
                    *output = 0;
                    return 0;
                }
                ++digits;
                octet = octet * 10 + static_cast<std::uint32_t>(next - '0');
                ++text;
            }
            if (octet > 0xFF) {
                *output = 0;
                return 0;
            }
            address = (address << 8) | octet;
            octet = 0;
            ++count;
            if (next == '\0' || next == ':') break;
            digits = 0;
            ++text;
        }
        if (count == 4 && digits > 0) {
            *output = address;
            if (port != nullptr && *text == ':') {
                ++text;
                while (*text >= '0' && *text <= '9') {
                    *port = static_cast<std::uint16_t>(*port * 10 + *text - '0');
                    ++text;
                }
            }
            return 1;
        }
    }
    *output = 0;
    return 0;
}

int __cdecl parse_hex_digit_005c8220(std::int32_t* output, char digit) {
    if (digit >= '0' && digit <= '9') {
        *output = digit - '0';
        return 1;
    }
    if (digit >= 'A' && digit <= 'F') {
        *output = digit - 'A' + 10;
        return 1;
    }
    if (digit >= 'a' && digit <= 'f') {
        *output = digit - 'a' + 10;
        return 1;
    }
    *output = 0xE;
    return 0;
}

int __cdecl parse_hex_bytes_005c81b0(std::uint8_t* output, const char* text, std::int32_t count) {
    while (count != 0) {
        --count;
        std::int32_t high;
        std::int32_t low;
        if (parse_hex_digit_005c8220(&high, *text) == 0) return 0;
        if (parse_hex_digit_005c8220(&low, text[1]) == 0) return 0;
        *output++ = static_cast<std::uint8_t>((high << 4) | low);
        text += 2;
    }
    return *text == '\0' || *text == ':' ? 1 : 0;
}

int __cdecl parse_ipx_005c8160(void* output, const char* network, const char* node) {
    auto* bytes = static_cast<std::uint8_t*>(output);
    std::memset(bytes, 0, 10);
    return parse_hex_bytes_005c81b0(bytes, network, 4) != 0 &&
           parse_hex_bytes_005c81b0(bytes + 4, node, 6) != 0 ? 1 : 0;
}

}
