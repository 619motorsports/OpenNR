#include "menus/view_registry_geometry.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void __fastcall refresh_registry_geometry_00610b10(ViewRegistry*, void*) {
    __asm {
        mov eax, dword ptr [view_registry_00f728a4]
        push ebx
        push ebp
        mov ebp, ecx
        xor ebx, ebx
        push esi
        cmp ebp, eax
        push edi
        jne viewgeom_610b44
        mov eax, dword ptr [view_registry_array_00f728d0]
        cmp eax, ebx
        je viewgeom_610b44
        mov esi, dword ptr [eax + 0xc]
        mov eax, dword ptr [eax]
        lea edi, [esi + 4*eax]
        cmp esi, edi
        je viewgeom_610b44
    viewgeom_610b36:
        mov ecx, dword ptr [esi]
        call refresh_registry_geometry_00610b10
        add esi, 0x4
        cmp esi, edi
        jne viewgeom_610b36
    viewgeom_610b44:
        cmp byte ptr [ebp + 0x10], bl
        je viewgeom_610b7a
        call get_renderer_surface_005d35f0
        mov esi, eax
        mov ecx, esi
        mov edx, dword ptr [esi]
        call dword ptr [edx + 0x4]
        mov edi, eax
        mov eax, dword ptr [esi]
        mov ecx, esi
        dec edi
        call dword ptr [eax]
        sub esp, 0x10
        xor ecx, ecx
        mov edx, esp
        dec eax
        mov dword ptr [edx], ebx
        mov dword ptr [edx + 0x4], ecx
        mov ecx, ebp
        mov dword ptr [edx + 0x8], eax
        mov dword ptr [edx + 0xc], edi
        call set_registry_rectangle_00610a70
    viewgeom_610b7a:
        pop edi
        mov byte ptr [ebp + 0x241e], bl
        pop esi
        pop ebp
        pop ebx
        ret
    }
}

}

