#include "menus/view_registry_geometry.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void __fastcall set_registry_rectangle_00610a70(ViewRegistry*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        sub esp, 0x8
        push ebx
        mov ebx, dword ptr [esp + 0x10]
        push ebp
        mov edx, dword ptr [esp + 0x20]
        push esi
        push edi
        mov edi, dword ptr [esp + 0x24]
        mov esi, ecx
        mov ecx, dword ptr [esp + 0x20]
        mov eax, edi
        sub eax, ebx
        sub edx, ecx
        mov ebp, eax
        mov dword ptr [esp + 0x10], eax
        and ebp, 0x80000001
        mov dword ptr [esp + 0x14], edx
        mov cl, 0x1
        jns viewgeom_610aa8
        dec ebp
        or ebp, -0x2
        inc ebp
    viewgeom_610aa8:
        je viewgeom_610ab6
        xor cl, cl
        inc eax
        inc edx
        mov dword ptr [esp + 0x10], eax
        mov dword ptr [esp + 0x14], edx
    viewgeom_610ab6:
        fild dword ptr [esp + 0x10]
        fidiv dword ptr [esp + 0x14]
        fcomp dword ptr [registry_aspect_limit_006f8e34]
        fnstsw ax
        and eax, 0x100
        jne viewgeom_610ae6
        shl edx, 0x2
        mov eax, 0x55555556
        imul edx
        mov eax, edx
        shr eax, 0x1f
        add edx, eax
        test cl, cl
        jne viewgeom_610ae3
        dec edx
    viewgeom_610ae3:
        lea edi, [edx + ebx]
    viewgeom_610ae6:
        mov ecx, dword ptr [esp + 0x20]
        mov edx, dword ptr [esp + 0x28]
        mov dword ptr [esi + 0x8], edi
        mov dword ptr [esi], ebx
        mov dword ptr [esi + 0x4], ecx
        mov dword ptr [esi + 0xc], edx
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x8
        ret 0x10
    }
}

}

