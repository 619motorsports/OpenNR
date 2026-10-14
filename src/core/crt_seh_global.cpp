#include "crt_seh.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_seh_global_unwind_006c8038(void*) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push ebp
        push 0x0
        push 0x0
        push offset loc_6c8050
        push dword ptr [ebp + 0x8]
        call crt_seh_rtl_unwind_006da0da
    loc_6c8050:
        pop ebp
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    }
}

}
