#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) u_long WSAAPI host_native_long_006c37c4(u_long) {
    __asm { JMP dword ptr [ntohl] }
}

}
