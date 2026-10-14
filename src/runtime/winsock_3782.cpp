#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) int WSAAPI bind_native_socket_006c3782(SOCKET, const sockaddr*, int) {
    __asm { JMP dword ptr [bind] }
}

}
