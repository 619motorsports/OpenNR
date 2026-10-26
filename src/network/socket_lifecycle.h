#pragma once

#include "socket_service.h"

namespace nr2003::network {

std::uint32_t __cdecl socket_progress_005c5410(SocketObject*);
void __cdecl begin_socket_005c55c0(SocketObject*);
void __cdecl close_socket_object_005c5680(SocketObject*);
void __cdecl force_close_socket_005c56f0(SocketObject*);
bool __cdecl socket_list_open_005c6ec0();
int WSAAPI close_native_socket_006c3776(SOCKET);
void check_socket_lifecycle_primitives();

}
