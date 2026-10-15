#include "discovery_ticks.h"
#include "tapi_fields.h"
#include <cassert>
#include <initializer_list>

namespace nr2003::network {

void check_discovery_metadata() {
    unsigned char saved_fpu[108];
    __asm { lea eax, saved_fpu
        fnsave [eax] }
    const auto saved_error = GetLastError();
    const auto saved_enabled = discovery_enabled_00f5bb41;
    const auto saved_count = discovery_socket_count_00f5bb48;
    const auto saved_interval = discovery_interval_00753b54;
    for (const auto value : {std::uint8_t{0}, std::uint8_t{1}, std::uint8_t{0xFF}}) {
        discovery_enabled_00f5bb41 = value;
        assert(discovery_enabled_005cc7b0() == value);
    }
    discovery_socket_count_00f5bb48 = -1;
    assert(discovery_socket_count_005cc7e0() == -1);
    discovery_interval_00753b54 = 4.0f;
    assert(discovery_interval_005cc7c0() == 4.0f);
    std::uint8_t input[16];
    std::uint8_t output[18];
    std::uint8_t expected[18];
    std::uint16_t port = 0xA5A5;
    std::memset(input, 0x3C, sizeof(input));
    std::memset(output, 0xA5, sizeof(output));
    std::memcpy(expected, output, sizeof(expected));
    write_tapi_field(input, 0, std::uint16_t{0});
    decode_discovery_address_005c6c20(output + 2, &port, reinterpret_cast<const sockaddr*>(input));
    assert(port == 0xA5A5 && std::memcmp(output, expected, sizeof(output)) == 0);
    write_tapi_field(input, 0, std::uint16_t{2});
    write_tapi_field(input, 2, std::uint16_t{0x3412});
    write_tapi_field(input, 4, std::uint32_t{0x78563412});
    write_tapi_field(expected, 2, std::uint32_t{0});
    write_tapi_field(expected, 6, std::uint32_t{0x12345678});
    decode_discovery_address_005c6c20(output + 2, &port, reinterpret_cast<const sockaddr*>(input));
    assert(port == 0x1234 && std::memcmp(output, expected, sizeof(output)) == 0);
    write_tapi_field(input, 0, std::uint16_t{6});
    write_tapi_field(input, 12, std::uint16_t{0xCDAB});
    write_tapi_field(expected, 2, std::uint32_t{1});
    write_tapi_field(expected, 6, read_tapi_field<std::uint32_t>(input, 2));
    write_tapi_field(expected, 10, read_tapi_field<std::uint32_t>(input, 6));
    write_tapi_field(expected, 14, read_tapi_field<std::uint16_t>(input, 10));
    decode_discovery_address_005c6c20(output + 2, &port, reinterpret_cast<const sockaddr*>(input));
    assert(port == 0xABCD && std::memcmp(output, expected, sizeof(output)) == 0);
    discovery_enabled_00f5bb41 = saved_enabled;
    discovery_socket_count_00f5bb48 = saved_count;
    discovery_interval_00753b54 = saved_interval;
    SetLastError(saved_error);
    __asm { lea eax, saved_fpu
        frstor [eax] }
}

}
