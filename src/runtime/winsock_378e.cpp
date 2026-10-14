#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) SOCKET WSAAPI create_native_socket_006c378e(int, int, int) {
    __asm { JMP dword ptr [socket] }
}

}
