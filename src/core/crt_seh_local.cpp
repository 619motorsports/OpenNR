#include "crt_seh.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_seh_local_unwind_006c807a(void*, std::int32_t) {
    __asm {
        push ebx
        push esi
        push edi
        mov eax, dword ptr [esp + 0x10]
        push eax
        push -0x2
        push offset crt_seh_guard_006c8058
        push dword ptr fs:[0x0]
        mov dword ptr fs:[0x0], esp
    loc_6c8097:
        mov eax, dword ptr [esp + 0x20]
        mov ebx, dword ptr [eax + 0x8]
        mov esi, dword ptr [eax + 0xc]
        cmp esi, -0x1
        je short loc_6c80d4
        cmp esi, dword ptr [esp + 0x24]
        je short loc_6c80d4
        lea esi, [esi + 2*esi]
        mov ecx, dword ptr [ebx + 4*esi]
        mov dword ptr [esp + 0x8], ecx
        mov dword ptr [eax + 0xc], ecx
        cmp dword ptr [ebx + 4*esi + 0x4], 0x0
        jne short loc_6c80d2
        push 0x101
        mov eax, dword ptr [ebx + 4*esi + 0x8]
        call crt_seh_notify_006c810e
        call dword ptr [ebx + 4*esi + 0x8]
    loc_6c80d2:
        jmp short loc_6c8097
    loc_6c80d4:
        pop dword ptr fs:[0x0]
        add esp, 0xc
        pop edi
        pop esi
        pop ebx
        ret
    }
}

}
