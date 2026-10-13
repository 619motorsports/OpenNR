#pragma once

#include <cstdint>

namespace nr2003 {
namespace network {

extern std::uint8_t network_started_00f542cc;
extern std::uint8_t port_ready_00f542dc;
extern std::uint16_t port_value_00f542de;
extern std::uint8_t port_disabled_00f542e2;

int __cdecl initialize_socket_port_005c7cc0();
std::uint16_t __cdecl socket_port_005c7ff0();
void check_socket_port();

}
}
