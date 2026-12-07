#pragma once
#include "../platform/msvc_alias.h"

#include "socket_factory.h"

namespace nr2003::network {

struct PendingSocketAddress {
    std::int32_t socket_index;
    sockaddr address;
};
NR_ASSERT_LAYOUT_32((sizeof(PendingSocketAddress) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(PendingSocketAddress, address) == 4), "");
extern PendingSocketAddress pending_socket_addresses_00f48418[4];
NR_ASSERT_LAYOUT_32((sizeof(pending_socket_addresses_00f48418) == 80), "");
extern std::int32_t socket_last_interrupt_00753198;
extern char server_identity_007530dc[25];
extern char client_identity_007530f8[25];
extern char full_reply_format_00753794[8];
extern char server_reply_format_0075379c[6];
extern char client_reply_format_007537a4[6];

void __cdecl socket_send_phase_005c61a0(SocketObject*);
std::int32_t __cdecl socket_object_index_005c6b50(SocketObject*);
std::uint32_t __cdecl socket_port_token_005c6b30(SocketObject*);
void check_socket_port_tokens();

void __cdecl socket_receive_phase_005c63a0(SocketObject*);
bool __cdecl poll_socket_handshake_005c6f30();
int __cdecl queue_socket_handshake_005c7330();

int WSAAPI send_native_datagram_006c37a0(SOCKET, const char*, int, int, const sockaddr*, int);

}
