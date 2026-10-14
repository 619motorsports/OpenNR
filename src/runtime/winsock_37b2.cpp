#include "network/socket_handshake.h"
#include "winsock_legacy.h"

namespace nr2003::network {

__declspec(naked) int WSAAPI receive_native_datagram_006c37b2(SOCKET, char*, int, int, sockaddr*, int*) {
    __asm { JMP dword ptr [nr2003_recvfrom] }
}

}
