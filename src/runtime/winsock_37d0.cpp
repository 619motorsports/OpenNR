#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) int WSAAPI connect_native_socket_006c37d0(SOCKET, const sockaddr*, int) {
    __asm { JMP dword ptr [connect] }
}

}
