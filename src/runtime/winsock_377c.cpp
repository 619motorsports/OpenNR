#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) int WSAAPI ioctl_native_socket_006c377c(SOCKET, long, u_long*) {
    __asm { JMP dword ptr [ioctlsocket] }
}

}
