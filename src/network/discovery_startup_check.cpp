#include "discovery_startup.h"
#include <cassert>
#include <cstring>
#include <initializer_list>

namespace nr2003::network {

void check_discovery_startup_guards() {
    const auto saved_count = discovery_socket_count_00f5bb48;
    const auto saved_enabled = discovery_enabled_00f5bb41;
    DiscoverySocket saved_sockets[8];
    std::memcpy(saved_sockets, discovery_sockets_00f5a548, sizeof(saved_sockets));
    for (const auto count : {0, -1, -2}) {
        discovery_socket_count_00f5bb48 = count;
        close_discovery_sockets_005cc900();
        assert(discovery_socket_count_00f5bb48 == 0);
        assert(std::memcmp(saved_sockets, discovery_sockets_00f5a548, sizeof(saved_sockets)) == 0);
    }
    for (const auto enabled : {std::uint8_t{0}, std::uint8_t{1}, std::uint8_t{0xFF}}) {
        discovery_enabled_00f5bb41 = enabled;
        end_discovery_005cc790();
        assert(discovery_enabled_00f5bb41 == 0);
        assert(discovery_socket_count_00f5bb48 == 0);
    }
    const auto saved_started = network_started_00f542cc;
    const auto saved_ready = port_ready_00f542dc;
    const auto saved_port = port_value_00f542de;
    for (const auto started : {std::uint8_t{0}, std::uint8_t{1}})
        for (const auto ready : {std::uint8_t{0}, std::uint8_t{1}})
            for (const auto port : {std::uint16_t{0}, std::uint16_t{1}, std::uint16_t{0xFFFE}, std::uint16_t{0xFFFF}}) {
                network_started_00f542cc = started;
                port_ready_00f542dc = ready;
                port_value_00f542de = port;
                const auto expected = static_cast<std::uint16_t>((started && ready ? port : 0) + 1);
                assert(discovery_port_005c6b20() == expected);
            }
    network_started_00f542cc = saved_started;
    port_ready_00f542dc = saved_ready;
    port_value_00f542de = saved_port;
    discovery_socket_count_00f5bb48 = saved_count;
    discovery_enabled_00f5bb41 = saved_enabled;
}

}
