#include "session_queues.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) SocketObject* __cdecl context_socket_005c2e30(const std::uint8_t*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov eax, dword ptr [eax + 0x9]
        ret
    }
}

}

