#include "discovery_ticks.h"

namespace nr2003::network {

alignas(4) std::uint8_t discovery_replies_00f5a260[8][27]{};
DiscoverySocket discovery_sockets_00f5a548[8]{};
volatile std::int32_t discovery_reply_count_00f5a9f8{};
volatile std::int32_t discovery_socket_count_00f5bb48{};
volatile std::int32_t discovery_countdown_00f5a25c{};
volatile std::int32_t discovery_payload_size_00f5a380{};
volatile std::uint8_t discovery_enabled_00f5bb41{};
volatile std::uint8_t discovery_no_server_00f5bb4c{};
volatile std::uint8_t discovery_no_broadcast_00f5bb4d{};
volatile std::uint8_t discovery_no_ping_00f5bb4e{};
volatile std::uint32_t discovery_target_00f5bbdc{};
volatile float discovery_interval_00753b54 = 4.0f;
sockaddr discovery_ipx_broadcast_00f5a360{};
sockaddr discovery_target_address_00f5a370{};
sockaddr discovery_ipv4_broadcast_00f5a3e4{};
std::uint8_t discovery_request_queue_00f5a3f4[20]{};
std::uint8_t discovery_ping_queue_00f5a9e4[20]{};
std::uint8_t discovery_server_queue_00f5a508[20]{};
std::uint8_t discovery_payload_00f5a408[256]{};
std::uint8_t discovery_received_00f5ba40[256]{};

}
