#pragma once
#include "../platform/msvc_alias.h"

#include "communication.h"
#include "socket_address.h"
#include "session_queues.h"

namespace nr2003::network {

struct DiscoverySocket { SOCKET handle; sockaddr address; };
NR_ASSERT_LAYOUT_32((sizeof(DiscoverySocket) == 20), "");
alignas(4) extern std::uint8_t discovery_replies_00f5a260[8][27];
extern DiscoverySocket discovery_sockets_00f5a548[8];
extern volatile std::int32_t discovery_reply_count_00f5a9f8;
extern volatile std::int32_t discovery_socket_count_00f5bb48;
extern volatile std::int32_t discovery_countdown_00f5a25c;
extern volatile std::int32_t discovery_payload_size_00f5a380;
extern volatile std::uint8_t discovery_enabled_00f5bb41;
extern volatile std::uint8_t discovery_no_server_00f5bb4c;
extern volatile std::uint8_t discovery_no_broadcast_00f5bb4d;
extern volatile std::uint8_t discovery_no_ping_00f5bb4e;
extern volatile std::uint32_t discovery_target_00f5bbdc;
extern volatile float discovery_interval_00753b54;
extern sockaddr discovery_ipx_broadcast_00f5a360;
extern sockaddr discovery_target_address_00f5a370;
extern sockaddr discovery_ipv4_broadcast_00f5a3e4;
extern std::uint8_t discovery_request_queue_00f5a3f4[20];
extern std::uint8_t discovery_ping_queue_00f5a9e4[20];
extern std::uint8_t discovery_server_queue_00f5a508[20];
extern std::uint8_t discovery_payload_00f5a408[256];
extern std::uint8_t discovery_received_00f5ba40[256];

std::uint8_t __cdecl discovery_enabled_005cc7b0();
float __cdecl discovery_interval_005cc7c0();
std::int32_t __cdecl discovery_socket_count_005cc7e0();
void __cdecl decode_discovery_address_005c6c20(std::uint8_t*, std::uint16_t*, const sockaddr*);
void check_discovery_metadata();

}
