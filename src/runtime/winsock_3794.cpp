#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) int WSAAPI get_native_socket_error_006c3794() {
    __asm { JMP dword ptr [WSAGetLastError] }
}

}
