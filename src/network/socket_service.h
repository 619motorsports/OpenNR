#pragma once
#include "../platform/msvc_alias.h"

#include "socket_packets.h"

namespace nr2003 {
namespace network {

void __cdecl report_icmp_005c5f70(SocketObject*, const std::uint8_t*);
std::int32_t __cdecl task_rate_005f7c50();
extern std::int32_t task_rate_override_00755a18;
extern std::int32_t task_rate_value_007559b4;
extern std::int32_t socket_count_00f48b58;

void __cdecl format_network_message_00619640(char*, int, int, const char*);
void __cdecl report_socket_text_005c3030(SocketObject*, const char*);
void __cdecl find_socket_context_005c3060(SocketObject*, std::uint8_t**);
void __cdecl append_socket_report_005c3130(std::uint8_t*, const char*);
bool __cdecl next_socket_context_005c2d60(std::uint8_t**);
extern std::uint8_t socket_context_storage_00f0d698[44][0x128D];
extern std::uint8_t primary_socket_context_00f0d698[0x128D];
extern std::uint8_t socket_contexts_00f0e925[43][0x128D];

#pragma pack(push, 1)
struct SocketAddressEntry {
    std::int32_t family;
    std::uint8_t address[0xE];
};
struct SocketAddressList {
    std::int32_t count;
    std::int32_t unknown;
    SocketAddressEntry entries[8];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(SocketAddressEntry) == 0x12), "Socket address stride");
NR_ASSERT_LAYOUT_32((offsetof(SocketAddressList, entries) == 8), "Socket address list offset");

int __cdecl open_socket_list_005c6d40(SocketAddressList*);
int __cdecl open_socket_005c6dd0(SOCKET*, SocketAddressEntry*);
std::uint32_t __cdecl close_socket_list_005c6ed0(SocketAddressList*);
void __cdecl close_socket_005c6f20(SOCKET);
void __cdecl make_socket_address_005c6bb0(sockaddr*, SocketAddressEntry*, u_short);
u_short __cdecl socket_port_005c7ff0();
void check_network_service_primitives();

}
}
