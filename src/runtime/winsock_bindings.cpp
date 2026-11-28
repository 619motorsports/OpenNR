#include "network/socket_address.h"
#include "network/socket_lifecycle.h"
#include "winsock_legacy.h"

// Main 006C3776..006C37DB: forward the original packets without a frame.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::network {

int WSAAPI close_native_socket_006c3776(SOCKET socket) {
    return ::closesocket(socket);
}

int WSAAPI ioctl_native_socket_006c377c(SOCKET socket, long command, u_long* value) {
    return ::ioctlsocket(socket, command, value);
}

int WSAAPI bind_native_socket_006c3782(SOCKET socket, const sockaddr* address, int size) {
    return ::bind(socket, address, size);
}

int WSAAPI set_native_socket_option_006c3788(SOCKET socket, int level, int option,
    const char* value, int size) {
    return ::nr2003_setsockopt(socket, level, option, value, size);
}

SOCKET WSAAPI create_native_socket_006c378e(int family, int type, int protocol) {
    return ::socket(family, type, protocol);
}

int WSAAPI get_native_socket_error_006c3794() {
    return ::WSAGetLastError();
}

int WSAAPI send_native_datagram_006c37a0(SOCKET socket, const char* data, int size,
    int flags, const sockaddr* address, int address_size) {
    return ::sendto(socket, data, size, flags, address, address_size);
}

void WSAAPI set_native_socket_error_006c37ac(int error) {
    ::WSASetLastError(error);
}

int WSAAPI receive_native_datagram_006c37b2(SOCKET socket, char* data, int size,
    int flags, sockaddr* address, int* address_size) {
    return ::nr2003_recvfrom(socket, data, size, flags, address, address_size);
}

u_short WSAAPI host_native_short_006c37be(u_short value) {
    return ::ntohs(value);
}

u_long WSAAPI host_native_long_006c37c4(u_long value) {
    return ::ntohl(value);
}

u_short WSAAPI network_native_short_006c37ca(u_short value) {
    return ::htons(value);
}

int WSAAPI connect_native_socket_006c37d0(SOCKET socket, const sockaddr* address, int size) {
    return ::connect(socket, address, size);
}

u_long WSAAPI network_native_long_006c37d6(u_long value) {
    return ::htonl(value);
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
