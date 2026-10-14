#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) void WSAAPI set_native_socket_error_006c37ac(int) {
    __asm { JMP dword ptr [WSASetLastError] }
}

}
