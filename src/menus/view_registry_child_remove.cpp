#include "menus/view_registry_dispose.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

__declspec(naked) void __cdecl remove_child_registry_006109c0(ViewRegistry*) {
    __asm {
        push ebx
        push esi
        mov esi, dword ptr [view_registry_array_00f728d0]
        test esi, esi
        je regdispose_610a2b
        mov ebx, dword ptr [esp + 0xc]
        test ebx, ebx
        je regdispose_610a2b
        mov ecx, dword ptr [esi]
        xor eax, eax
        push ebp
        push edi
        test ecx, ecx
        jle regdispose_6109ef
        mov edi, dword ptr [esi + 0xc]
        mov edx, edi
    regdispose_6109e3:
        cmp ebx, dword ptr [edx]
        je regdispose_610a2e
        inc eax
        add edx, 0x4
        cmp eax, ecx
        jl regdispose_6109e3
    regdispose_6109ef:
        mov eax, dword ptr [esi + 0xc]
        lea edx, [eax + 4*ecx]
    regdispose_6109f5:
        mov edi, dword ptr [esi]
        test edi, edi
        je regdispose_610a19
        mov ecx, dword ptr [esi + 0xc]
        lea eax, [edx + 0x4]
        lea ecx, [ecx + 4*edi]
        cmp eax, ecx
        je regdispose_610a16
        sub edx, eax
    regdispose_610a0a:
        mov ebp, dword ptr [eax]
        mov dword ptr [edx + eax], ebp
        add eax, 0x4
        cmp eax, ecx
        jne regdispose_610a0a
    regdispose_610a16:
        dec edi
        mov dword ptr [esi], edi
    regdispose_610a19:
        mov ecx, ebx
        call dispose_registry_00610cf0
        push ebx
        call mem_free_005cfccc
        add esp, 0x4
        pop edi
        pop ebp
    regdispose_610a2b:
        pop esi
        pop ebx
        ret
    regdispose_610a2e:
        lea edx, [edi + 4*eax]
        jmp regdispose_6109f5
    }
}

}
