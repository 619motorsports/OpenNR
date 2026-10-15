#pragma once

#include "socket_lifecycle.h"

namespace nr2003::network {

void __cdecl release_session_socket_005c3600(SocketObject*);
void __cdecl release_local_socket_005cf2c0(SocketObject*);
void __cdecl release_serial_socket_005caa80(SocketObject*);
void __cdecl release_tapi_socket_005c8980(SocketObject*);
void __cdecl destroy_serial_socket_005caec0(SocketObject*);
std::int32_t __cdecl restore_serial_socket_005caef0(SocketObject*);

}
