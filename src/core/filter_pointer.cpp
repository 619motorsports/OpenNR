#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 004E34F0..004E34FF.
__declspec(naked) void __cdecl fix_filter_pointers_004e34f0(void*, void*) {
    __asm {
        mov eax, [esp + 4]
        test eax, eax
        jz filter_done
        mov ecx, [esp + 8]
        mov [eax + 8], ecx
    filter_done:
        ret
    }
}

}
