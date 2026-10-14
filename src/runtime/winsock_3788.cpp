#include "network/socket_handshake.h"
#include "winsock_legacy.h"

namespace nr2003::network {

__declspec(naked) int WSAAPI set_native_socket_option_006c3788(SOCKET, int, int, const char*, int) {
    __asm { JMP dword ptr [nr2003_setsockopt] }
}

}
