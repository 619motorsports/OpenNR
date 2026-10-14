#include "menus/view_registry_geometry.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) ViewRegistry* __fastcall initialize_child_registry_00610c30(ViewRegistry*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        sub esp, 0x10
        push ebx
        push ebp
        push esi
        push edi
        mov esi, ecx
        xor eax, eax
        sub esp, 0x10
        xor ecx, ecx
        mov dword ptr [esi + 0x8], eax
        mov eax, dword ptr [esp + 0x34]
        mov ebx, esp
        xor edx, edx
        mov dword ptr [esi], edx
        mov edx, dword ptr [esp + 0x3c]
        mov dword ptr [esi + 0xc], ecx
        mov ecx, dword ptr [esp + 0x38]
        mov dword ptr [ebx], eax
        xor edi, edi
        mov dword ptr [esi + 0x4], edi
        mov edi, dword ptr [esp + 0x40]
        mov dword ptr [ebx + 0x4], ecx
        lea edx, [eax + edx - 0x1]
        lea edi, [ecx + edi - 0x1]
        mov ecx, esi
        mov dword ptr [ebx + 0x8], edx
        mov dword ptr [ebx + 0xc], edi
        call set_registry_rectangle_00610a70
        mov byte ptr [esi + 0x10], 0x0
        call get_view_registry_00610890
        mov edx, dword ptr [eax + 0x8]
        mov ecx, dword ptr [eax]
        mov edi, dword ptr [eax + 0x4]
        mov eax, dword ptr [eax + 0xc]
        mov ebx, esi
        mov dword ptr [esp + 0x18], edx
        mov dword ptr [esp + 0x1c], eax
        mov edx, dword ptr [ebx]
        cmp ecx, edx
        mov ebp, dword ptr [ebx + 0x4]
        mov eax, dword ptr [ebx + 0x8]
        mov ebx, dword ptr [ebx + 0xc]
        jne viewgeom_610cbc
        cmp edi, ebp
        jne viewgeom_610cbc
        cmp dword ptr [esp + 0x18], eax
        jne viewgeom_610cbc
        cmp dword ptr [esp + 0x1c], ebx
        jne viewgeom_610cbc
        mov byte ptr [esi + 0x10], 0x1
    viewgeom_610cbc:
        xor eax, eax
        mov byte ptr [esi + 0x241d], 0x1
        mov dword ptr [esi + 0xc11], eax
        mov dword ptr [esi + 0x1815], eax
        mov dword ptr [esi + 0x2419], eax
        mov dword ptr [esi + 0x2424], eax
        mov eax, esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x10
        ret 0x10
    }
}

}

