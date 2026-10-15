#include "discovery_ticks.h"
#include "tapi_fields.h"

namespace nr2003::network {

std::uint8_t __cdecl discovery_enabled_005cc7b0() { return discovery_enabled_00f5bb41; }
float __cdecl discovery_interval_005cc7c0() { return discovery_interval_00753b54; }
std::int32_t __cdecl discovery_socket_count_005cc7e0() { return discovery_socket_count_00f5bb48; }

void __cdecl decode_discovery_address_005c6c20(std::uint8_t* output, std::uint16_t* port, const sockaddr* native) {
    const auto* address = reinterpret_cast<const std::uint8_t*>(native);
    const auto family = read_tapi_field<std::uint16_t>(address, 0);
    if (family == 2) {
        const auto converted_port = host_native_short_006c37be(read_tapi_field<std::uint16_t>(address, 2));
        const auto ip = read_tapi_field<std::uint32_t>(address, 4);
        *port = converted_port;
        write_tapi_field(output, 0, std::uint32_t{0});
        write_tapi_field(output, 4, host_native_long_006c37c4(ip));
    } else if (family == 6) {
        const auto converted_port = host_native_short_006c37be(read_tapi_field<std::uint16_t>(address, 12));
        const auto network = read_tapi_field<std::uint32_t>(address, 2);
        *port = converted_port;
        const auto node = read_tapi_field<std::uint32_t>(address, 6);
        write_tapi_field(output, 0, std::uint32_t{1});
        write_tapi_field(output, 4, network);
        const auto tail = read_tapi_field<std::uint16_t>(address, 10);
        write_tapi_field(output, 8, node);
        write_tapi_field(output, 12, tail);
    }
}

}
