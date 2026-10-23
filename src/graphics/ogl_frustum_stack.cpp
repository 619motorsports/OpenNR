#include "ogl_frustum_stack.h"
namespace nr::graphics {
// rend_ogl.dll 1004C020..1004C06E. Preserve public words, pending packets, and x87 order.
__declspec(naked) std::uint32_t __fastcall push_ogl_frustum_frame_1004c020(void*, void*, const void*, const void*) {
    __asm {
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 08h]
        mov edx, dword ptr [esp + 0ch]
        inc word ptr [esi + 01868h]
        mov ax, word ptr [esi + 01868h]
        movsx eax, ax
        push ecx
        mov ecx, dword ptr [esi + 01804h]
        push edx
        lea edx, [eax + 2*eax]
        shl edx, 06h
        push ecx
        lea ecx, [edx + esi + 04h]
        call transform_ogl_frustum_frame_1004c170
        movsx eax, word ptr [esi + 01868h]
        lea eax, [eax + 2*eax]
        shl eax, 06h
        lea ecx, [eax + esi + 04h]
        mov dword ptr [esi + 01804h], ecx
        pop esi
        ret 08h
    }
}
// rend_ogl.dll 1004C170..1004C2CA. Preserve public words, pending packets, and x87 order.
__declspec(naked) std::uint32_t __fastcall transform_ogl_frustum_frame_1004c170(void*, void*, const void*, const void*, const void*) {
    __asm {
        sub esp, 010h
        push ebx
        push ebp
        mov ebp, dword ptr [esp + 020h]
        push esi
        push edi
        mov edi, dword ptr [esp + 024h]
        mov esi, ecx
        push ebp
        push edi
        push esi
        call multiply_ogl_matrices3_10057f30
        mov eax, dword ptr [esp + 038h]
        lea ecx, [esp + 020h]
        push eax
        push edi
        push ecx
        call transform_ogl_vector_10058100
        lea edx, [edi + 024h]
        lea eax, [esp + 02ch]
        lea ecx, [esi + 024h]
        add esp, 018h
        mov dword ptr [esp + 028h], edx
        mov dword ptr [esp + 024h], eax
        mov dword ptr [esp + 010h], ecx
        mov eax, dword ptr [esp + 010h]
        mov ebx, dword ptr [esp + 024h]
        mov ecx, dword ptr [esp + 028h]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 04h]
        fadd dword ptr [ecx + 04h]
        fld dword ptr [ebx + 08h]
        fadd dword ptr [ecx + 08h]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 04h]
        fstp dword ptr [eax + 08h]
        lea ebx, [edi + 030h]
        push ebp
        lea edx, [esi + 030h]
        push ebx
        push edx
        call multiply_ogl_matrices3_10057f30
        mov eax, dword ptr [esp + 038h]
        lea ecx, [esp + 020h]
        push eax
        push ebx
        push ecx
        call transform_ogl_vector_10058100
        add edi, 054h
        lea edx, [esp + 02ch]
        lea eax, [esi + 054h]
        add esp, 018h
        mov dword ptr [esp + 02ch], edi
        mov dword ptr [esp + 028h], edx
        mov dword ptr [esp + 024h], eax
        mov eax, dword ptr [esp + 024h]
        mov ebx, dword ptr [esp + 028h]
        mov ecx, dword ptr [esp + 02ch]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 04h]
        fadd dword ptr [ecx + 04h]
        fld dword ptr [ebx + 08h]
        fadd dword ptr [ecx + 08h]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 04h]
        fstp dword ptr [eax + 08h]
        mov ecx, dword ptr [ogl_frustum_plane_manager_1017a914]
        push esi
        add ecx, 01848h
        push ecx
        lea ecx, [esi + 060h]
        call transform_ogl_frustum_plane_1004c130
        mov edx, dword ptr [ogl_frustum_plane_manager_1017a914]
        push esi
        add edx, 01858h
        lea ecx, [esi + 070h]
        push edx
        call transform_ogl_frustum_plane_1004c130
        mov eax, dword ptr [ogl_frustum_plane_manager_1017a914]
        push esi
        add eax, 01818h
        lea ecx, [esi + 080h]
        push eax
        call transform_ogl_frustum_plane_1004c130
        mov ecx, dword ptr [ogl_frustum_plane_manager_1017a914]
        push esi
        add ecx, 01808h
        push ecx
        lea ecx, [esi + 090h]
        call transform_ogl_frustum_plane_1004c130
        mov edx, dword ptr [ogl_frustum_plane_manager_1017a914]
        push esi
        add edx, 01828h
        lea ecx, [esi + 0a0h]
        push edx
        call transform_ogl_frustum_plane_1004c130
        mov eax, dword ptr [ogl_frustum_plane_manager_1017a914]
        push esi
        add eax, 01838h
        lea ecx, [esi + 0b0h]
        push eax
        call transform_ogl_frustum_plane_1004c130
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 010h
        ret 0ch
    }
}
}
