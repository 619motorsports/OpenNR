#include "crt_heap_startup.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_stack_probe_006c5af0() {
    __asm {
        push ecx
        cmp eax, 0x1000
        lea ecx, [esp + 0x8]
        jb short loc_6c5b10
    loc_6c5afc:
        sub ecx, 0x1000
        sub eax, 0x1000
        test dword ptr [ecx], eax
        cmp eax, 0x1000
        jae short loc_6c5afc
    loc_6c5b10:
        sub ecx, eax
        mov eax, esp
        test dword ptr [ecx], eax
        mov esp, ecx
        mov ecx, dword ptr [eax]
        mov eax, dword ptr [eax + 0x4]
        push eax
        ret
    }
}

}
