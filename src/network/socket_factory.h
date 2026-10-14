#pragma once

#include "socket_pool.h"
#include "address_enumeration.h"

namespace nr2003::network {

int __cdecl create_socket_object_005c51f0(SocketObject**, const SocketAddressList*);
int __cdecl ipv4_available_005c7d30();
int __cdecl ipx_available_005c7e70();
extern SocketDispatch socket_dispatch_00753118;
static_assert(sizeof(SocketDispatch) == 0x50);
void check_socket_availability();
void check_socket_dispatch_leaves();

float __cdecl socket_parameter_005c53f0();
float __cdecl socket_parameter_005c5400();
std::int32_t __cdecl socket_state_005c5450(SocketObject*);
std::uint32_t __cdecl socket_send_capacity_005c5460(SocketObject*);
std::uint32_t __cdecl socket_receive_size_005c5480(SocketObject*);
std::int32_t __cdecl socket_send_interval_005c54a0(SocketObject*);
std::int32_t __cdecl socket_receive_interval_005c54c0(SocketObject*);
void __cdecl write_socket_header_005c54e0(SocketObject*, std::uint8_t*);
void __cdecl read_socket_header_005c5510(SocketObject*, std::uint8_t*);
std::uint8_t* __cdecl socket_send_buffer_005c55a0(SocketObject*);
std::uint8_t* __cdecl socket_receive_buffer_005c55b0(SocketObject*);
bool __cdecl socket_ready_005c5750(SocketObject*);
// These original tick targets remain genuine source dependencies.
void __cdecl socket_first_tick_005c60d0(SocketObject*);
void __cdecl socket_second_tick_005c6340(SocketObject*);

}
