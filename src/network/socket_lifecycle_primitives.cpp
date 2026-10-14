#include "socket_lifecycle.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) bool __cdecl socket_list_open_005c6ec0() {
    __asm {
        mov ecx, dword ptr [socket_count_00f48b58]
        xor eax, eax
        test ecx, ecx
        setg al
        ret
    }
}

}

