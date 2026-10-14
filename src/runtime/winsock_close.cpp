#include "network/socket_lifecycle.h"

namespace nr2003::network {

__declspec(naked) int WSAAPI close_native_socket_006c3776(SOCKET) {
    __asm { jmp dword ptr [closesocket] }
}

}
