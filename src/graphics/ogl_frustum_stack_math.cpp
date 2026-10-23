#include "ogl_frustum_stack.h"
namespace nr::graphics {
// rend_ogl.dll 10057F30..10057FC4. Preserve public words, pending packets, and x87 order.
__declspec(naked) std::uint32_t __cdecl multiply_ogl_matrices3_10057f30(void*, const void*, const void*) {
    __asm {
        sub esp, 024h
        mov ecx, dword ptr [esp + 030h]
        push ebx
        push ebp
        mov ebp, dword ptr [esp + 034h]
        push esi
        push edi
        mov edi, dword ptr [esp + 038h]
        cmp edi, ebp
        je loc_10057f4d
        cmp edi, ecx
        mov esi, edi
        jne loc_10057f51
    loc_10057f4d:
        lea esi, [esp + 010h]
    loc_10057f51:
        mov ebx, esi
        lea eax, [ebp + 04h]
        sub ebx, ebp
        mov edx, esi
        mov ebp, 03h
    loc_10057f5f:
        fld dword ptr [eax + 04h]
        fmul dword ptr [ecx + 018h]
        fld dword ptr [eax]
        fmul dword ptr [ecx + 0ch]
        add eax, 0ch
        add edx, 0ch
        dec ebp
        faddp st(1), st
        fld dword ptr [eax - 010h]
        fmul dword ptr [ecx]
        faddp st(1), st
        fstp dword ptr [edx - 0ch]
        fld dword ptr [eax - 08h]
        fmul dword ptr [ecx + 01ch]
        fld dword ptr [eax - 0ch]
        fmul dword ptr [ecx + 010h]
        faddp st(1), st
        fld dword ptr [eax - 010h]
        fmul dword ptr [ecx + 04h]
        faddp st(1), st
        fstp dword ptr [ebx + eax - 0ch]
        fld dword ptr [eax - 08h]
        fmul dword ptr [ecx + 020h]
        fld dword ptr [eax - 0ch]
        fmul dword ptr [ecx + 014h]
        faddp st(1), st
        fld dword ptr [eax - 010h]
        fmul dword ptr [ecx + 08h]
        faddp st(1), st
        fstp dword ptr [edx - 04h]
        jne loc_10057f5f
        cmp esi, edi
        je loc_10057fbd
        mov ecx, 09h
        rep movsd
    loc_10057fbd:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 024h
        ret
    }
}
}
