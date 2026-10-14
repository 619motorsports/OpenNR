#include "view_registry_registration.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) bool __fastcall bind_registry_identity_00610da0(ViewRegistry*, void*, void*, void*) {
    __asm {
        push ebx
        push esi
        push edi
        mov edi, dword ptr [esp + 0x10]
        push edi
        mov esi, ecx
        call insert_registry_resource_00610e50
        mov bl, al
        test bl, bl
        je registry_610e0b
        mov eax, dword ptr [esp + 0x14]
        mov edx, dword ptr [edi]
        mov ecx, edi
        mov dword ptr [edi + 0x43], eax
        call dword ptr [edx + 0x8]
        mov edi, dword ptr [edi + 0x43]
        test edi, edi
        je registry_610e0b
        mov eax, dword ptr [edi]
        mov ecx, edi
        call dword ptr [eax + 0x5c]
        test al, al
        je registry_610e0b
        mov ecx, dword ptr [esi + 0x2419]
        xor eax, eax
        test ecx, ecx
        jle registry_610df3
        lea edx, [esi + 0x1819]
    registry_610de7:
        cmp dword ptr [edx], edi
        je registry_610df3
        inc eax
        add edx, 0x4
        cmp eax, ecx
        jl registry_610de7
    registry_610df3:
        cmp eax, ecx
        jne registry_610e0b
        mov dword ptr [esi + 4*ecx + 0x1819], edi
        mov eax, dword ptr [esi + 0x2419]
        inc eax
        mov dword ptr [esi + 0x2419], eax
    registry_610e0b:
        pop edi
        mov al, bl
        pop esi
        pop ebx
        ret 0x8
    }
}

__declspec(naked) bool __fastcall bind_registry_resource_00610e20(ViewRegistry*, void*, void*, void*) {
    __asm {
        push ebx
        push esi
        mov esi, dword ptr [esp + 0xc]
        push esi
        call insert_registry_resource_00610e50
        mov bl, al
        test bl, bl
        je registry_610e40
        mov eax, dword ptr [esp + 0x10]
        mov edx, dword ptr [esi]
        mov ecx, esi
        mov dword ptr [esi + 0x43], eax
        call dword ptr [edx + 0x8]
    registry_610e40:
        mov al, bl
        pop esi
        pop ebx
        ret 0x8
    }
}

}

