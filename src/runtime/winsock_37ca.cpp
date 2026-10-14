#include "network/socket_handshake.h"

namespace nr2003::network {

__declspec(naked) u_short WSAAPI network_native_short_006c37ca(u_short) {
    __asm { JMP dword ptr [htons] }
}

}
