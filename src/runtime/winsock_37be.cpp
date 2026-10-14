#include "network/socket_address.h"

namespace nr2003::network {

__declspec(naked) u_short WSAAPI host_native_short_006c37be(u_short) {
    __asm { JMP dword ptr [ntohs] }
}

}
