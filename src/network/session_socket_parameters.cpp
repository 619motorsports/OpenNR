#include "session_queues.h"

namespace nr2003::network {

// NR2003.exe 005C34D0, 13 bytes; 005C34E0, 14 bytes. Preserve the caller's live stack arguments.
__declspec(naked) float __cdecl context_start_first_005c34d0(SocketObject*, float) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [esp + 4], eax
        mov ecx, dword ptr [eax + 4]
        jmp dword ptr [ecx]
    }
}

__declspec(naked) float __cdecl context_start_second_005c34e0(SocketObject*, SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [esp + 4], eax
        mov ecx, dword ptr [eax + 4]
        jmp dword ptr [ecx + 4]
    }
}

}
