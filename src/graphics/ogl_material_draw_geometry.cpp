#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// 10043200..10043370. Preserve native x87 and callback homes.
__declspec(naked) void __fastcall prepare_ogl_material_coefficients_10043200(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 030h
        fld dword ptr [ecx + 04h]
        push ebx
        lea eax, [ecx + 0a4h]
        fst dword ptr [ecx + 054h]
        fld dword ptr [ecx + 08h]
        lea edx, [ecx + 01e8h]
        push esi
        fst dword ptr [ecx + 058h]
        fld dword ptr [ecx + 0ch]
        push edi
        mov edi, dword ptr [edx]
        fst dword ptr [ecx + 05ch]
        fld dword ptr [ecx + 018h]
        mov esi, eax
        fst dword ptr [esp + 018h]
        fstp dword ptr [ecx + 068h]
        fld dword ptr [ecx + 01ch]
        mov dword ptr [esi], edi
        mov edi, dword ptr [edx + 04h]
        fst dword ptr [esp + 014h]
        fstp dword ptr [ecx + 06ch]
        fld dword ptr [ecx + 020h]
        mov dword ptr [esi + 04h], edi
        mov edi, dword ptr [edx + 08h]
        fst dword ptr [esp + 010h]
        fstp dword ptr [ecx + 070h]
        fld dword ptr [ecx + 02ch]
        mov edx, dword ptr [edx + 0ch]
        mov dword ptr [esi + 08h], edi
        fst dword ptr [esp + 028h]
        fstp dword ptr [ecx + 07ch]
        fld dword ptr [ecx + 030h]
        mov dword ptr [esi + 0ch], edx
        lea edx, [ecx + 0b4h]
        fst dword ptr [esp + 024h]
        fstp dword ptr [ecx + 080h]
        fld dword ptr [ecx + 034h]
        lea esi, [ecx + 0218h]
        mov edi, edx
        fst dword ptr [esp + 020h]
        fstp dword ptr [ecx + 084h]
        fld dword ptr [ecx + 040h]
        mov ebx, dword ptr [esi]
        fst dword ptr [esp + 038h]
        fstp dword ptr [ecx + 090h]
        fld dword ptr [ecx + 044h]
        mov dword ptr [edi], ebx
        mov ebx, dword ptr [esi + 04h]
        fst dword ptr [esp + 034h]
        fstp dword ptr [ecx + 094h]
        fld dword ptr [ecx + 048h]
        mov dword ptr [edi + 04h], ebx
        mov ebx, dword ptr [esi + 08h]
        fst dword ptr [esp + 030h]
        fstp dword ptr [ecx + 098h]
        fld dword ptr [eax]
        fst dword ptr [ecx + 064h]
        fld dword ptr [ecx + 0a8h]
        fst dword ptr [esp + 0ch]
        fstp dword ptr [ecx + 078h]
        fld dword ptr [ecx + 0ach]
        mov esi, dword ptr [esi + 0ch]
        mov dword ptr [edi + 08h], ebx
        fst dword ptr [esp + 01ch]
        fstp dword ptr [ecx + 08ch]
        fld dword ptr [ecx + 0b0h]
        fst dword ptr [esp + 02ch]
        fstp dword ptr [ecx + 0a0h]
        mov dword ptr [edi + 0ch], esi
        fld dword ptr [edx]
        fxch st(1)
        fadd st(0), st(2)
        fadd st(0), st(3)
        fadd st(0), st(4)
        fsubp st(1), st(0)
        fstp dword ptr [ecx + 060h]
        pop edi
        pop esi
        fstp st(0)
        fstp st(0)
        fstp st(0)
        fld dword ptr [ecx + 0b8h]
        fld dword ptr [esp + 04h]
        fadd dword ptr [esp + 08h]
        pop ebx
        fadd dword ptr [esp + 08h]
        fadd dword ptr [esp + 0ch]
        fsubp st(1), st(0)
        fstp dword ptr [ecx + 074h]
        fld dword ptr [ecx + 0bch]
        fld dword ptr [esp + 010h]
        fadd dword ptr [esp + 014h]
        fadd dword ptr [esp + 018h]
        fadd dword ptr [esp + 01ch]
        fsubp st(1), st(0)
        fstp dword ptr [ecx + 088h]
        fld dword ptr [ecx + 0c0h]
        fld dword ptr [esp + 020h]
        fadd dword ptr [esp + 024h]
        fadd dword ptr [esp + 028h]
        fadd dword ptr [esp + 02ch]
        fsubp st(1), st(0)
        fstp dword ptr [ecx + 09ch]
        add esp, 030h
        ret 08h
    }
}
// 10046390..10046971. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl submit_ogl_material_chain_10046390(void*, std::uint32_t) {
    __asm {
        sub esp, 024h
        push ebx
        mov ebx, dword ptr [esp + 02ch]
        test ebx, ebx
        je loc_1004696c
        mov eax, dword ptr [esp + 030h]
        push ebp
        push esi
        push edi
        lea esi, [8*eax]
        sub esi, eax
        shl esi, 02h
        mov dword ptr [esp + 030h], esi
    loc_100463b7:
        mov eax, dword ptr [ebx + 04h]
        mov ecx, dword ptr [ebx + 010h]
        mov dword ptr [esp + 018h], eax
        xor eax, eax
        mov ax, word ptr [ebx + 0dh]
        inc ecx
        imul eax, ecx
        mov edx, dword ptr [ebx + 014h]
        mov ebp, dword ptr [ebx + 08h]
        mov dword ptr [esp + 014h], ecx
        lea ecx, [eax + 2*eax]
        mov al, byte ptr [ebx + 0ch]
        test al, al
        lea edi, [edx + 8*ecx]
        jne loc_100463f0
        mov al, byte ptr [ogl_material_draw_view_10072414]
        mov byte ptr [esp + 013h], 00h
        test al, al
        jne loc_100463f5
    loc_100463f0:
        mov byte ptr [esp + 013h], 01h
    loc_100463f5:
        mov ecx, dword ptr [ebx]
        mov dword ptr [esp + 028h], ecx
        mov edx, dword ptr [ecx + 05ch]
        cmp dword ptr [edx + esi + 024h], 02h
        lea eax, [edx + esi + 024h]
        mov dword ptr [esp + 020h], eax
        jne loc_1004641a
        mov al, byte ptr [ogl_texture_filter_state_10079ee0 + 019h]
        test al, al
        je loc_1004695a
    loc_1004641a:
        mov eax, dword ptr [ogl_material_draw_view_10071aa0]
        mov esi, dword ptr [ogl_configuration_masks_1016d960 + 08h]
        cmp esi, dword ptr [edx + 4*eax + 08h]
        je loc_10046474
        xor esi, esi
        test eax, eax
        jl loc_10046467
        mov dword ptr [esp + 01ch], 08h
    loc_10046439:
        mov ecx, dword ptr [ecx + 05ch]
        mov edx, dword ptr [esp + 01ch]
        cmp esi, eax
        mov ecx, dword ptr [edx + ecx]
        setne al
        mov edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0ch]
        mov edx, dword ptr [esp + 01ch]
        mov eax, dword ptr [ogl_material_draw_view_10071aa0]
        mov ecx, dword ptr [esp + 028h]
        inc esi
        add edx, 04h
        cmp esi, eax
        mov dword ptr [esp + 01ch], edx
        jle loc_10046439
    loc_10046467:
        mov ecx, dword ptr [ecx + 05ch]
        mov edx, dword ptr [ecx + 4*eax + 08h]
        mov dword ptr [ogl_configuration_masks_1016d960 + 08h], edx
    loc_10046474:
        mov eax, dword ptr [esp + 014h]
        cmp eax, 02h
        mov eax, dword ptr [ogl_material_draw_view_1017a748]
        jne loc_1004668e
        cmp ebp, eax
        je loc_100464a6
        mov eax, dword ptr [ebp]
        push offset ogl_material_draw_view_1017a4c8
        push offset ogl_material_draw_view_1016fcc0
        mov ecx, ebp
        mov dword ptr [ogl_material_draw_view_10072408], 020h
        call dword ptr [eax + 08h]
    loc_100464a6:
        mov al, byte ptr [esp + 013h]
        test al, al
        je loc_100464b9
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        lea esi, [ecx - 01h]
        jmp loc_100464c2
    loc_100464b9:
        mov edx, dword ptr [ogl_material_draw_view_10072408]
        lea esi, [edx + 01h]
    loc_100464c2:
        mov ecx, dword ptr [esp + 018h]
        lea eax, [4*esi + ogl_material_draw_view_1017a448]
        push eax
        mov eax, esi
        mov edx, dword ptr [ecx]
        shl eax, 04h
        add eax, offset ogl_material_draw_view_1016fac0
        push eax
        call dword ptr [edx + 08h]
        mov eax, dword ptr [esp + 03ch]
        test eax, eax
        jne loc_10046507
        mov al, byte ptr [ebx + 0fh]
        test al, al
        je loc_10046507
        mov edx, dword ptr [ebp]
        push 01h
        push edi
        mov ecx, ebp
        call dword ptr [edx + 01ch]
        mov ecx, dword ptr [esp + 018h]
        lea edx, [edi + 018h]
        push 01h
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 020h]
    loc_10046507:
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        mov edx, dword ptr [edi]
        lea eax, [ecx + 2*ecx]
        shl eax, 02h
        mov dword ptr [eax + ogl_material_draw_view_101738e0], edx
        mov edx, dword ptr [edi + 04h]
        mov dword ptr [eax + ogl_material_draw_view_101738e4], edx
        mov edx, dword ptr [edi + 08h]
        mov dword ptr [eax + ogl_material_draw_view_101738e8], edx
        mov edx, dword ptr [edi + 0ch]
        mov dword ptr [eax + ogl_material_draw_view_101738f8], edx
        mov edx, dword ptr [edi + 010h]
        mov dword ptr [eax + ogl_material_draw_view_101738fc], edx
        mov edx, dword ptr [edi + 014h]
        mov dword ptr [eax + ogl_material_draw_view_10173900], edx
        mov edx, dword ptr [edi + 018h]
        lea eax, [esi + 2*esi]
        shl eax, 02h
        mov dword ptr [eax + ogl_material_draw_view_101738e0], edx
        mov edx, dword ptr [edi + 01ch]
        mov dword ptr [eax + ogl_material_draw_view_101738e4], edx
        mov edx, dword ptr [edi + 020h]
        mov dword ptr [eax + ogl_material_draw_view_101738e8], edx
        mov edx, dword ptr [edi + 024h]
        mov dword ptr [eax + ogl_material_draw_view_101738f8], edx
        mov edx, dword ptr [edi + 028h]
        mov dword ptr [eax + ogl_material_draw_view_101738fc], edx
        mov edx, dword ptr [edi + 02ch]
        mov dword ptr [eax + ogl_material_draw_view_10173900], edx
        mov eax, dword ptr [esp + 020h]
        mov edx, dword ptr [eax + 04h]
        test edx, edx
        jle loc_100468cb
        mov edx, dword ptr [eax + 0ch]
        mov edi, dword ptr [esp + 018h]
        mov eax, edx
        add edx, 07h
        shl eax, 05h
        shl edx, 05h
        fld dword ptr [eax + ebp + 0c4h]
        fld dword ptr [eax + ebp + 0c8h]
        fld dword ptr [eax + ebp + 0cch]
        fstp dword ptr [esp + 01ch]
        fld dword ptr [eax + ebp + 0d0h]
        fstp dword ptr [esp + 038h]
        fld st(0)
        fmul dword ptr [4*ecx + ogl_material_draw_view_1017a448]
        fadd st(0), st(2)
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e48]
        fld dword ptr [esp + 038h]
        fmul dword ptr [4*ecx + ogl_material_draw_view_1017a448]
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e4c]
        fmul dword ptr [4*ecx + ogl_material_draw_view_1017a450]
        fadd st(0), st(1)
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e58]
        fstp st(0)
        fld dword ptr [esp + 038h]
        fmul dword ptr [4*ecx + ogl_material_draw_view_1017a450]
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [8*ecx + ogl_material_draw_view_10179e5c]
        fld dword ptr [eax + edi + 0d4h]
        fld dword ptr [eax + edi + 0d8h]
        fld dword ptr [eax + edi + 0dch]
        fstp dword ptr [esp + 01ch]
        fld dword ptr [edx + edi]
        fstp dword ptr [esp + 038h]
        fld st(0)
        fmul dword ptr [4*esi + ogl_material_draw_view_1017a448]
        fadd st(0), st(2)
        fstp dword ptr [8*esi + ogl_material_draw_view_10179e48]
        fld dword ptr [esp + 038h]
        fmul dword ptr [4*esi + ogl_material_draw_view_1017a448]
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [8*esi + ogl_material_draw_view_10179e4c]
        fmul dword ptr [4*esi + ogl_material_draw_view_1017a450]
        fadd st(0), st(1)
        fstp dword ptr [8*esi + ogl_material_draw_view_10179e58]
        fstp st(0)
        fld dword ptr [esp + 038h]
        fmul dword ptr [4*esi + ogl_material_draw_view_1017a450]
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [8*esi + ogl_material_draw_view_10179e5c]
        jmp loc_100468cb
    loc_1004668e:
        cmp ebp, eax
        je loc_100466b5
        mov ecx, dword ptr [ebx + 018h]
        mov edx, dword ptr [ebx + 010h]
        mov eax, dword ptr [ebp]
        push offset ogl_material_draw_view_1017a4c8
        push offset ogl_material_draw_view_1016fcc0
        push ecx
        push edx
        mov ecx, ebp
        mov dword ptr [ogl_material_draw_view_10072408], 020h
        call dword ptr [eax]
    loc_100466b5:
        mov al, byte ptr [esp + 013h]
        test al, al
        je loc_100466c7
        mov eax, dword ptr [ogl_material_draw_view_10072408]
        lea esi, [eax - 01h]
        jmp loc_100466d0
    loc_100466c7:
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        lea esi, [ecx + 01h]
    loc_100466d0:
        mov eax, dword ptr [esp + 03ch]
        test eax, eax
        jne loc_10046733
        mov al, byte ptr [ebx + 0fh]
        test al, al
        je loc_10046733
        mov eax, dword ptr [ebx + 010h]
        mov edx, dword ptr [ebp]
        push eax
        push edi
        mov ecx, ebp
        call dword ptr [edx + 01ch]
        mov eax, dword ptr [esp + 014h]
        mov edx, dword ptr [esp + 018h]
        mov edx, dword ptr [edx]
        lea ecx, [eax + 2*eax]
        lea eax, [edi + 4*ecx]
        mov ecx, dword ptr [ebx + 010h]
        push ecx
        mov ecx, dword ptr [esp + 01ch]
        push eax
        mov dword ptr [esp + 030h], eax
        call dword ptr [edx + 020h]
        mov eax, dword ptr [ebx + 018h]
        mov ecx, dword ptr [ebx + 010h]
        mov edx, dword ptr [ebp]
        push edi
        push eax
        push ecx
        mov ecx, ebp
        call dword ptr [edx + 0ch]
        mov eax, dword ptr [esp + 028h]
        mov ecx, dword ptr [esp + 018h]
        push eax
        mov eax, dword ptr [ebx + 018h]
        mov edx, dword ptr [ecx]
        push eax
        mov eax, dword ptr [ebx + 010h]
        push eax
        call dword ptr [edx + 010h]
    loc_10046733:
        mov ecx, dword ptr [esp + 014h]
        test ecx, ecx
        jle loc_100467a3
        lea ecx, [ecx + 2*ecx]
        lea edx, [esi + 2*esi]
        mov ebx, dword ptr [esp + 014h]
        lea eax, [edi + 08h]
        lea ecx, [edi + 4*ecx + 08h]
        lea edi, [4*edx + ogl_material_draw_view_101738e8]
        mov edx, dword ptr [ogl_material_draw_view_10072408]
        mov dword ptr [esp + 028h], ebx
        lea edx, [edx + 2*edx]
        lea edx, [4*edx + ogl_material_draw_view_101738e8]
    loc_10046767:
        mov ebx, dword ptr [eax - 08h]
        add eax, 0ch
        mov dword ptr [edx - 08h], ebx
        mov ebx, dword ptr [eax - 010h]
        mov dword ptr [edx - 04h], ebx
        mov ebx, dword ptr [eax - 0ch]
        mov dword ptr [edx], ebx
        mov ebx, dword ptr [ecx - 08h]
        mov dword ptr [edi - 08h], ebx
        mov ebx, dword ptr [ecx - 04h]
        mov dword ptr [edi - 04h], ebx
        mov ebx, dword ptr [ecx]
        mov dword ptr [edi], ebx
        mov ebx, dword ptr [esp + 028h]
        add ecx, 0ch
        add edx, 018h
        add edi, 018h
        dec ebx
        mov dword ptr [esp + 028h], ebx
        jne loc_10046767
        mov ebx, dword ptr [esp + 038h]
    loc_100467a3:
        lea eax, [4*esi + ogl_material_draw_view_1017a448]
        mov edi, dword ptr [esp + 018h]
        mov ecx, dword ptr [ebx + 018h]
        push eax
        mov edx, dword ptr [edi]
        mov eax, esi
        shl eax, 04h
        add eax, offset ogl_material_draw_view_1016fac0
        push eax
        mov eax, dword ptr [ebx + 010h]
        push ecx
        push eax
        mov ecx, edi
        call dword ptr [edx]
        mov dword ptr [esp + 014h], eax
        mov eax, dword ptr [esp + 020h]
        mov ecx, dword ptr [eax + 04h]
        test ecx, ecx
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        jle loc_100468cb
        mov edx, dword ptr [eax + 0ch]
        mov eax, edx
        mov dword ptr [esp + 02ch], edx
        shl eax, 05h
        fld dword ptr [eax + ebp + 0c4h]
        fstp dword ptr [esp + 01ch]
        fld dword ptr [eax + ebp + 0c8h]
        fstp dword ptr [esp + 038h]
        fld dword ptr [eax + ebp + 0cch]
        fstp dword ptr [esp + 028h]
        fld dword ptr [eax + ebp + 0d0h]
        mov ebp, dword ptr [esp + 014h]
        fstp dword ptr [esp + 024h]
        test ebp, ebp
        jle loc_1004685f
        mov edi, dword ptr [esp + 014h]
        lea ebp, [8*ecx + ogl_material_draw_view_10179e4c]
        lea edx, [4*ecx + ogl_material_draw_view_1017a448]
    loc_10046833:
        fld dword ptr [esp + 038h]
        fmul dword ptr [edx]
        add edx, 08h
        add ebp, 010h
        dec edi
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [ebp - 014h]
        fld dword ptr [esp + 024h]
        fmul dword ptr [edx - 08h]
        fadd dword ptr [esp + 028h]
        fstp dword ptr [ebp - 010h]
        jne loc_10046833
        mov edx, dword ptr [esp + 02ch]
        mov edi, dword ptr [esp + 018h]
    loc_1004685f:
        fld dword ptr [eax + edi + 0d4h]
        add edx, 07h
        fstp dword ptr [esp + 01ch]
        fld dword ptr [eax + edi + 0d8h]
        shl edx, 05h
        fstp dword ptr [esp + 038h]
        fld dword ptr [eax + edi + 0dch]
        mov eax, dword ptr [esp + 014h]
        fstp dword ptr [esp + 028h]
        fld dword ptr [edx + edi]
        test eax, eax
        fstp dword ptr [esp + 024h]
        jle loc_100468cb
        mov edi, dword ptr [esp + 014h]
        lea edx, [8*esi + ogl_material_draw_view_10179e4c]
        lea eax, [4*esi + ogl_material_draw_view_1017a448]
    loc_100468a7:
        fld dword ptr [esp + 038h]
        fmul dword ptr [eax]
        add eax, 08h
        add edx, 010h
        dec edi
        fadd dword ptr [esp + 01ch]
        fstp dword ptr [edx - 014h]
        fld dword ptr [esp + 024h]
        fmul dword ptr [eax - 08h]
        fadd dword ptr [esp + 028h]
        fstp dword ptr [edx - 010h]
        jne loc_100468a7
    loc_100468cb:
        mov edx, dword ptr [esp + 014h]
        mov al, byte ptr [esp + 013h]
        test al, al
        lea ebp, [edx + edx]
        mov edi, esi
        jne loc_100468de
        mov edi, ecx
    loc_100468de:
        mov eax, dword ptr [ebx + 030h]
        test eax, eax
        je loc_100468fd
        mov edx, dword ptr [esp + 020h]
        push 01h
        push edx
        push ecx
        push esi
        push eax
        call draw_ogl_material_polygon_100492c0
        mov ecx, dword ptr [ogl_material_draw_view_10072408]
        add esp, 014h
    loc_100468fd:
        mov eax, dword ptr [ebx + 034h]
        test eax, eax
        je loc_10046922
        mov edx, dword ptr [esp + 020h]
        push 00h
        push edx
        mov edx, dword ptr [esp + 01ch]
        lea ecx, [ecx + 2*edx - 02h]
        lea edx, [esi + 2*edx - 02h]
        push ecx
        push edx
        push eax
        call draw_ogl_material_polygon_100492c0
        add esp, 014h
    loc_10046922:
        cmp ebp, 02h
        jle loc_10046947
        push 05h
        call glBegin
        add ebp, edi
        cmp edi, ebp
        jge loc_10046941
    loc_10046935:
        push edi
        call glArrayElement
        inc edi
        cmp edi, ebp
        jl loc_10046935
    loc_10046941:
        call glEnd
    loc_10046947:
        mov eax, dword ptr [esp + 018h]
        mov dword ptr [ogl_material_draw_view_10072408], esi
        mov esi, dword ptr [esp + 030h]
        mov dword ptr [ogl_material_draw_view_1017a748], eax
    loc_1004695a:
        mov ebx, dword ptr [ebx + 01ch]
        test ebx, ebx
        mov dword ptr [esp + 038h], ebx
        jne loc_100463b7
        pop edi
        pop esi
        pop ebp
    loc_1004696c:
        pop ebx
        add esp, 024h
        ret
    }
}
// 100492C0..10049424. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl draw_ogl_material_polygon_100492c0(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        push ebx
        push ebp
        push esi
        mov esi, dword ptr [esp + 010h]
        push edi
        mov ebp, dword ptr [esi + 014h]
        mov eax, dword ptr [esi + 010h]
        mov eax, dword ptr [eax + 084h]
        mov ecx, dword ptr [ebp + 084h]
        cmp eax, ecx
        mov dword ptr [esp + 014h], eax
        je loc_1004930a
        mov ebx, dword ptr [ebp + 014h]
        test ebx, ebx
        jle loc_10049304
        mov edi, dword ptr [ebp + 018h]
    loc_100492ec:
        mov ecx, dword ptr [edi]
        push 01h
        push offset ogl_material_draw_view_1016fa80
        call prepare_ogl_material_coefficients_10043200
        add edi, 04h
        dec ebx
        jne loc_100492ec
        mov eax, dword ptr [esp + 014h]
    loc_10049304:
        mov dword ptr [ebp + 084h], eax
    loc_1004930a:
        mov eax, dword ptr [esp + 020h]
        push 06h
        mov ecx, dword ptr [eax + 04h]
        test ecx, ecx
        jle loc_100493ad
        mov ecx, dword ptr [eax + 0ch]
        mov ebp, dword ptr [esi + 4*ecx + 018h]
        call glBegin
        mov al, byte ptr [esp + 024h]
        test al, al
        je loc_1004936c
        mov edi, dword ptr [esi]
        dec edi
        js loc_100493a3
        lea ebx, [edi + 2*edi]
        lea ebp, [ebp + 8*edi]
        shl ebx, 02h
    loc_1004933f:
        push ebp
        call glTexCoord2fv
        mov edx, dword ptr [esi + 04h]
        mov eax, dword ptr [edx + 4*edi]
        push eax
        call glVertex4fv
        mov ecx, dword ptr [esi + 08h]
        add ecx, ebx
        push ecx
        call glNormal3fv
        dec edi
        sub ebp, 08h
        sub ebx, 0ch
        test edi, edi
        jge loc_1004933f
        jmp loc_100493a3
    loc_1004936c:
        mov eax, dword ptr [esi]
        xor edi, edi
        test eax, eax
        jle loc_100493a3
        xor ebx, ebx
    loc_10049376:
        push ebp
        call glTexCoord2fv
        mov edx, dword ptr [esi + 04h]
        mov eax, dword ptr [edx + 4*edi]
        push eax
        call glVertex4fv
        mov ecx, dword ptr [esi + 08h]
        add ecx, ebx
        push ecx
        call glNormal3fv
        mov eax, dword ptr [esi]
        inc edi
        add ebx, 0ch
        add ebp, 08h
        cmp edi, eax
        jl loc_10049376
    loc_100493a3:
        pop edi
        pop esi
        pop ebp
        pop ebx
        jmp glEnd
    loc_100493ad:
        call glBegin
        mov al, byte ptr [esp + 024h]
        test al, al
        je loc_100493eb
        mov edi, dword ptr [esi]
        dec edi
        js loc_1004941a
        mov ebp, glVertex4fv
        lea ebx, [edi + 2*edi]
        shl ebx, 02h
    loc_100493cc:
        mov edx, dword ptr [esi + 04h]
        mov eax, dword ptr [edx + 4*edi]
        push eax
        call ebp
        mov ecx, dword ptr [esi + 08h]
        add ecx, ebx
        push ecx
        call glNormal3fv
        dec edi
        sub ebx, 0ch
        test edi, edi
        jge loc_100493cc
        jmp loc_1004941a
    loc_100493eb:
        mov eax, dword ptr [esi]
        xor edi, edi
        test eax, eax
        jle loc_1004941a
        mov ebp, glVertex4fv
        xor ebx, ebx
    loc_100493fb:
        mov edx, dword ptr [esi + 04h]
        mov eax, dword ptr [edx + 4*edi]
        push eax
        call ebp
        mov ecx, dword ptr [esi + 08h]
        add ecx, ebx
        push ecx
        call glNormal3fv
        mov eax, dword ptr [esi]
        inc edi
        add ebx, 0ch
        cmp edi, eax
        jl loc_100493fb
    loc_1004941a:
        pop edi
        pop esi
        pop ebp
        pop ebx
        jmp glEnd
    }
}
// 10049430..1004981A. Preserve native x87 and callback homes.
__declspec(naked) void __cdecl draw_ogl_effect_material_polygon_10049430(void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 018h
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        // mov dword ptr [esp], 00h; keep the explicit zero ESP displacement.
        _emit 0c7h
        _emit 044h
        _emit 024h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        cmp eax, 06h
        mov dword ptr [esp + 04h], 01h
        jne loc_10049460
        mov eax, dword ptr [ogl_capabilities_10075d60 + 03fh]
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 043h]
        // mov dword ptr [esp], eax; keep the explicit zero ESP displacement.
        _emit 089h
        _emit 044h
        _emit 024h
        _emit 000h
        mov dword ptr [esp + 04h], ecx
    loc_10049460:
        push ebx
        push ebp
        push esi
        mov esi, dword ptr [esp + 028h]
        push edi
        mov ebp, dword ptr [esi + 014h]
        mov edx, dword ptr [esi + 010h]
        mov eax, dword ptr [edx + 084h]
        mov ecx, dword ptr [ebp + 084h]
        cmp eax, ecx
        mov dword ptr [esp + 02ch], eax
        je loc_100494aa
        mov ebx, dword ptr [ebp + 014h]
        test ebx, ebx
        jle loc_100494a4
        mov edi, dword ptr [ebp + 018h]
    loc_1004948c:
        mov ecx, dword ptr [edi]
        push 01h
        push offset ogl_material_draw_view_1016fa80
        call prepare_ogl_material_coefficients_10043200
        add edi, 04h
        dec ebx
        jne loc_1004948c
        mov eax, dword ptr [esp + 02ch]
    loc_100494a4:
        mov dword ptr [ebp + 084h], eax
    loc_100494aa:
        mov eax, dword ptr [esp + 038h]
        mov ecx, dword ptr [eax + 04h]
        test ecx, ecx
        jle loc_1004979e
        mov ecx, dword ptr [eax + 0ch]
        mov edx, dword ptr [eax + 010h]
        mov eax, dword ptr [ogl_capabilities_10075d60 + 07fh]
        mov ebx, dword ptr [esi + 4*ecx + 018h]
        mov ebp, dword ptr [esi + 4*edx + 018h]
        cmp eax, 06h
        mov dword ptr [esp + 02ch], ebx
        jne loc_10049659
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        mov edi, dword ptr [esi + 0ch]
        cmp eax, 01h
        jle loc_10049525
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        test eax, eax
        je loc_100494fe
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov edx, dword ptr [esp + 010h]
        add ecx, edx
        push ecx
        call eax
    loc_100494fe:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_10049525
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_10049525
        mov ecx, dword ptr [esp + 010h]
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        add edx, ecx
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ecx
        push edx
        call eax
    loc_10049525:
        test edi, edi
        je loc_10049550
        mov ecx, dword ptr [esi]
        test ecx, ecx
        jle loc_1004953e
        lea eax, [edi + 0ch]
    loc_10049532:
        mov edx, dword ptr [esp + 03ch]
        mov dword ptr [eax], edx
        add eax, 010h
        dec ecx
        jne loc_10049532
    loc_1004953e:
        push edi
        push 010h
        push 01406h
        push 04h
        call glColorPointer
        jmp loc_1004955b
    loc_10049550:
        push 08076h
        call glDisableClientState
    loc_1004955b:
        push ebx
        push 08h
        push 01406h
        push 02h
        call glTexCoordPointer
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_100495af
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02fh]
        mov ebx, dword ptr [esp + 014h]
        test eax, eax
        je loc_1004958c
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        add ecx, ebx
        push ecx
        call eax
    loc_1004958c:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_100495af
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_100495af
        mov edx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], ebx
        add edx, ebx
        push edx
        call eax
    loc_100495af:
        test edi, edi
        je loc_100495c5
        push edi
        push 010h
        push 01406h
        push 04h
        call glColorPointer
        jmp loc_100495d0
    loc_100495c5:
        push 08076h
        call glDisableClientState
    loc_100495d0:
        push ebp
        push 08h
        push 01406h
        push 02h
        call glTexCoordPointer
        mov eax, dword ptr [esi]
        mov ecx, dword ptr [esi + 08h]
        mov edx, dword ptr [esi + 04h]
        push eax
        push ebp
        push ecx
        push edx
        call build_ogl_material_indexed_reflection_uv_10045fe0
        add esp, 010h
        push 06h
        call glBegin
        mov al, byte ptr [esp + 040h]
        test al, al
        je loc_10049617
        mov esi, dword ptr [esi]
        dec esi
        js loc_1004962f
        mov edi, glArrayElement
    loc_1004960f:
        push esi
        call edi
        dec esi
        jns loc_1004960f
        jmp loc_1004962f
    loc_10049617:
        mov eax, dword ptr [esi]
        xor edi, edi
        test eax, eax
        jle loc_1004962f
        mov ebx, glArrayElement
    loc_10049625:
        push edi
        call ebx
        mov eax, dword ptr [esi]
        inc edi
        cmp edi, eax
        jl loc_10049625
    loc_1004962f:
        call glEnd
        mov eax, dword ptr [esp + 050h]
        mov ecx, dword ptr [esp + 04ch]
        mov edx, dword ptr [esp + 048h]
        push eax
        mov eax, dword ptr [esp + 048h]
        push ecx
        push edx
        push eax
        call begin_ogl_material_multitexture_1004a470
        add esp, 010h
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 018h
        ret
    loc_10049659:
        mov ecx, dword ptr [esp + 03ch]
        push 06h
        mov dword ptr [esp + 01ch], 03f800000h
        mov dword ptr [esp + 020h], 03f800000h
        mov dword ptr [esp + 024h], 03f800000h
        mov dword ptr [esp + 028h], ecx
        call glBegin
        mov al, byte ptr [esp + 040h]
        mov edx, dword ptr [esi]
        mov ecx, dword ptr [esi + 04h]
        push edx
        test al, al
        mov eax, dword ptr [esi + 08h]
        push ebp
        push eax
        push ecx
        je loc_10049714
        call build_ogl_material_indexed_reflection_uv_10045fe0
        mov edi, dword ptr [esi]
        add esp, 010h
        dec edi
        js loc_10049791
        mov ecx, dword ptr [esp + 02ch]
        lea ebx, [ebp + 8*edi]
        sub ecx, ebp
        mov ebp, glColor4fv
        mov dword ptr [esp + 040h], ecx
        jmp loc_100496c0
    loc_100496bc:
        mov ecx, dword ptr [esp + 040h]
    loc_100496c0:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_100496f6
        mov eax, dword ptr [ogl_capabilities_10075d60 + 033h]
        test eax, eax
        je loc_100496e1
        mov edx, dword ptr [esp + 010h]
        add ecx, ebx
        push ecx
        push edx
        call eax
        mov eax, dword ptr [ogl_capabilities_10075d60 + 033h]
    loc_100496e1:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_100496f6
        test eax, eax
        je loc_100496f6
        mov ecx, dword ptr [esp + 014h]
        push ebx
        push ecx
        call eax
    loc_100496f6:
        lea edx, [esp + 018h]
        push edx
        call ebp
        mov eax, dword ptr [esi + 04h]
        mov ecx, dword ptr [eax + 4*edi]
        push ecx
        call glVertex4fv
        dec edi
        sub ebx, 08h
        test edi, edi
        jge loc_100496bc
        jmp loc_10049791
    loc_10049714:
        call build_ogl_material_indexed_reflection_uv_10045fe0
        mov eax, dword ptr [esi]
        add esp, 010h
        xor ebx, ebx
        test eax, eax
        jle loc_10049791
        mov ecx, dword ptr [esp + 02ch]
        mov edi, ebp
        sub ecx, ebp
        mov ebp, glColor4fv
        mov dword ptr [esp + 040h], ecx
        jmp loc_1004973c
    loc_10049738:
        mov ecx, dword ptr [esp + 040h]
    loc_1004973c:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_10049773
        mov eax, dword ptr [ogl_capabilities_10075d60 + 033h]
        test eax, eax
        je loc_1004975e
        lea edx, [edi + ecx]
        mov ecx, dword ptr [esp + 010h]
        push edx
        push ecx
        call eax
        mov eax, dword ptr [ogl_capabilities_10075d60 + 033h]
    loc_1004975e:
        cmp dword ptr [ogl_capabilities_10075d60 + 019h], 01h
        jle loc_10049773
        test eax, eax
        je loc_10049773
        mov edx, dword ptr [esp + 014h]
        push edi
        push edx
        call eax
    loc_10049773:
        lea eax, [esp + 018h]
        push eax
        call ebp
        mov ecx, dword ptr [esi + 04h]
        mov edx, dword ptr [ecx + 4*ebx]
        push edx
        call glVertex4fv
        mov eax, dword ptr [esi]
        inc ebx
        add edi, 08h
        cmp ebx, eax
        jl loc_10049738
    loc_10049791:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 018h
        jmp glEnd
    loc_1004979e:
        push 06h
        call glBegin
        mov al, byte ptr [esp + 040h]
        test al, al
        je loc_100497de
        mov edi, dword ptr [esi]
        dec edi
        js loc_1004980d
        mov ebp, glVertex4fv
        lea ebx, [edi + 2*edi]
        shl ebx, 02h
    loc_100497bf:
        mov eax, dword ptr [esi + 04h]
        mov ecx, dword ptr [eax + 4*edi]
        push ecx
        call ebp
        mov edx, dword ptr [esi + 08h]
        add edx, ebx
        push edx
        call glNormal3fv
        dec edi
        sub ebx, 0ch
        test edi, edi
        jge loc_100497bf
        jmp loc_1004980d
    loc_100497de:
        mov eax, dword ptr [esi]
        xor edi, edi
        test eax, eax
        jle loc_1004980d
        mov ebp, glVertex4fv
        xor ebx, ebx
    loc_100497ee:
        mov eax, dword ptr [esi + 04h]
        mov ecx, dword ptr [eax + 4*edi]
        push ecx
        call ebp
        mov edx, dword ptr [esi + 08h]
        add edx, ebx
        push edx
        call glNormal3fv
        mov eax, dword ptr [esi]
        inc edi
        add ebx, 0ch
        cmp edi, eax
        jl loc_100497ee
    loc_1004980d:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 018h
        jmp glEnd
    }
}
// 10058A20..10058A6F. Keep the five-register x87 normalization kernel.
void* __fastcall normalize_ogl_material_vector_10058a20(void* receiver, void*) {
    __asm {
        mov ecx, receiver
        fld dword ptr [ecx + 08h]
        fld dword ptr [ecx + 04h]
        fld dword ptr [ecx]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld st(3)
        fmul st(0), st(4)
        faddp st(1), st(0)
        fsqrt
        fstp st(3)
        fstp st(0)
        fstp st(0)
        fcom qword ptr [ogl_material_draw_view_100673d0]
        fnstsw ax
        and eax, 04100h
        mov eax, ecx
        jne loc_10058a6c
        fdivr dword ptr [ogl_upload_one_100653d0]
        fld st(0)
        fmul dword ptr [ecx]
        fstp dword ptr [ecx]
        fld st(0)
        fmul dword ptr [ecx + 04h]
        fstp dword ptr [ecx + 04h]
        fmul dword ptr [ecx + 08h]
        fstp dword ptr [ecx + 08h]
        jmp normalize_done
    loc_10058a6c:
        fstp st(0)
        jmp normalize_done
    normalize_done:
    }
    return receiver;
}
}
