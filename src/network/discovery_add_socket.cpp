#include "discovery_startup.h"
#include "tapi_fields.h"

namespace nr2003::network {

std::int32_t __cdecl add_discovery_ipv4_005cc7f0(const std::uint32_t* ip) {
    if (static_cast<std::uint8_t>(ipv4_available_005c7d30()) == 0) return 0;
    const auto count = discovery_socket_count_00f5bb48;
    if (count >= 8) return 0;
    auto* entry = &discovery_sockets_00f5a548[count];
    auto* address = reinterpret_cast<std::uint8_t*>(&entry->address);
    entry->handle = INVALID_SOCKET;
    for (unsigned offset = 0; offset != 16; offset += 4)
        write_tapi_field(address, offset, std::uint32_t{0});
    write_tapi_field(address, 0, std::uint16_t{2});
    write_tapi_field(address, 2, network_native_short_006c37ca(discovery_port_005c6b20()));
    write_tapi_field(address, 4, network_native_long_006c37d6(*ip));
    if (!create_discovery_socket_005cc940(entry)) return 0;
    discovery_socket_count_00f5bb48 = static_cast<std::int32_t>(static_cast<std::uint32_t>(discovery_socket_count_00f5bb48) + 1);
    return 1;
}

std::int32_t __cdecl add_discovery_ipx_005cc870(const std::uint8_t* ipx) {
    if (static_cast<std::uint8_t>(ipx_available_005c7e70()) == 0) return 0;
    const auto count = discovery_socket_count_00f5bb48;
    if (count >= 8) return 0;
    auto* entry = &discovery_sockets_00f5a548[count];
    auto* address = reinterpret_cast<std::uint8_t*>(&entry->address);
    entry->handle = INVALID_SOCKET;
    write_tapi_field(address, 0, std::uint32_t{0});
    write_tapi_field(address, 4, std::uint32_t{0});
    write_tapi_field(address, 8, std::uint32_t{0});
    write_tapi_field(address, 12, std::uint16_t{0});
    write_tapi_field(address, 0, std::uint16_t{6});
    write_tapi_field(address, 12, network_native_short_006c37ca(discovery_port_005c6b20()));
    write_tapi_field(address, 2, read_tapi_field<std::uint32_t>(ipx, 0));
    write_tapi_field(address, 6, read_tapi_field<std::uint32_t>(ipx, 4));
    write_tapi_field(address, 10, read_tapi_field<std::uint16_t>(ipx, 8));
    if (!create_discovery_socket_005cc940(entry)) return 0;
    discovery_socket_count_00f5bb48 = static_cast<std::int32_t>(static_cast<std::uint32_t>(discovery_socket_count_00f5bb48) + 1);
    return 1;
}

}
