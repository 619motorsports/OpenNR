#pragma once

#include "discovery_ticks.h"
#include "socket_lifecycle.h"

namespace nr2003::network {

extern volatile std::uint8_t discovery_config_ready_00f5bb40;
extern volatile std::uint32_t discovery_broadcast_ipv4_00f5bb44;
extern std::uint8_t discovery_broadcast_ipx_00f5a714[10];
extern const char discovery_broadcast_node_00753ce8[13];
extern const char discovery_broadcast_network_00753cf8[9];
alignas(4) extern std::uint8_t discovery_request_storage_00f5b600[32 * 34];
alignas(4) extern std::uint8_t discovery_ping_storage_00f5a720[32 * 22];
alignas(4) extern std::uint8_t discovery_server_storage_00f5aa00[0xC00];

std::int32_t __cdecl begin_discovery_005cc630();
std::int32_t __cdecl add_discovery_ipv4_005cc7f0(const std::uint32_t*);
std::int32_t __cdecl add_discovery_ipx_005cc870(const std::uint8_t*);
std::int32_t __cdecl create_discovery_socket_005cc940(DiscoverySocket*);
void __cdecl close_discovery_sockets_005cc900();
void __cdecl end_discovery_005cc790();
std::uint16_t __cdecl discovery_port_005c6b20();
void __cdecl configure_discovery_005cca20();
void check_discovery_startup_guards();

}
