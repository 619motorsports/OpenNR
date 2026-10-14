#include "view_registry_registration.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) bool __fastcall insert_registry_resource_00610e50(ViewRegistry*, void*, void*) {
    __asm {
        sub esp, 0x8
        xor eax, eax
        push ebx
        mov ebx, ecx
        push ebp
        mov ebp, dword ptr [esp + 0x14]
        push esi
        mov esi, dword ptr [ebx + 0xc11]
        test esi, esi
        jle registry_610e7b
        lea ecx, [ebx + 0x11]
    registry_610e6b:
        cmp dword ptr [ecx], ebp
        je registry_610f3e
        inc eax
        add ecx, 0x4
        cmp eax, esi
        jl registry_610e6b
    registry_610e7b:
        cmp esi, 0x300
        jne registry_610e8e
        pop esi
        pop ebp
        xor al, al
        pop ebx
        add esp, 0x8
        ret 0x4
    registry_610e8e:
        push edi
        xor edi, edi
        test esi, esi
        jle registry_610ed5
        lea eax, [ebx + 0x11]
        mov dword ptr [esp + 0x10], eax
        jmp registry_610ea2
    registry_610e9e:
        mov ebp, dword ptr [esp + 0x1c]
    registry_610ea2:
        mov ecx, dword ptr [esp + 0x10]
        mov ecx, dword ptr [ecx]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 0x10]
        mov edx, dword ptr [ebp]
        mov ecx, ebp
        mov dword ptr [esp + 0x14], eax
        call dword ptr [edx + 0x10]
        mov ecx, dword ptr [esp + 0x14]
        cmp ecx, eax
        jg registry_610ed1
        mov ecx, dword ptr [esp + 0x10]
        inc edi
        add ecx, 0x4
        cmp edi, esi
        mov dword ptr [esp + 0x10], ecx
        jl registry_610e9e
    registry_610ed1:
        mov ebp, dword ptr [esp + 0x1c]
    registry_610ed5:
        cmp esi, edi
        jle registry_610eea
        lea eax, [ebx + 4*esi + 0x11]
        sub esi, edi
    registry_610edf:
        mov ecx, dword ptr [eax - 0x4]
        mov dword ptr [eax], ecx
        add eax, -0x4
        dec esi
        jne registry_610edf
    registry_610eea:
        mov dword ptr [ebx + 4*edi + 0x11], ebp
        mov edx, dword ptr [ebx + 0xc11]
        inc edx
        mov ecx, ebp
        mov dword ptr [ebx + 0xc11], edx
        mov edx, dword ptr [ebp]
        call dword ptr [edx + 0x44]
        test al, al
        pop edi
        jne registry_610f14
        mov eax, dword ptr [ebp]
        mov ecx, ebp
        call dword ptr [eax + 0x48]
        test al, al
        je registry_610f2e
    registry_610f14:
        mov ecx, dword ptr [ebx + 0x1815]
        mov dword ptr [ebx + 4*ecx + 0xc15], ebp
        mov eax, dword ptr [ebx + 0x1815]
        inc eax
        mov dword ptr [ebx + 0x1815], eax
    registry_610f2e:
        mov edx, dword ptr [ebp]
        push ebx
        mov ecx, ebp
        call dword ptr [edx + 0x5c]
        mov dword ptr [ebp + 0x43], 0x0
    registry_610f3e:
        pop esi
        pop ebp
        mov al, 0x1
        pop ebx
        add esp, 0x8
        ret 0x4
    }
}

}

