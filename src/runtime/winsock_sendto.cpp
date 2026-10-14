#include "network/socket_ticks.h"

namespace nr2003::network {

__declspec(naked) int WSAAPI send_native_datagram_006c37a0(SOCKET, const char*, int, int, const sockaddr*, int) {
    __asm { JMP dword ptr [sendto] }
}

}
