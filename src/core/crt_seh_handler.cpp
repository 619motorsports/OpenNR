#include "crt_seh.h"

namespace nr2003::core {

#if !defined(NR2003_CONFIG_SEH_IMPORT)
// Main 006C8038: _global_unwind2 wrapper preserving callee-saved registers across RtlUnwind.
__declspec(naked) void __cdecl crt_seh_global_unwind_006c8038(void*) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push ebp
        push 0
        push 0
        push offset unwind_resume
        push dword ptr [ebp + 8]
        call RtlUnwind
    unwind_resume:
        pop ebp
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    }
}
#endif

__declspec(naked) std::int32_t __cdecl crt_seh_handler_006ca5d0(EXCEPTION_RECORD*, void*, CONTEXT*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x8
        push ebx
        push esi
        push edi
        push ebp
        cld
        mov ebx, dword ptr [ebp + 0xc]
        mov eax, dword ptr [ebp + 0x8]
        test dword ptr [eax + 0x4], 0x6
        jne loc_6ca670
        mov dword ptr [ebp - 0x8], eax
        mov eax, dword ptr [ebp + 0x10]
        mov dword ptr [ebp - 0x4], eax
        lea eax, [ebp - 0x8]
        mov dword ptr [ebx - 0x4], eax
        mov esi, dword ptr [ebx + 0xc]
        mov edi, dword ptr [ebx + 0x8]
    loc_6ca603:
        cmp esi, -0x1
        je short loc_6ca669
        lea ecx, [esi + 2*esi]
        cmp dword ptr [edi + 4*ecx + 0x4], 0x0
        je short loc_6ca657
        push esi
        push ebp
        lea ebp, [ebx + 0x10]
        call dword ptr [edi + 4*ecx + 0x4]
        pop ebp
        pop esi
        mov ebx, dword ptr [ebp + 0xc]
        or eax, eax
        je short loc_6ca657
        js short loc_6ca662
        mov edi, dword ptr [ebx + 0x8]
        push ebx
#if defined(NR2003_CONFIG_SEH_IMPORT)
        call _global_unwind2
#else
        call crt_seh_global_unwind_006c8038
#endif
        add esp, 0x4
        lea ebp, [ebx + 0x10]
        push esi
        push ebx
        call crt_seh_local_unwind_006c807a
        add esp, 0x8
        lea ecx, [esi + 2*esi]
        push 0x1
        mov eax, dword ptr [edi + 4*ecx + 0x8]
        call crt_seh_notify_006c810e
        mov eax, dword ptr [edi + 4*ecx]
        mov dword ptr [ebx + 0xc], eax
        call dword ptr [edi + 4*ecx + 0x8]
    loc_6ca657:
        mov edi, dword ptr [ebx + 0x8]
        lea ecx, [esi + 2*esi]
        mov esi, dword ptr [edi + 4*ecx]
        jmp short loc_6ca603
    loc_6ca662:
        mov eax, 0x0
        jmp short loc_6ca685
    loc_6ca669:
        mov eax, 0x1
        jmp short loc_6ca685
    loc_6ca670:
        push ebp
        lea ebp, [ebx + 0x10]
        push -0x1
        push ebx
        call crt_seh_local_unwind_006c807a
        add esp, 0x8
        pop ebp
        mov eax, 0x1
    loc_6ca685:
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
