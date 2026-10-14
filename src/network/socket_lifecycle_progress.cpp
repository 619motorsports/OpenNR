#include "socket_lifecycle.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) bool __cdecl socket_progress_005c5410(SocketObject*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        mov eax, dword ptr [esi + 0x8]
        mov cl, byte ptr [eax + 0xf5]
        test cl, cl
        je socklife_5c5440
        mov ecx, dword ptr [esi + 0x4]
        push esi
        call dword ptr [ecx + 0xc]
        add esp, 0x4
        cmp eax, 0x1
        jne socklife_5c5440
        push esi
        call socket_phase_005c6ba0
        add esp, 0x4
        test eax, eax
        jne socklife_5c5440
        pop esi
        ret
    socklife_5c5440:
        mov eax, 0x1
        pop esi
        ret
    }
}

}

