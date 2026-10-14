#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) u_long WSAAPI network_native_long_006c37d6(u_long) {
    __asm { JMP dword ptr [htonl] }
}

}
