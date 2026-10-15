#include "discovery_startup.h"

namespace nr2003::network {

volatile std::uint8_t discovery_config_ready_00f5bb40{};
volatile std::uint32_t discovery_broadcast_ipv4_00f5bb44{};
std::uint8_t discovery_broadcast_ipx_00f5a714[10]{};
const char discovery_broadcast_node_00753ce8[13] = "FFFFFFFFFFFF";
const char discovery_broadcast_network_00753cf8[9] = "00000000";
alignas(4) std::uint8_t discovery_request_storage_00f5b600[32 * 34]{};
alignas(4) std::uint8_t discovery_ping_storage_00f5a720[32 * 22]{};
alignas(4) std::uint8_t discovery_server_storage_00f5aa00[0xC00]{};

}
