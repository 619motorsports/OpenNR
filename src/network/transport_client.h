#pragma once
#include "serial_transport.h"
#include "loopback.h"
#include "tapi_pool.h"
#include "socket_ticks.h"

namespace nr2003::network {
int __cdecl create_client_transport_005c34f0(SocketObject**, std::uint8_t*);
void __cdecl release_client_transport_005c3550(SocketObject*);
int __cdecl create_socket_client_005c4ce0(SocketObject**, const std::uint8_t*);
void __cdecl release_socket_client_005c51e0(SocketObject*);
std::uint8_t __cdecl network_started_005c7d20();
void __cdecl release_serial_client_005ca9f0(SocketObject*);
void __cdecl release_tapi_client_005c88f0(SocketObject*);
}
