#include "rts_persistent_archive_lifecycle.h"

namespace nr::physics {
// RTS 10001AD0: retain the nested deletion flag at original entry ESP-4.
__declspec(naked) bool __cdecl release_persistent_10001ad0(void*) {
    __asm {
        mov ecx, [esp+4]
        test ecx, ecx
        jnz decrement
        mov al, 1
        ret
    decrement:
        mov eax, [ecx+4]
        dec eax
        mov [ecx+4], eax
        jnz retained
        mov eax, [ecx]
        push 1
        call dword ptr [eax+8]
        mov al, 1
        ret
    retained:
        xor al, al
        ret
    }
}
}
