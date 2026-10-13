#include "socket_service.h"

#include <cstring>

namespace nr2003 {
namespace network {

int __cdecl open_socket_list_005c6d40(SocketAddressList* addresses) {
    std::int32_t index = 0;
    for (; index < addresses->count; ++index) {
        if (open_socket_005c6dd0(&sockets_00f48b60[index], &addresses->entries[index]) == 0) {
            break;
        }
    }
    if (index == addresses->count) {
        socket_count_00f48b58 = index;
        return 1;
    }
    while (--index >= 0) {
        close_socket_005c6f20(sockets_00f48b60[index]);
        sockets_00f48b60[index] = INVALID_SOCKET;
    }
    socket_count_00f48b58 = 0;
    return 0;
}

int __cdecl open_socket_005c6dd0(SOCKET* output, SocketAddressEntry* address) {
    const auto family = address->family;
    int af;
    int protocol;
    if (family == 0) {
        af = AF_INET;
        protocol = IPPROTO_UDP;
    } else if (family == 1) {
        af = AF_IPX;
        protocol = 1000;
    } else {
        *output = INVALID_SOCKET;
        return 0;
    }
    const auto handle = socket(af, SOCK_DGRAM, protocol);
    *output = handle;
    if (handle == INVALID_SOCKET) {
        return 0;
    }
    int broadcast = 1;
    if (family == 1 || setsockopt(handle, SOL_SOCKET, SO_BROADCAST,
                                reinterpret_cast<char*>(&broadcast), 4) == 0) {
        const auto port = socket_port_005c7ff0();
        sockaddr destination;
        make_socket_address_005c6bb0(&destination, address, port);
        if (bind(handle, &destination, 0x10) == 0) {
            u_long nonblocking = 1;
            if (ioctlsocket(handle, FIONBIO, &nonblocking) == 0) {
                return 1;
            }
        }
    }
    closesocket(handle);
    *output = INVALID_SOCKET;
    return 0;
}

void __cdecl close_socket_list_005c6ed0(SocketAddressList*) {
    for (std::int32_t index = 0; index < socket_count_00f48b58; ++index) {
        close_socket_005c6f20(sockets_00f48b60[index]);
        sockets_00f48b60[index] = INVALID_SOCKET;
    }
    socket_count_00f48b58 = 0;
}

void __cdecl close_socket_005c6f20(SOCKET socket) {
    closesocket(socket);
}

void __cdecl make_socket_address_005c6bb0(sockaddr* output, SocketAddressEntry* input, u_short port) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(output);
    if (input->family == 0) {
        output->sa_family = AF_INET;
        const auto network_port = htons(port);
        std::memcpy(bytes + 2, &network_port, 2);
        u_long address;
        std::memcpy(&address, input->address, 4);
        address = htonl(address);
        std::memcpy(bytes + 4, &address, 4);
    } else if (input->family == 1) {
        std::memcpy(bytes + 2, input->address, 4);
        output->sa_family = AF_IPX;
        std::memcpy(bytes + 6, input->address + 4, 4);
        std::memcpy(bytes + 10, input->address + 8, 2);
        const auto network_port = htons(port);
        std::memcpy(bytes + 12, &network_port, 2);
    }
}

}
}
