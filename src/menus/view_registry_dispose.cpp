#include "menus/view_registry_dispose.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

__declspec(naked) void __fastcall dispose_registry_00610cf0(ViewRegistry*, void*) {
    __asm {
        cmp ecx, dword ptr [view_registry_00f728a4]
        jne regdispose_610d9b
        push esi
        mov esi, dword ptr [view_registry_array_00f728d0]
        test esi, esi
        je regdispose_610d90
        cmp dword ptr [esi], 0x0
        jle regdispose_610d5f
        push ebx
        push ebp
        push edi
    regdispose_610d13:
        mov ebx, dword ptr [esi]
        mov edi, dword ptr [esi + 0xc]
        test ebx, ebx
        je regdispose_610d3b
        mov eax, edi
        lea ecx, [eax + 4*ebx]
        lea eax, [edi + 0x4]
        cmp eax, ecx
        je regdispose_610d38
        mov edx, edi
        sub edx, eax
    regdispose_610d2c:
        mov ebp, dword ptr [eax]
        mov dword ptr [edx + eax], ebp
        add eax, 0x4
        cmp eax, ecx
        jne regdispose_610d2c
    regdispose_610d38:
        dec ebx
        mov dword ptr [esi], ebx
    regdispose_610d3b:
        mov edi, dword ptr [edi]
        test edi, edi
        je regdispose_610d57
        mov ecx, edi
        call dispose_registry_00610cf0
        push edi
        call mem_free_005cfccc
        mov esi, dword ptr [view_registry_array_00f728d0]
        add esp, 0x4
    regdispose_610d57:
        cmp dword ptr [esi], 0x0
        jg regdispose_610d13
        pop edi
        pop ebp
        pop ebx
    regdispose_610d5f:
        test esi, esi
        je regdispose_610d90
        mov eax, dword ptr [esi + 0xc]
        test eax, eax
        je regdispose_610d87
        push eax
        call mem_free_005cfccc
        add esp, 0x4
        mov dword ptr [esi + 0xc], 0x0
        mov dword ptr [esi], 0x0
        mov dword ptr [esi + 0x4], 0x0
    regdispose_610d87:
        push esi
        call mem_free_005cfccc
        add esp, 0x4
    regdispose_610d90:
        mov dword ptr [view_registry_array_00f728d0], 0x0
        pop esi
    regdispose_610d9b:
        ret
    }
}

}
