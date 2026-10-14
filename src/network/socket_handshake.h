#pragma once

#include "socket_ticks.h"

namespace nr2003::network {

static_assert(sizeof(sockaddr) == 16);
extern sockaddr socket_received_address_00f48b80;
extern std::int32_t socket_received_address_size_00f48b90;
extern char connect_error_format_007537ac[3];
extern char full_reply_007537b0[5];
extern char reply_error_format_007537b8[3];
extern char bind_error_format_007537bc[3];
extern char poll_error_format_007537c0[3];

bool __cdecl socket_address_exists_005c7050(const sockaddr*, std::uint32_t);
int __cdecl advance_socket_handshake_005c70b0(SocketObject*);
void check_socket_handshake_primitives();

// These original address helpers remain genuine source dependencies.
void __cdecl decode_socket_address_005c84b0(std::uint8_t*, const sockaddr*);
void __cdecl format_socket_address_005c8410(char*, const std::uint8_t*);
int __cdecl find_socket_adapter_005c5130(std::int32_t*, const std::uint8_t*);

int WSAAPI ioctl_native_socket_006c377c(SOCKET, long, u_long*);
int WSAAPI get_native_socket_option_006c3782(SOCKET, int, int, char*, int*);
int WSAAPI set_native_socket_option_006c3788(SOCKET, int, int, const char*, int);
SOCKET WSAAPI create_native_socket_006c378e(int, int, int);
int WSAAPI get_native_socket_error_006c3794();
void WSAAPI set_native_socket_error_006c37ac(int);
int WSAAPI receive_native_datagram_006c37b2(SOCKET, char*, int, int, sockaddr*, int*);
u_long WSAAPI host_native_long_006c37c4(u_long);
u_short WSAAPI network_native_short_006c37ca(u_short);
int WSAAPI connect_native_socket_006c37d0(SOCKET, const sockaddr*, int);
int WSAAPI bind_native_socket_006c37d6(SOCKET, const sockaddr*, int);

}
