#include "ogl_perspective_apply.h"
namespace nr::graphics {
// rend_ogl.dll 10004430..1000474A. Native x87 order and exposed frame are retained.
__declspec(naked) std::uint32_t __fastcall apply_ogl_perspective_10004430(void*) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -08h
        sub esp, 0148h
        push ebx
        mov ebx, ecx
        push ebp
        push esi
        mov al, byte ptr [ebx + 0bdh]
        push edi
        test al, al
        jne loc_100044cb
        mov eax, dword ptr [ebx + 014h]
        mov edx, dword ptr [ebx + 0ch]
        fld dword ptr [ogl_upload_one_100653d0]
        sub eax, edx
        inc eax
        je loc_1000448c
        mov ecx, dword ptr [ebx + 018h]
        mov edx, dword ptr [ebx + 010h]
        sub ecx, edx
        inc ecx
        je loc_1000448c
        mov edx, dword ptr [ebx + 014h]
        mov edi, dword ptr [ebx + 0ch]
        mov eax, dword ptr [ebx + 018h]
        sub edx, edi
        inc edx
        mov dword ptr [esp + 014h], edx
        mov edx, dword ptr [ebx + 010h]
        fstp st(0)
        fild dword ptr [esp + 014h]
        sub eax, edx
        inc eax
        mov dword ptr [esp + 014h], eax
        fidiv dword ptr [esp + 014h]
    loc_1000448c:
        mov ecx, dword ptr [ebx + 0dah]
        mov edx, dword ptr [ebx + 0d6h]
        mov eax, dword ptr [ebx + 0f2h]
        push ecx
        mov ecx, dword ptr [ebx + 0eeh]
        push edx
        fmul dword ptr [ebx + 0eah]
        mov edx, dword ptr [ebx + 0e6h]
        push eax
        push ecx
        push ecx
        lea ecx, [ebx + 0beh]
        fstp dword ptr [esp]
        push edx
        call set_ogl_perspective_frustum_100043c0
        mov byte ptr [ebx + 0bdh], 01h
    loc_100044cb:
        lea esi, [ebx - 04h]
        push 00h
        mov ecx, esi
        call get_ogl_perspective_zoom_10004da0
        fstp dword ptr [ebx + 0deh]
        push 01h
        mov ecx, esi
        call get_ogl_perspective_zoom_10004da0
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        fstp dword ptr [ebx + 0e2h]
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0210h]
        mov ecx, dword ptr [ebx + 018h]
        mov edi, dword ptr [ebx + 010h]
        mov edx, dword ptr [ebx + 014h]
        mov ebp, dword ptr [ebx + 0ch]
        sub ecx, edi
        add eax, 014h
        sub edx, ebp
        inc ecx
        mov eax, dword ptr [eax + 0ch]
        inc edx
        push ecx
        push edx
        mov edx, dword ptr [ebx + 018h]
        mov ecx, ebp
        sub eax, edx
        push eax
        push ecx
        call dword ptr [glViewport]
        mov ebp, dword ptr [glMatrixMode]
        push 01701h
        call ebp
        call dword ptr [glLoadIdentity]
        fld dword ptr [ebx + 0c2h]
        sub esp, 030h
        fstp qword ptr [esp + 028h]
        fld dword ptr [ebx + 0beh]
        fstp qword ptr [esp + 020h]
        fld dword ptr [ebx + 0ceh]
        fchs 
        fstp qword ptr [esp + 018h]
        fld dword ptr [ebx + 0d2h]
        fchs 
        fstp qword ptr [esp + 010h]
        fld dword ptr [ebx + 0cah]
        fstp qword ptr [esp + 08h]
        fld dword ptr [ebx + 0c6h]
        fstp qword ptr [esp]
        call dword ptr [glFrustum]
        push 03ff00000h
        push 00h
        push 00h
        push 00h
        call dword ptr [glDepthRange]
        lea edx, [esp + 018h]
        push edx
        push 0ba7h
        call dword ptr [glGetFloatv]
        mov ecx, 010h
        lea esi, [esp + 018h]
        lea edi, [esp + 058h]
        push 01700h
        rep movsd 
        call ebp
        call dword ptr [glLoadIdentity]
        mov al, byte ptr [ebx + 01ch]
        test al, al
        je loc_100045de
        push 03f800000h
        push 03f800000h
        push 0bf800000h
        call dword ptr [glScalef]
        push 0900h
        jmp loc_100045e3
    loc_100045de:
        push 0901h
    loc_100045e3:
        call dword ptr [glFrontFace]
        mov esi, dword ptr [glRotatef]
        push 00h
        push 03f800000h
        push 00h
        push 042b40000h
        call esi
        push 00h
        push 00h
        push 03f800000h
        push 043870000h
        call esi
        mov eax, dword ptr [ebx + 029h]
        sub eax, 00h
        je loc_10004659
        dec eax
        jne loc_1000467c
        fld dword ptr [ebx + 099h]
        push 00h
        push 00h
        push 03f800000h
        push ecx
        fchs 
        fstp dword ptr [esp]
        call esi
        fld dword ptr [ebx + 095h]
        push 00h
        push 03f800000h
        push 00h
        push ecx
        fchs 
        fstp dword ptr [esp]
        call esi
        fld dword ptr [ebx + 091h]
        push 03f800000h
        push 00h
        push 00h
        jmp loc_10004674
    loc_10004659:
        mov eax, dword ptr [ebx + 0a9h]
        mov ecx, dword ptr [ebx + 0a5h]
        mov edx, dword ptr [ebx + 0a1h]
        push eax
        fld dword ptr [ebx + 09dh]
        push ecx
        push edx
    loc_10004674:
        push ecx
        fchs 
        fstp dword ptr [esp]
        call esi
    loc_1000467c:
        fld dword ptr [ebx + 025h]
        sub esp, 0ch
        fchs 
        fstp dword ptr [esp + 08h]
        fld dword ptr [ebx + 021h]
        fchs 
        fstp dword ptr [esp + 04h]
        fld dword ptr [ebx + 01dh]
        fchs 
        fstp dword ptr [esp]
        call dword ptr [glTranslatef]
        lea eax, [esp + 018h]
        push eax
        push 0ba6h
        call dword ptr [glGetFloatv]
        mov ecx, 010h
        lea esi, [esp + 018h]
        lea edi, [esp + 0d8h]
        lea edx, [esp + 0d8h]
        rep movsd 
        lea ecx, [esp + 058h]
        lea eax, [esp + 098h]
        push ecx
        push edx
        push eax
        call multiply_ogl_perspective_matrices_100591c7
        add esp, 0ch
        lea ecx, [esp + 098h]
        push ecx
        lea ecx, [esp + 011ch]
        call transfer_ogl_float_matrix_10058b60
        lea esi, [ebx + 051h]
        lea edx, [esp + 0118h]
        push edx
        mov ecx, esi
        call transfer_ogl_word_matrix_10058d50
        mov ecx, esi
        call transpose_ogl_float_matrix_10058dc0
        mov al, byte ptr [ebx + 0f6h]
        test al, al
        je loc_1000472a
        mov ecx, dword ptr [ebx + 0fbh]
        mov edx, dword ptr [ebx + 0f7h]
        mov eax, dword ptr [ebx]
        push ecx
        push edx
        mov ecx, ebx
        call dword ptr [eax + 044h]
    loc_1000472a:
        push 01h
        push 0e4h
        push offset ogl_perspective_apply_path_1006a360
        call consume_ogl_error_100143b3
        add esp, 0ch
        neg al
        sbb eax, eax
        pop edi
        inc eax
        pop esi
        pop ebp
        pop ebx
        mov esp, ebp
        pop ebp
        ret 
    }
}
// rend_ogl.dll 10004800..100048A3. Original two public clip words are read after all GL calls.
__declspec(naked) std::uint32_t __fastcall set_ogl_perspective_clip_10004800(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [glMatrixMode]
        push 01701h
        mov esi, ecx
        call edi
        call dword ptr [glLoadIdentity]
        fld dword ptr [ogl_upload_one_100653d0]
        fdiv dword ptr [esi + 0beh]
        sub esp, 030h
        fld dword ptr [esp + 040h]
        fstp qword ptr [esp + 028h]
        fld dword ptr [esp + 03ch]
        fstp qword ptr [esp + 020h]
        fld st(0)
        fmul dword ptr [esi + 0ceh]
        fmul dword ptr [esp + 03ch]
        fchs 
        fstp qword ptr [esp + 018h]
        fld st(0)
        fmul dword ptr [esi + 0d2h]
        fmul dword ptr [esp + 03ch]
        fchs 
        fstp qword ptr [esp + 010h]
        fld st(0)
        fmul dword ptr [esi + 0cah]
        fmul dword ptr [esp + 03ch]
        fstp qword ptr [esp + 08h]
        fmul dword ptr [esi + 0c6h]
        fmul dword ptr [esp + 03ch]
        fstp qword ptr [esp]
        call dword ptr [glFrustum]
        push 01700h
        call edi
        mov eax, dword ptr [esp + 0ch]
        mov ecx, dword ptr [esp + 010h]
        mov byte ptr [esi + 0f6h], 01h
        mov dword ptr [esi + 0f7h], eax
        mov dword ptr [esi + 0fbh], ecx
        pop edi
        pop esi
        ret 08h
    }
}
}
