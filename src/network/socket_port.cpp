#include "socket_port.h"

#include <winsock2.h>

namespace nr2003 {
namespace network {

std::uint8_t network_started_00f542cc{};
std::uint8_t port_ready_00f542dc{};
std::uint16_t port_value_00f542de{};
std::uint8_t port_disabled_00f542e2{};

int __cdecl initialize_socket_port_005c7cc0() {
    if (port_ready_00f542dc != 0) {
        return 1;
    }
    if (port_disabled_00f542e2 != 0) {
        return 0;
    }
    const auto service = getservbyname("papy_mpy_ip", "udp");
    if (service == nullptr) {
        port_value_00f542de = 0x7FFE;
    } else {
        port_value_00f542de = ntohs(service->s_port);
    }
    port_ready_00f542dc = 1;
    return 1;
}

std::uint16_t __cdecl socket_port_005c7ff0() {
    return network_started_00f542cc != 0 && port_ready_00f542dc != 0 ? port_value_00f542de : 0;
}

}
}
