#include "discovery_startup.h"
#include "tapi_fields.h"

namespace nr2003::network {

std::int32_t __cdecl begin_discovery_005cc630() {
    if (discovery_config_ready_00f5bb40 == 0) configure_discovery_005cca20();
    if (discovery_no_broadcast_00f5bb4d != 0 && discovery_no_ping_00f5bb4e != 0 && discovery_target_00f5bbdc == 0) return 0;
    if (static_cast<std::uint8_t>(ipv4_available_005c7d30()) == 0 &&
        static_cast<std::uint8_t>(ipx_available_005c7e70()) == 0) return 0;
    discovery_broadcast_ipv4_00f5bb44 = 0xFFFFFFFF;
    parse_ipx_005c8160(discovery_broadcast_ipx_00f5a714, discovery_broadcast_network_00753cf8, discovery_broadcast_node_00753ce8);
    auto* ipv4 = reinterpret_cast<std::uint8_t*>(&discovery_ipv4_broadcast_00f5a3e4);
    write_tapi_field(ipv4, 0, std::uint32_t{0});
    write_tapi_field(ipv4, 0, std::uint16_t{2});
    write_tapi_field(ipv4, 4, std::uint32_t{0});
    write_tapi_field(ipv4, 8, std::uint32_t{0});
    write_tapi_field(ipv4, 12, std::uint32_t{0});
    write_tapi_field(ipv4, 2, network_native_short_006c37ca(discovery_port_005c6b20()));
    write_tapi_field(ipv4, 4, network_native_long_006c37d6(discovery_broadcast_ipv4_00f5bb44));
    auto* ipx = reinterpret_cast<std::uint8_t*>(&discovery_ipx_broadcast_00f5a360);
    write_tapi_field(ipx, 0, std::uint16_t{6});
    const auto port = network_native_short_006c37ca(discovery_port_005c6b20());
    const auto network = read_tapi_field<std::uint32_t>(discovery_broadcast_ipx_00f5a714, 0);
    const auto tail = read_tapi_field<std::uint16_t>(discovery_broadcast_ipx_00f5a714, 8);
    write_tapi_field(ipx, 12, port);
    const auto node = read_tapi_field<std::uint32_t>(discovery_broadcast_ipx_00f5a714, 4);
    write_tapi_field(ipx, 2, network);
    write_tapi_field(ipx, 6, node);
    write_tapi_field(ipx, 10, tail);
    discovery_socket_count_00f5bb48 = 0;
    discovery_reply_count_00f5a9f8 = 0;
    ring_init_005cff00(discovery_request_queue_00f5a3f4, 32, 34, discovery_request_storage_00f5b600);
    ring_init_005cff00(discovery_ping_queue_00f5a9e4, 32, 22, discovery_ping_storage_00f5a720);
    ring_init_005cff00(discovery_server_queue_00f5a508, 0xC00, 1, discovery_server_storage_00f5aa00);
    for (unsigned offset = 0; offset != 256; offset += 4)
        write_tapi_field(discovery_payload_00f5a408, offset, std::uint32_t{0});
    discovery_payload_size_00f5a380 = 0;
    discovery_countdown_00f5a25c = 0;
    discovery_enabled_00f5bb41 = 1;
    return 1;
}

}
