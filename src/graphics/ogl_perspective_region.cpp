#include "ogl_perspective_region.h"
namespace nr::graphics {
// rend_ogl.dll 10004750..100047F1. Preserve original packets and x87 order.
__declspec(naked) void* __fastcall capture_ogl_perspective_matrix_10004750(void*, void*, void*) {
    __asm {
        sub esp, 0140h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        push ebx
        mov ebx, dword ptr [glGetFloatv]
        push esi
        push edi
        push eax
        push 0ba7h
        call ebx
        mov ecx, 010h
        lea esi, [esp + 0ch]
        lea edi, [esp + 0cch]
        rep movsd
        lea ecx, [esp + 0ch]
        push ecx
        push 0ba6h
        call ebx
        mov ecx, 010h
        lea esi, [esp + 0ch]
        lea edi, [esp + 04ch]
        lea edx, [esp + 0cch]
        rep movsd
        lea eax, [esp + 04ch]
        push edx
        lea ecx, [esp + 090h]
        push eax
        push ecx
        call multiply_ogl_perspective_matrices_100591c7
        add esp, 0ch
        lea edx, [esp + 08ch]
        lea ecx, [esp + 010ch]
        push edx
        call transfer_ogl_float_matrix_10058b60
        mov esi, dword ptr [esp + 0150h]
        lea eax, [esp + 010ch]
        push eax
        mov ecx, esi
        call transfer_ogl_word_matrix_10058d50
        mov ecx, esi
        call transpose_ogl_float_matrix_10058dc0
        pop edi
        pop esi
        pop ebx
        add esp, 0140h
        ret 04h
    }
}
// rend_ogl.dll 100048B0..1000491F. Preserve original packets and x87 order.
__declspec(naked) std::uint32_t __fastcall reset_ogl_perspective_clip_100048b0(void*) {
    __asm {
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [glMatrixMode]
        push 01701h
        mov byte ptr [esi + 0f6h], 00h
        call edi
        call dword ptr [glLoadIdentity]
        fld dword ptr [esi + 0c2h]
        sub esp, 030h
        fstp qword ptr [esp + 028h]
        fld dword ptr [esi + 0beh]
        fstp qword ptr [esp + 020h]
        fld dword ptr [esi + 0ceh]
        fchs
        fstp qword ptr [esp + 018h]
        fld dword ptr [esi + 0d2h]
        fchs
        fstp qword ptr [esp + 010h]
        fld dword ptr [esi + 0cah]
        fstp qword ptr [esp + 08h]
        fld dword ptr [esi + 0c6h]
        fstp qword ptr [esp]
        call dword ptr [glFrustum]
        push 01700h
        call edi
        pop edi
        pop esi
        ret
    }
}
// rend_ogl.dll 10004B00..10004D7B. Preserve original packets and x87 order.
__declspec(naked) std::uint32_t __fastcall intersect_ogl_perspective_rectangle_10004b00(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 01ch]
        sub esp, 014h
        push ebx
        mov ebx, dword ptr [esp + 01ch]
        push ebp
        push esi
        push edi
        cmp ebx, eax
        mov edi, ecx
        jge loc_10004d70
        mov edx, dword ptr [esp + 02ch]
        mov eax, dword ptr [esp + 044h]
        cmp edx, eax
        jge loc_10004d70
        mov ecx, dword ptr [esp + 030h]
        mov ebp, dword ptr [esp + 038h]
        lea eax, [ebx + ecx]
        cmp eax, ebp
        mov dword ptr [esp + 028h], eax
        jle loc_10004d70
        mov eax, dword ptr [esp + 034h]
        mov esi, dword ptr [esp + 03ch]
        add edx, eax
        cmp edx, esi
        mov dword ptr [esp + 038h], edx
        jle loc_10004d70
        cmp ecx, 01h
        jl loc_10004d70
        cmp eax, 01h
        jl loc_10004d70
        mov edx, dword ptr [edi - 04h]
        lea esi, [edi - 04h]
        push eax
        mov eax, dword ptr [esp + 030h]
        push ecx
        push eax
        push ebx
        mov ecx, esi
        call dword ptr [edx + 018h]
        cmp ebx, ebp
        jl loc_10004ba7
        mov ecx, dword ptr [esp + 03ch]
        mov eax, dword ptr [esp + 02ch]
        cmp eax, ecx
        jl loc_10004ba7
        mov edx, dword ptr [esp + 040h]
        mov eax, dword ptr [esp + 028h]
        cmp eax, edx
        jge loc_10004ba7
        mov eax, dword ptr [esp + 044h]
        mov ecx, dword ptr [esp + 038h]
        cmp ecx, eax
        jl loc_10004d61
    loc_10004ba7:
        mov ecx, dword ptr [esi + 018h]
        mov edx, dword ptr [esi + 010h]
        fld dword ptr [ogl_upload_one_100653d0]
        sub ecx, edx
        inc ecx
        je loc_10004be7
        mov edx, dword ptr [esi + 01ch]
        mov ecx, dword ptr [esi + 014h]
        sub edx, ecx
        inc edx
        je loc_10004be7
        mov eax, dword ptr [esi + 018h]
        mov edx, dword ptr [esi + 010h]
        mov ecx, dword ptr [esi + 01ch]
        sub eax, edx
        mov edx, dword ptr [esi + 014h]
        inc eax
        fstp st(0)
        mov dword ptr [esp + 01ch], eax
        sub ecx, edx
        fild dword ptr [esp + 01ch]
        inc ecx
        mov dword ptr [esp + 01ch], ecx
        fidiv dword ptr [esp + 01ch]
    loc_10004be7:
        mov edx, dword ptr [esi + 0deh]
        mov eax, dword ptr [esi + 0dah]
        mov ecx, dword ptr [esi + 0f6h]
        push edx
        mov edx, dword ptr [esi + 0f2h]
        push eax
        fmul dword ptr [esi + 0eeh]
        mov eax, dword ptr [esi + 0eah]
        push ecx
        push edx
        push ecx
        lea ecx, [esi + 0c2h]
        fstp dword ptr [esp]
        push eax
        call set_ogl_perspective_frustum_100043c0
        mov edx, dword ptr [esp + 030h]
        mov ecx, dword ptr [esp + 02ch]
        mov byte ptr [esi + 0c1h], 01h
        mov eax, dword ptr [edi + 0c6h]
        fld dword ptr [edi + 0d2h]
        mov dword ptr [esp + 010h], eax
        mov eax, dword ptr [edi + 0cah]
        mov dword ptr [esp + 014h], eax
        mov eax, dword ptr [edi + 0ceh]
        mov dword ptr [esp + 02ch], edx
        mov edx, dword ptr [esp + 034h]
        cmp ebx, ebp
        mov dword ptr [esp + 01ch], ebx
        mov dword ptr [esp + 020h], ecx
        mov dword ptr [esp + 018h], eax
        jge loc_10004c90
        mov dword ptr [esp + 01ch], ebp
        sub ebp, ebx
        mov dword ptr [esp + 010h], ebp
        fild dword ptr [esp + 010h]
        fidiv dword ptr [esp + 030h]
        fld dword ptr [edi + 0cah]
        fsub dword ptr [edi + 0c6h]
        fmulp st(1), st
        fadd dword ptr [edi + 0c6h]
        fstp dword ptr [esp + 010h]
    loc_10004c90:
        mov eax, dword ptr [esp + 040h]
        mov ebp, dword ptr [esp + 028h]
        cmp ebp, eax
        jle loc_10004cc2
        sub eax, ebx
        mov dword ptr [esp + 02ch], eax
        fild dword ptr [esp + 02ch]
        fidiv dword ptr [esp + 030h]
        fld dword ptr [edi + 0cah]
        fsub dword ptr [edi + 0c6h]
        fmulp st(1), st
        fadd dword ptr [edi + 0c6h]
        fstp dword ptr [esp + 014h]
    loc_10004cc2:
        mov eax, dword ptr [esp + 03ch]
        cmp ecx, eax
        jge loc_10004cf4
        mov ebx, eax
        sub eax, ecx
        mov dword ptr [esp + 030h], eax
        fild dword ptr [esp + 030h]
        fidiv dword ptr [esp + 034h]
        fld dword ptr [edi + 0d2h]
        fsub dword ptr [edi + 0ceh]
        fmulp st(1), st
        fadd dword ptr [edi + 0ceh]
        fstp dword ptr [esp + 018h]
        jmp loc_10004cf8
    loc_10004cf4:
        mov ebx, dword ptr [esp + 020h]
    loc_10004cf8:
        mov eax, dword ptr [esp + 044h]
        mov ebp, dword ptr [esp + 038h]
        cmp ebp, eax
        jle loc_10004d2a
        sub eax, ecx
        mov edx, eax
        fstp st(0)
        mov dword ptr [esp + 030h], edx
        fild dword ptr [esp + 030h]
        fidiv dword ptr [esp + 034h]
        fld dword ptr [edi + 0d2h]
        fsub dword ptr [edi + 0ceh]
        fmulp st(1), st
        fadd dword ptr [edi + 0ceh]
    loc_10004d2a:
        mov ecx, dword ptr [esp + 010h]
        mov eax, dword ptr [esp + 014h]
        mov dword ptr [edi + 0c6h], ecx
        mov ecx, dword ptr [esp + 018h]
        fstp dword ptr [edi + 0d2h]
        mov dword ptr [edi + 0ceh], ecx
        mov ecx, dword ptr [esp + 02ch]
        push edx
        mov edx, dword ptr [esp + 020h]
        mov dword ptr [edi + 0cah], eax
        mov eax, dword ptr [esi]
        push ecx
        push ebx
        push edx
        mov ecx, esi
        call dword ptr [eax + 018h]
    loc_10004d61:
        pop edi
        pop esi
        pop ebp
        mov eax, 01h
        pop ebx
        add esp, 014h
        ret 020h
    loc_10004d70:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 014h
        ret 020h
    }
}
}
