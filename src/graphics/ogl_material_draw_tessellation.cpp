#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {
// 10046980..100483F8. Preserve native x87 and callback homes.
__declspec(naked) void __fastcall expand_ogl_material_patch_10046980(void*, void*) {
    __asm {
        sub esp, 01c8h
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esi + 05c2ch]
        mov eax, dword ptr [esi + 05c50h]
        fld dword ptr [eax + 4*ecx]
        fcomp dword ptr [ogl_material_draw_view_100670f0]
        lea eax, [eax + 4*ecx]
        mov dword ptr [esp + 018h], eax
        fnstsw ax
        and eax, 04100h
        jne loc_100483f0
        mov eax, dword ptr [esi + 05c54h]
        dec eax
        cmp ecx, eax
        jge loc_100483f0
        mov eax, dword ptr [esi + 05c58h]
        xor ecx, ecx
        cmp eax, ecx
        jle loc_100483f0
        push ebx
        push ebp
        push edi
        lea eax, [esp + 0ech]
        mov edx, 02h
        mov edi, 03f800000h
    loc_100469e5:
        mov dword ptr [eax - 08h], ecx
        mov dword ptr [eax - 04h], ecx
        mov dword ptr [eax], ecx
        mov dword ptr [eax + 04h], edi
        add eax, 010h
        dec edx
        jne loc_100469e5
        lea eax, [esp + 010ch]
        mov edx, 02h
    loc_10046a02:
        mov dword ptr [eax - 08h], ecx
        mov dword ptr [eax - 04h], ecx
        mov dword ptr [eax], ecx
        add eax, 0ch
        dec edx
        jne loc_10046a02
        lea eax, [esp + 048h]
        mov edx, 02h
    loc_10046a19:
        mov dword ptr [eax - 08h], ecx
        mov dword ptr [eax - 04h], ecx
        mov dword ptr [eax], ecx
        mov dword ptr [eax + 04h], edi
        add eax, 010h
        dec edx
        jne loc_10046a19
        lea eax, [esp + 068h]
        mov edx, 02h
    loc_10046a33:
        mov dword ptr [eax - 08h], ecx
        mov dword ptr [eax - 04h], ecx
        mov dword ptr [eax], ecx
        add eax, 0ch
        dec edx
        jne loc_10046a33
        mov ecx, dword ptr [esi + 05c2ch]
        mov ebp, dword ptr [esi + 05c04h]
        mov ebx, dword ptr [esi + 05c0ch]
        lea eax, [ecx + 01h]
        mov edx, eax
        shl edx, 04h
        mov dword ptr [esp + 0158h], edx
        add edx, ebp
        mov edi, dword ptr [edx]
        mov dword ptr [esp + 0e4h], edi
        mov edi, dword ptr [edx + 04h]
        mov dword ptr [esp + 0e8h], edi
        mov edi, dword ptr [edx + 08h]
        mov dword ptr [esp + 0ech], edi
        mov edi, dword ptr [esi + 05c14h]
        mov edx, dword ptr [edx + 0ch]
        mov dword ptr [esp + 0f0h], edx
        lea edx, [eax + 2*eax]
        shl edx, 02h
        fld dword ptr [ebx + edx]
        fstp dword ptr [esp + 0104h]
        fld dword ptr [ebx + edx + 04h]
        fstp dword ptr [esp + 0108h]
        fld dword ptr [ebx + edx + 08h]
        fstp dword ptr [esp + 010ch]
        fld dword ptr [edi + 4*eax]
        mov edi, ecx
        shl edi, 04h
        mov dword ptr [esp + 02ch], edi
        add edi, ebp
        fstp dword ptr [esp + 012ch]
        mov ebp, dword ptr [edi]
        mov dword ptr [esp + 040h], ebp
        mov ebp, dword ptr [edi + 04h]
        mov dword ptr [esp + 044h], ebp
        mov ebp, dword ptr [edi + 08h]
        mov dword ptr [esp + 048h], ebp
        mov ebp, dword ptr [esi + 05c14h]
        mov edi, dword ptr [edi + 0ch]
        mov dword ptr [esp + 04ch], edi
        lea edi, [ecx + 2*ecx]
        shl edi, 02h
        fld dword ptr [edi + ebx]
        fstp dword ptr [esp + 060h]
        fld dword ptr [edi + ebx + 04h]
        fstp dword ptr [esp + 064h]
        fld dword ptr [edi + ebx + 08h]
        fstp dword ptr [esp + 068h]
        fld dword ptr [ebp + 4*ecx]
        mov ecx, dword ptr [esi + 05c08h]
        mov ebp, dword ptr [esp + 0158h]
        add ecx, ebp
        fstp dword ptr [esp + 015ch]
        mov ebp, dword ptr [ecx]
        mov dword ptr [esp + 0f4h], ebp
        mov ebp, dword ptr [ecx + 04h]
        mov dword ptr [esp + 0f8h], ebp
        mov ebp, dword ptr [ecx + 08h]
        mov dword ptr [esp + 0fch], ebp
        mov ebp, dword ptr [esi + 05c10h]
        mov ecx, dword ptr [ecx + 0ch]
        fld dword ptr [edx + ebp]
        mov dword ptr [esp + 0100h], ecx
        mov ecx, dword ptr [esi + 05c18h]
        fstp dword ptr [esp + 0110h]
        fld dword ptr [edx + ebp + 04h]
        fstp dword ptr [esp + 0114h]
        fld dword ptr [edx + ebp + 08h]
        mov edx, dword ptr [esp + 02ch]
        fstp dword ptr [esp + 0118h]
        fld dword ptr [ecx + 4*eax]
        mov eax, dword ptr [esi + 05c08h]
        add eax, edx
        fstp dword ptr [esp + 0130h]
        mov edx, dword ptr [eax]
        mov dword ptr [esp + 050h], edx
        mov edx, dword ptr [eax + 04h]
        mov dword ptr [esp + 054h], edx
        mov edx, dword ptr [eax + 08h]
        mov dword ptr [esp + 058h], edx
        mov eax, dword ptr [eax + 0ch]
        fld dword ptr [edi + ebp]
        mov edx, dword ptr [esi + 05c5ch]
        mov dword ptr [esp + 05ch], eax
        fstp dword ptr [esp + 06ch]
        imul edx, dword ptr [esi + 05c58h]
        fld dword ptr [edi + ebp + 04h]
        fstp dword ptr [esp + 070h]
        fld dword ptr [edi + ebp + 08h]
        fstp dword ptr [esp + 074h]
        mov eax, dword ptr [esi + 05c2ch]
        fld dword ptr [ecx + 4*eax]
        mov eax, dword ptr [esi + 05c54h]
        add edx, eax
        mov eax, dword ptr [esi + 05c08h]
        mov ecx, edx
        shl ecx, 04h
        add eax, ecx
        lea edi, [edx + 2*edx]
        mov dword ptr [esp + 03ch], eax
        mov eax, dword ptr [esi + 05c04h]
        add eax, ecx
        mov dword ptr [esp + 078h], ecx
        mov dword ptr [esp + 020h], eax
        lea eax, [esi + 04c04h]
        mov dword ptr [esp + 018h], eax
        mov eax, dword ptr [esi + 05c14h]
        shl edx, 02h
        add eax, edx
        mov dword ptr [esp + 018ch], edx
        mov dword ptr [esp + 014h], eax
        mov eax, dword ptr [esi + 05c18h]
        add edx, eax
        lea eax, [esi + 05b04h]
        mov dword ptr [esp + 038h], edx
        mov edx, dword ptr [esi + 05c20h]
        mov dword ptr [esp + 030h], eax
        mov eax, dword ptr [esp + 024h]
        mov dword ptr [esp + 0158h], edx
        mov edx, dword ptr [eax]
        mov eax, dword ptr [esi + 05c58h]
        fstp dword ptr [esp + 0160h]
        mov dword ptr [esp + 0a8h], edx
        cdq
        shl edi, 02h
        sub eax, edx
        mov dl, byte ptr [esi + 05c60h]
        mov dword ptr [esp + 01c4h], edi
        add ebp, edi
        add edi, ebx
        lea ebx, [esi + 05604h]
        sar eax, 1
        test dl, dl
        mov dword ptr [esp + 028h], eax
        je loc_100477a2
        xor edx, edx
        test eax, eax
        jle loc_100471fd
        fld dword ptr [esp + 0e4h]
        fsub dword ptr [esp + 040h]
        fstp dword ptr [esp + 016ch]
        fld dword ptr [esp + 0e8h]
        fsub dword ptr [esp + 044h]
        fstp dword ptr [esp + 0170h]
        fld dword ptr [esp + 0ech]
        fsub dword ptr [esp + 048h]
        fstp dword ptr [esp + 0174h]
        fld dword ptr [esp + 0f0h]
        fsub dword ptr [esp + 04ch]
        fstp dword ptr [esp + 0178h]
        fld dword ptr [esp + 012ch]
        fsub dword ptr [esp + 015ch]
        fstp dword ptr [esp + 024h]
        fld dword ptr [esp + 0f4h]
        fsub dword ptr [esp + 050h]
        fstp dword ptr [esp + 0b8h]
        fld dword ptr [esp + 0f8h]
        fsub dword ptr [esp + 054h]
        fstp dword ptr [esp + 0bch]
        fld dword ptr [esp + 0fch]
        fsub dword ptr [esp + 058h]
        fstp dword ptr [esp + 0c0h]
        fld dword ptr [esp + 0100h]
        fsub dword ptr [esp + 05ch]
        fstp dword ptr [esp + 0c4h]
        fld dword ptr [esp + 0130h]
        fsub dword ptr [esp + 0160h]
        fstp dword ptr [esp + 034h]
        fld dword ptr [esp + 0e4h]
        fsub dword ptr [esp + 050h]
        fstp dword ptr [esp + 098h]
        fld dword ptr [esp + 0e8h]
        fsub dword ptr [esp + 054h]
        fstp dword ptr [esp + 09ch]
        fld dword ptr [esp + 0ech]
        fsub dword ptr [esp + 058h]
        fstp dword ptr [esp + 0a0h]
        fld dword ptr [esp + 0f0h]
        fsub dword ptr [esp + 05ch]
        fstp dword ptr [esp + 0a4h]
        fld dword ptr [esp + 0104h]
        fsub dword ptr [esp + 06ch]
        fstp dword ptr [esp + 0ach]
        fld dword ptr [esp + 0108h]
        fsub dword ptr [esp + 070h]
        fstp dword ptr [esp + 0b0h]
        fld dword ptr [esp + 010ch]
        fsub dword ptr [esp + 074h]
        fstp dword ptr [esp + 0b4h]
    loc_10046dc5:
        mov eax, dword ptr [esi + 05c58h]
        inc edx
        mov dword ptr [esp + 02ch], edx
        inc eax
        fild dword ptr [esp + 02ch]
        mov dword ptr [esp + 01ch], eax
        mov ecx, dword ptr [esp + 020h]
        fmul dword ptr [esp + 0a8h]
        fidiv dword ptr [esp + 01ch]
        fstp dword ptr [esp + 010h]
        fld dword ptr [esp + 016ch]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0170h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0174h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 01d0h]
        fld dword ptr [esp + 0178h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 01d4h]
        fld dword ptr [esp + 040h]
        fadd st(0), st(2)
        fstp dword ptr [esp + 011ch]
        mov edx, dword ptr [esp + 011ch]
        fadd dword ptr [esp + 044h]
        mov dword ptr [ecx], edx
        fstp dword ptr [esp + 0120h]
        mov eax, dword ptr [esp + 0120h]
        fstp st(0)
        fld dword ptr [esp + 01d0h]
        fadd dword ptr [esp + 048h]
        mov dword ptr [ecx + 04h], eax
        fstp dword ptr [esp + 0124h]
        fld dword ptr [esp + 01d4h]
        fadd dword ptr [esp + 04ch]
        mov edx, dword ptr [esp + 0124h]
        mov dword ptr [ecx + 08h], edx
        fstp dword ptr [esp + 0128h]
        fld dword ptr [esp + 0104h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0108h]
        fmul dword ptr [esp + 010h]
        mov eax, dword ptr [esp + 0128h]
        mov dword ptr [ecx + 0ch], eax
        fstp dword ptr [esp + 0150h]
        fld dword ptr [esp + 010ch]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0154h]
        fld dword ptr [ogl_upload_one_100653d0]
        fsub dword ptr [esp + 010h]
        fst dword ptr [esp + 01ch]
        fld dword ptr [esp + 060h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0c8h]
        fld dword ptr [esp + 064h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0cch]
        fld dword ptr [esp + 068h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0d0h]
        fstp st(0)
        fadd dword ptr [esp + 0c8h]
        fld dword ptr [esp + 0cch]
        fadd dword ptr [esp + 0150h]
        fld dword ptr [esp + 0d0h]
        fadd dword ptr [esp + 0154h]
        fstp dword ptr [esp + 01c0h]
        mov ecx, dword ptr [esp + 01c0h]
        fxch st(1)
        fstp dword ptr [edi]
        mov dword ptr [edi + 08h], ecx
        mov ecx, edi
        fstp dword ptr [edi + 04h]
        call normalize_ogl_material_vector_10058a20
        fld dword ptr [esp + 024h]
        fmul dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 014h]
        mov eax, dword ptr [esp + 03ch]
        fadd dword ptr [esp + 015ch]
        fstp dword ptr [edx]
        fld dword ptr [esp + 0b8h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0bch]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0c0h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0198h]
        fld dword ptr [esp + 0c4h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 019ch]
        fld dword ptr [esp + 050h]
        fadd st(0), st(2)
        fstp dword ptr [esp + 0d4h]
        fld dword ptr [esp + 054h]
        fxch st(1)
        faddp st(1), st(0)
        mov ecx, dword ptr [esp + 0d4h]
        mov dword ptr [eax], ecx
        fstp dword ptr [esp + 0d8h]
        mov edx, dword ptr [esp + 0d8h]
        fstp st(0)
        fld dword ptr [esp + 058h]
        fadd dword ptr [esp + 0198h]
        mov dword ptr [eax + 04h], edx
        fstp dword ptr [esp + 0dch]
        fld dword ptr [esp + 05ch]
        fadd dword ptr [esp + 019ch]
        mov ecx, dword ptr [esp + 0dch]
        mov dword ptr [eax + 08h], ecx
        fstp dword ptr [esp + 0e0h]
        fld dword ptr [esp + 0110h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0114h]
        fmul dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 0e0h]
        mov dword ptr [eax + 0ch], edx
        fstp dword ptr [esp + 0138h]
        fld dword ptr [esp + 0118h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 013ch]
        fld dword ptr [esp + 01ch]
        fld dword ptr [esp + 06ch]
        fmul st(0), st(1)
        mov ecx, ebp
        fstp dword ptr [esp + 07ch]
        fld dword ptr [esp + 070h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 080h]
        fld dword ptr [esp + 074h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 084h]
        fstp st(0)
        fadd dword ptr [esp + 07ch]
        fld dword ptr [esp + 080h]
        fadd dword ptr [esp + 0138h]
        fld dword ptr [esp + 084h]
        fadd dword ptr [esp + 013ch]
        fstp dword ptr [esp + 01a8h]
        mov eax, dword ptr [esp + 01a8h]
        fxch st(1)
        fstp dword ptr [ebp]
        fstp dword ptr [ebp + 04h]
        mov dword ptr [ebp + 08h], eax
        call normalize_ogl_material_vector_10058a20
        fld dword ptr [esp + 010h]
        fmul dword ptr [esp + 034h]
        mov ecx, dword ptr [esp + 038h]
        mov edx, dword ptr [esp + 018h]
        fadd dword ptr [esp + 0160h]
        fstp dword ptr [ecx]
        fld dword ptr [esp + 098h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 09ch]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0a0h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0184h]
        fld dword ptr [esp + 0a4h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0188h]
        fld dword ptr [esp + 050h]
        fadd st(0), st(2)
        fstp dword ptr [esp + 088h]
        fld dword ptr [esp + 054h]
        fxch st(1)
        faddp st(1), st(0)
        mov eax, dword ptr [esp + 088h]
        mov dword ptr [edx], eax
        fstp dword ptr [esp + 08ch]
        mov ecx, dword ptr [esp + 08ch]
        fstp st(0)
        fld dword ptr [esp + 058h]
        fadd dword ptr [esp + 0184h]
        mov dword ptr [edx + 04h], ecx
        fstp dword ptr [esp + 090h]
        fld dword ptr [esp + 05ch]
        mov eax, dword ptr [esp + 090h]
        fadd dword ptr [esp + 0188h]
        mov dword ptr [edx + 08h], eax
        fstp dword ptr [esp + 094h]
        mov ecx, dword ptr [esp + 094h]
        fld dword ptr [esp + 0ach]
        mov dword ptr [edx + 0ch], ecx
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0b0h]
        fmul dword ptr [esp + 010h]
        mov ecx, ebx
        fstp dword ptr [esp + 0144h]
        fld dword ptr [esp + 0b4h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0148h]
        fadd dword ptr [esp + 06ch]
        fld dword ptr [esp + 070h]
        fadd dword ptr [esp + 0144h]
        fld dword ptr [esp + 074h]
        fadd dword ptr [esp + 0148h]
        fstp dword ptr [esp + 01b4h]
        mov edx, dword ptr [esp + 01b4h]
        fxch st(1)
        fstp dword ptr [ebx]
        fstp dword ptr [ebx + 04h]
        mov dword ptr [ebx + 08h], edx
        call normalize_ogl_material_vector_10058a20
        mov eax, dword ptr [esp + 030h]
        mov ecx, dword ptr [esp + 01ch]
        mov edx, dword ptr [esp + 020h]
        add edi, 0ch
        mov dword ptr [eax], ecx
        mov ecx, 010h
        add edx, ecx
        add dword ptr [esp + 03ch], ecx
        add dword ptr [esp + 018h], ecx
        mov dword ptr [esp + 020h], edx
        mov edx, 04h
        add ebp, 0ch
        add dword ptr [esp + 014h], edx
        add dword ptr [esp + 038h], edx
        add eax, edx
        mov edx, dword ptr [esp + 02ch]
        mov dword ptr [esp + 030h], eax
        mov eax, dword ptr [esp + 028h]
        add ebx, 0ch
        cmp edx, eax
        jl loc_10046dc5
        mov ecx, dword ptr [esp + 078h]
    loc_100471fd:
        mov edx, dword ptr [esi + 05c58h]
        mov dword ptr [esp + 028h], eax
        cmp eax, edx
        jge loc_10048084
        fld dword ptr [esp + 040h]
        fsub dword ptr [esp + 0e4h]
        fstp dword ptr [esp + 088h]
        fld dword ptr [esp + 044h]
        fsub dword ptr [esp + 0e8h]
        fstp dword ptr [esp + 08ch]
        fld dword ptr [esp + 048h]
        fsub dword ptr [esp + 0ech]
        fstp dword ptr [esp + 090h]
        fld dword ptr [esp + 04ch]
        fsub dword ptr [esp + 0f0h]
        fstp dword ptr [esp + 094h]
        fld dword ptr [esp + 015ch]
        fsub dword ptr [esp + 012ch]
        fstp dword ptr [esp + 024h]
        fld dword ptr [esp + 050h]
        fsub dword ptr [esp + 0f4h]
        fstp dword ptr [esp + 0d4h]
        fld dword ptr [esp + 054h]
        fsub dword ptr [esp + 0f8h]
        fstp dword ptr [esp + 0d8h]
        fld dword ptr [esp + 058h]
        fsub dword ptr [esp + 0fch]
        fstp dword ptr [esp + 0dch]
        fld dword ptr [esp + 05ch]
        fsub dword ptr [esp + 0100h]
        fstp dword ptr [esp + 0e0h]
        fld dword ptr [esp + 0160h]
        fsub dword ptr [esp + 0130h]
        fstp dword ptr [esp + 02ch]
        fld dword ptr [esp + 0e4h]
        fsub dword ptr [esp + 050h]
        fstp dword ptr [esp + 011ch]
        fld dword ptr [esp + 0e8h]
        fsub dword ptr [esp + 054h]
        fstp dword ptr [esp + 0120h]
        fld dword ptr [esp + 0ech]
        fsub dword ptr [esp + 058h]
        fstp dword ptr [esp + 0124h]
        fld dword ptr [esp + 0f0h]
        fsub dword ptr [esp + 05ch]
        fstp dword ptr [esp + 0128h]
        fld dword ptr [esp + 0104h]
        fsub dword ptr [esp + 06ch]
        fstp dword ptr [esp + 0c8h]
        fld dword ptr [esp + 0108h]
        fsub dword ptr [esp + 070h]
        fstp dword ptr [esp + 0cch]
        fld dword ptr [esp + 010ch]
        fsub dword ptr [esp + 074h]
        fstp dword ptr [esp + 0d0h]
    loc_10047341:
        mov ecx, dword ptr [esp + 028h]
        mov eax, edx
        sub eax, ecx
        inc edx
        mov dword ptr [esp + 034h], eax
        mov ecx, dword ptr [esp + 020h]
        fild dword ptr [esp + 034h]
        mov dword ptr [esp + 034h], edx
        fmul dword ptr [esp + 0a8h]
        fidiv dword ptr [esp + 034h]
        fstp dword ptr [esp + 010h]
        fld dword ptr [esp + 088h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 08ch]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 090h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0184h]
        fld dword ptr [esp + 094h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0188h]
        fld dword ptr [esp + 0e4h]
        fadd st(0), st(2)
        fstp dword ptr [esp + 098h]
        mov edx, dword ptr [esp + 098h]
        fadd dword ptr [esp + 0e8h]
        mov dword ptr [ecx], edx
        fstp dword ptr [esp + 09ch]
        mov eax, dword ptr [esp + 09ch]
        fstp st(0)
        fld dword ptr [esp + 0184h]
        fadd dword ptr [esp + 0ech]
        mov dword ptr [ecx + 04h], eax
        fstp dword ptr [esp + 0a0h]
        fld dword ptr [esp + 0188h]
        fadd dword ptr [esp + 0f0h]
        mov edx, dword ptr [esp + 0a0h]
        mov dword ptr [ecx + 08h], edx
        fstp dword ptr [esp + 0a4h]
        fld dword ptr [esp + 060h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 064h]
        fmul dword ptr [esp + 010h]
        mov eax, dword ptr [esp + 0a4h]
        mov dword ptr [ecx + 0ch], eax
        fstp dword ptr [esp + 0144h]
        fld dword ptr [esp + 068h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0148h]
        fld dword ptr [ogl_upload_one_100653d0]
        fsub dword ptr [esp + 010h]
        fst dword ptr [esp + 01ch]
        fld dword ptr [esp + 0104h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0ach]
        fld dword ptr [esp + 0108h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0b0h]
        fld dword ptr [esp + 010ch]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0b4h]
        fstp st(0)
        fadd dword ptr [esp + 0ach]
        fld dword ptr [esp + 0b0h]
        fadd dword ptr [esp + 0144h]
        fld dword ptr [esp + 0b4h]
        fadd dword ptr [esp + 0148h]
        fstp dword ptr [esp + 01b4h]
        mov ecx, dword ptr [esp + 01b4h]
        fxch st(1)
        fstp dword ptr [edi]
        mov dword ptr [edi + 08h], ecx
        mov ecx, edi
        fstp dword ptr [edi + 04h]
        call normalize_ogl_material_vector_10058a20
        fld dword ptr [esp + 024h]
        fmul dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 014h]
        mov eax, dword ptr [esp + 03ch]
        fadd dword ptr [esp + 012ch]
        fstp dword ptr [edx]
        fld dword ptr [esp + 0d4h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0d8h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0dch]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0198h]
        fld dword ptr [esp + 0e0h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 019ch]
        fld dword ptr [esp + 0f4h]
        fadd st(0), st(2)
        fstp dword ptr [esp + 0b8h]
        fld dword ptr [esp + 0f8h]
        fxch st(1)
        faddp st(1), st(0)
        mov ecx, dword ptr [esp + 0b8h]
        mov dword ptr [eax], ecx
        fstp dword ptr [esp + 0bch]
        mov edx, dword ptr [esp + 0bch]
        fstp st(0)
        fld dword ptr [esp + 0fch]
        fadd dword ptr [esp + 0198h]
        mov dword ptr [eax + 04h], edx
        fstp dword ptr [esp + 0c0h]
        fld dword ptr [esp + 0100h]
        fadd dword ptr [esp + 019ch]
        mov ecx, dword ptr [esp + 0c0h]
        mov dword ptr [eax + 08h], ecx
        fstp dword ptr [esp + 0c4h]
        fld dword ptr [esp + 06ch]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 070h]
        fmul dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 0c4h]
        mov dword ptr [eax + 0ch], edx
        fstp dword ptr [esp + 0138h]
        fld dword ptr [esp + 074h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 013ch]
        fld dword ptr [esp + 01ch]
        fld dword ptr [esp + 0110h]
        fmul st(0), st(1)
        mov ecx, ebp
        fstp dword ptr [esp + 07ch]
        fld dword ptr [esp + 0114h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 080h]
        fld dword ptr [esp + 0118h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 084h]
        fstp st(0)
        fadd dword ptr [esp + 07ch]
        fld dword ptr [esp + 080h]
        fadd dword ptr [esp + 0138h]
        fld dword ptr [esp + 084h]
        fadd dword ptr [esp + 013ch]
        fstp dword ptr [esp + 01a8h]
        mov eax, dword ptr [esp + 01a8h]
        fxch st(1)
        fstp dword ptr [ebp]
        fstp dword ptr [ebp + 04h]
        mov dword ptr [ebp + 08h], eax
        call normalize_ogl_material_vector_10058a20
        fld dword ptr [esp + 02ch]
        fmul dword ptr [esp + 010h]
        mov ecx, dword ptr [esp + 038h]
        mov edx, dword ptr [esp + 018h]
        fadd dword ptr [esp + 0130h]
        fstp dword ptr [ecx]
        fld dword ptr [esp + 01ch]
        fld dword ptr [esp + 011ch]
        fmul st(0), st(1)
        fld dword ptr [esp + 0120h]
        fmul st(0), st(2)
        fstp dword ptr [esp + 0160h]
        fld dword ptr [esp + 0124h]
        fmul st(0), st(2)
        fstp dword ptr [esp + 0164h]
        fld dword ptr [esp + 0128h]
        fmul st(0), st(2)
        fstp dword ptr [esp + 0168h]
        fld dword ptr [esp + 050h]
        fadd st(0), st(1)
        fstp dword ptr [esp + 016ch]
        mov eax, dword ptr [esp + 016ch]
        fstp st(0)
        fstp st(0)
        fld dword ptr [esp + 054h]
        fadd dword ptr [esp + 0160h]
        mov dword ptr [edx], eax
        fstp dword ptr [esp + 0170h]
        fld dword ptr [esp + 0164h]
        fadd dword ptr [esp + 058h]
        mov ecx, dword ptr [esp + 0170h]
        mov dword ptr [edx + 04h], ecx
        fstp dword ptr [esp + 0174h]
        fld dword ptr [esp + 0168h]
        mov eax, dword ptr [esp + 0174h]
        fadd dword ptr [esp + 05ch]
        mov dword ptr [edx + 08h], eax
        fstp dword ptr [esp + 0178h]
        fld dword ptr [esp + 01ch]
        fld dword ptr [esp + 0c8h]
        fmul st(0), st(1)
        mov ecx, dword ptr [esp + 0178h]
        mov dword ptr [edx + 0ch], ecx
        mov ecx, ebx
        fstp dword ptr [esp + 014ch]
        fld dword ptr [esp + 0cch]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0150h]
        fmul dword ptr [esp + 0d0h]
        fld dword ptr [esp + 06ch]
        fadd dword ptr [esp + 014ch]
        fld dword ptr [esp + 070h]
        fadd dword ptr [esp + 0150h]
        fld dword ptr [esp + 074h]
        fxch st(3)
        faddp st(3), st(0)
        fxch st(2)
        fstp dword ptr [esp + 01c0h]
        mov edx, dword ptr [esp + 01c0h]
        fstp dword ptr [ebx]
        fstp dword ptr [ebx + 04h]
        mov dword ptr [ebx + 08h], edx
        call normalize_ogl_material_vector_10058a20
        mov eax, dword ptr [esp + 030h]
        mov ecx, dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 020h]
        add edi, 0ch
        mov dword ptr [eax], ecx
        mov ecx, 010h
        add edx, ecx
        add dword ptr [esp + 03ch], ecx
        add dword ptr [esp + 018h], ecx
        mov dword ptr [esp + 020h], edx
        mov edx, 04h
        add ebp, 0ch
        add dword ptr [esp + 014h], edx
        add dword ptr [esp + 038h], edx
        add eax, edx
        mov edx, dword ptr [esi + 05c58h]
        mov dword ptr [esp + 030h], eax
        mov eax, dword ptr [esp + 028h]
        add ebx, 0ch
        inc eax
        cmp eax, edx
        mov dword ptr [esp + 028h], eax
        jl loc_10047341
        jmp loc_10048080
    loc_100477a2:
        xor edx, edx
        test eax, eax
        jle loc_10047c01
        fld dword ptr [esp + 0e4h]
        fsub dword ptr [esp + 040h]
        fstp dword ptr [esp + 088h]
        fld dword ptr [esp + 0e8h]
        fsub dword ptr [esp + 044h]
        fstp dword ptr [esp + 08ch]
        fld dword ptr [esp + 0ech]
        fsub dword ptr [esp + 048h]
        fstp dword ptr [esp + 090h]
        fld dword ptr [esp + 0f0h]
        fsub dword ptr [esp + 04ch]
        fstp dword ptr [esp + 094h]
        fld dword ptr [esp + 012ch]
        fsub dword ptr [esp + 015ch]
        fstp dword ptr [esp + 024h]
        fld dword ptr [esp + 0e4h]
        fsub dword ptr [esp + 050h]
        fstp dword ptr [esp + 0d4h]
        fld dword ptr [esp + 0e8h]
        fsub dword ptr [esp + 054h]
        fstp dword ptr [esp + 0d8h]
        fld dword ptr [esp + 0ech]
        fsub dword ptr [esp + 058h]
        fstp dword ptr [esp + 0dch]
        fld dword ptr [esp + 0f0h]
        fsub dword ptr [esp + 05ch]
        fstp dword ptr [esp + 0e0h]
        fld dword ptr [esp + 0104h]
        fsub dword ptr [esp + 06ch]
        fstp dword ptr [esp + 0c8h]
        fld dword ptr [esp + 0108h]
        fsub dword ptr [esp + 070h]
        fstp dword ptr [esp + 0cch]
        fld dword ptr [esp + 010ch]
        fsub dword ptr [esp + 074h]
        fstp dword ptr [esp + 0d0h]
    loc_10047884:
        inc edx
        mov eax, dword ptr [esp + 020h]
        mov dword ptr [esp + 02ch], edx
        mov edx, dword ptr [esi + 05c58h]
        fild dword ptr [esp + 02ch]
        inc edx
        mov dword ptr [esp + 034h], edx
        fmul dword ptr [esp + 0a8h]
        fidiv dword ptr [esp + 034h]
        fstp dword ptr [esp + 010h]
        fld dword ptr [esp + 088h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 08ch]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 090h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0184h]
        fld dword ptr [esp + 094h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0188h]
        fld dword ptr [esp + 040h]
        fadd st(0), st(2)
        fstp dword ptr [esp + 098h]
        mov ecx, dword ptr [esp + 098h]
        fadd dword ptr [esp + 044h]
        mov dword ptr [eax], ecx
        fstp dword ptr [esp + 09ch]
        mov edx, dword ptr [esp + 09ch]
        fstp st(0)
        fld dword ptr [esp + 0184h]
        fadd dword ptr [esp + 048h]
        mov dword ptr [eax + 04h], edx
        fstp dword ptr [esp + 0a0h]
        fld dword ptr [esp + 0188h]
        fadd dword ptr [esp + 04ch]
        mov ecx, dword ptr [esp + 0a0h]
        mov dword ptr [eax + 08h], ecx
        fstp dword ptr [esp + 0a4h]
        fld dword ptr [esp + 0104h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0108h]
        fmul dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 0a4h]
        mov dword ptr [eax + 0ch], edx
        fstp dword ptr [esp + 0144h]
        fld dword ptr [esp + 010ch]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0148h]
        fld dword ptr [ogl_upload_one_100653d0]
        fsub dword ptr [esp + 010h]
        fst dword ptr [esp + 01ch]
        fld dword ptr [esp + 060h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0ach]
        fld dword ptr [esp + 064h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0b0h]
        fld dword ptr [esp + 068h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0b4h]
        fstp st(0)
        fadd dword ptr [esp + 0ach]
        fld dword ptr [esp + 0b0h]
        fadd dword ptr [esp + 0144h]
        fld dword ptr [esp + 0b4h]
        fadd dword ptr [esp + 0148h]
        mov ecx, edi
        fstp dword ptr [esp + 01b4h]
        mov eax, dword ptr [esp + 01b4h]
        fxch st(1)
        fstp dword ptr [edi]
        fstp dword ptr [edi + 04h]
        mov dword ptr [edi + 08h], eax
        call normalize_ogl_material_vector_10058a20
        fld dword ptr [esp + 024h]
        fmul dword ptr [esp + 010h]
        mov ecx, dword ptr [esp + 014h]
        fadd dword ptr [esp + 015ch]
        fstp dword ptr [ecx]
        fld dword ptr [esp + 0110h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0114h]
        fmul dword ptr [esp + 010h]
        mov ecx, ebp
        fstp dword ptr [esp + 0138h]
        fld dword ptr [esp + 0118h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 013ch]
        fld dword ptr [esp + 01ch]
        fld dword ptr [esp + 06ch]
        fmul st(0), st(1)
        fstp dword ptr [esp + 07ch]
        fld dword ptr [esp + 070h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 080h]
        fld dword ptr [esp + 074h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 084h]
        fstp st(0)
        fadd dword ptr [esp + 07ch]
        fld dword ptr [esp + 080h]
        fadd dword ptr [esp + 0138h]
        fld dword ptr [esp + 084h]
        fadd dword ptr [esp + 013ch]
        fstp dword ptr [esp + 01a8h]
        mov edx, dword ptr [esp + 01a8h]
        fxch st(1)
        fstp dword ptr [ebp]
        fstp dword ptr [ebp + 04h]
        mov dword ptr [ebp + 08h], edx
        call normalize_ogl_material_vector_10058a20
        fld dword ptr [esp + 0d4h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0d8h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0dch]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0198h]
        fld dword ptr [esp + 0e0h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 019ch]
        fld dword ptr [esp + 050h]
        fadd st(0), st(2)
        mov eax, dword ptr [esp + 018h]
        fstp dword ptr [esp + 0b8h]
        fld dword ptr [esp + 054h]
        fxch st(1)
        faddp st(1), st(0)
        mov ecx, dword ptr [esp + 0b8h]
        mov dword ptr [eax], ecx
        fstp dword ptr [esp + 0bch]
        mov edx, dword ptr [esp + 0bch]
        fstp st(0)
        fld dword ptr [esp + 0198h]
        fadd dword ptr [esp + 058h]
        mov dword ptr [eax + 04h], edx
        fstp dword ptr [esp + 0c0h]
        fld dword ptr [esp + 019ch]
        fadd dword ptr [esp + 05ch]
        mov ecx, dword ptr [esp + 0c0h]
        mov dword ptr [eax + 08h], ecx
        mov ecx, ebx
        fstp dword ptr [esp + 0c4h]
        fld dword ptr [esp + 0c8h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 0cch]
        fmul dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 0c4h]
        mov dword ptr [eax + 0ch], edx
        fstp dword ptr [esp + 0150h]
        fld dword ptr [esp + 0d0h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0154h]
        fadd dword ptr [esp + 06ch]
        fld dword ptr [esp + 070h]
        fadd dword ptr [esp + 0150h]
        fld dword ptr [esp + 074h]
        fadd dword ptr [esp + 0154h]
        fstp dword ptr [esp + 01c0h]
        mov eax, dword ptr [esp + 01c0h]
        fxch st(1)
        fstp dword ptr [ebx]
        fstp dword ptr [ebx + 04h]
        mov dword ptr [ebx + 08h], eax
        call normalize_ogl_material_vector_10058a20
        mov eax, dword ptr [esp + 030h]
        mov ecx, dword ptr [esp + 01ch]
        mov edx, dword ptr [esp + 020h]
        add edi, 0ch
        mov dword ptr [eax], ecx
        mov ecx, 010h
        add edx, ecx
        add eax, 04h
        mov dword ptr [esp + 020h], edx
        mov edx, dword ptr [esp + 014h]
        add edx, 04h
        mov dword ptr [esp + 030h], eax
        mov eax, dword ptr [esp + 028h]
        mov dword ptr [esp + 014h], edx
        mov edx, dword ptr [esp + 018h]
        add ebp, 0ch
        add edx, ecx
        add ebx, 0ch
        mov dword ptr [esp + 018h], edx
        mov edx, dword ptr [esp + 02ch]
        cmp edx, eax
        jl loc_10047884
        mov ecx, dword ptr [esp + 078h]
    loc_10047c01:
        mov edx, dword ptr [esi + 05c58h]
        mov dword ptr [esp + 028h], eax
        cmp eax, edx
        jge loc_10048084
        fld dword ptr [esp + 040h]
        fsub dword ptr [esp + 0e4h]
        fstp dword ptr [esp + 088h]
        fld dword ptr [esp + 044h]
        fsub dword ptr [esp + 0e8h]
        fstp dword ptr [esp + 08ch]
        fld dword ptr [esp + 048h]
        fsub dword ptr [esp + 0ech]
        fstp dword ptr [esp + 090h]
        fld dword ptr [esp + 04ch]
        fsub dword ptr [esp + 0f0h]
        fstp dword ptr [esp + 094h]
        fld dword ptr [esp + 015ch]
        fsub dword ptr [esp + 012ch]
        fstp dword ptr [esp + 024h]
        fld dword ptr [esp + 0e4h]
        fsub dword ptr [esp + 050h]
        fstp dword ptr [esp + 0d4h]
        fld dword ptr [esp + 0e8h]
        fsub dword ptr [esp + 054h]
        fstp dword ptr [esp + 0d8h]
        fld dword ptr [esp + 0ech]
        fsub dword ptr [esp + 058h]
        fstp dword ptr [esp + 0dch]
        fld dword ptr [esp + 0f0h]
        fsub dword ptr [esp + 05ch]
        fstp dword ptr [esp + 0e0h]
        fld dword ptr [esp + 0104h]
        fsub dword ptr [esp + 06ch]
        fstp dword ptr [esp + 0c8h]
        fld dword ptr [esp + 0108h]
        fsub dword ptr [esp + 070h]
        fstp dword ptr [esp + 0cch]
        fld dword ptr [esp + 010ch]
        fsub dword ptr [esp + 074h]
        fstp dword ptr [esp + 0d0h]
    loc_10047ceb:
        mov ecx, dword ptr [esp + 028h]
        mov eax, edx
        sub eax, ecx
        inc edx
        mov dword ptr [esp + 034h], eax
        mov ecx, dword ptr [esp + 020h]
        fild dword ptr [esp + 034h]
        mov dword ptr [esp + 034h], edx
        fmul dword ptr [esp + 0a8h]
        fidiv dword ptr [esp + 034h]
        fstp dword ptr [esp + 010h]
        fld dword ptr [esp + 088h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 08ch]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 090h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0184h]
        fld dword ptr [esp + 094h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0188h]
        fld dword ptr [esp + 0e4h]
        fadd st(0), st(2)
        fstp dword ptr [esp + 098h]
        mov edx, dword ptr [esp + 098h]
        fadd dword ptr [esp + 0e8h]
        mov dword ptr [ecx], edx
        fstp dword ptr [esp + 09ch]
        mov eax, dword ptr [esp + 09ch]
        fstp st(0)
        fld dword ptr [esp + 0184h]
        fadd dword ptr [esp + 0ech]
        mov dword ptr [ecx + 04h], eax
        fstp dword ptr [esp + 0a0h]
        fld dword ptr [esp + 0188h]
        fadd dword ptr [esp + 0f0h]
        mov edx, dword ptr [esp + 0a0h]
        mov dword ptr [ecx + 08h], edx
        fstp dword ptr [esp + 0a4h]
        fld dword ptr [esp + 060h]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 064h]
        fmul dword ptr [esp + 010h]
        mov eax, dword ptr [esp + 0a4h]
        mov dword ptr [ecx + 0ch], eax
        fstp dword ptr [esp + 0144h]
        fld dword ptr [esp + 068h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0148h]
        fld dword ptr [ogl_upload_one_100653d0]
        fsub dword ptr [esp + 010h]
        fst dword ptr [esp + 01ch]
        fld dword ptr [esp + 0104h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0ach]
        fld dword ptr [esp + 0108h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0b0h]
        fld dword ptr [esp + 010ch]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0b4h]
        fstp st(0)
        fadd dword ptr [esp + 0ach]
        fld dword ptr [esp + 0b0h]
        fadd dword ptr [esp + 0144h]
        fld dword ptr [esp + 0b4h]
        fadd dword ptr [esp + 0148h]
        fstp dword ptr [esp + 01b4h]
        mov ecx, dword ptr [esp + 01b4h]
        fxch st(1)
        fstp dword ptr [edi]
        mov dword ptr [edi + 08h], ecx
        mov ecx, edi
        fstp dword ptr [edi + 04h]
        call normalize_ogl_material_vector_10058a20
        fld dword ptr [esp + 024h]
        fmul dword ptr [esp + 010h]
        mov edx, dword ptr [esp + 014h]
        mov ecx, ebp
        fadd dword ptr [esp + 012ch]
        fstp dword ptr [edx]
        fld dword ptr [esp + 06ch]
        fmul dword ptr [esp + 010h]
        fld dword ptr [esp + 070h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 0138h]
        fld dword ptr [esp + 074h]
        fmul dword ptr [esp + 010h]
        fstp dword ptr [esp + 013ch]
        fld dword ptr [esp + 01ch]
        fld dword ptr [esp + 0110h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 07ch]
        fld dword ptr [esp + 0114h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 080h]
        fld dword ptr [esp + 0118h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 084h]
        fstp st(0)
        fadd dword ptr [esp + 07ch]
        fld dword ptr [esp + 080h]
        fadd dword ptr [esp + 0138h]
        fld dword ptr [esp + 084h]
        fadd dword ptr [esp + 013ch]
        fstp dword ptr [esp + 01a8h]
        mov eax, dword ptr [esp + 01a8h]
        fxch st(1)
        fstp dword ptr [ebp]
        fstp dword ptr [ebp + 04h]
        mov dword ptr [ebp + 08h], eax
        call normalize_ogl_material_vector_10058a20
        fld dword ptr [esp + 01ch]
        fld dword ptr [esp + 0d4h]
        fmul st(0), st(1)
        fld dword ptr [esp + 0d8h]
        fmul st(0), st(2)
        fstp dword ptr [esp + 0120h]
        fld dword ptr [esp + 0dch]
        fmul st(0), st(2)
        fstp dword ptr [esp + 0124h]
        fld dword ptr [esp + 0e0h]
        fmul st(0), st(2)
        mov ecx, dword ptr [esp + 018h]
        fstp dword ptr [esp + 0128h]
        fld dword ptr [esp + 050h]
        fadd st(0), st(1)
        fstp dword ptr [esp + 0b8h]
        mov edx, dword ptr [esp + 0b8h]
        fstp st(0)
        fstp st(0)
        fld dword ptr [esp + 054h]
        fadd dword ptr [esp + 0120h]
        mov dword ptr [ecx], edx
        fstp dword ptr [esp + 0bch]
        fld dword ptr [esp + 0124h]
        fadd dword ptr [esp + 058h]
        mov eax, dword ptr [esp + 0bch]
        mov dword ptr [ecx + 04h], eax
        fstp dword ptr [esp + 0c0h]
        fld dword ptr [esp + 0128h]
        fadd dword ptr [esp + 05ch]
        mov edx, dword ptr [esp + 0c0h]
        mov dword ptr [ecx + 08h], edx
        fstp dword ptr [esp + 0c4h]
        fld dword ptr [esp + 01ch]
        fld dword ptr [esp + 0c8h]
        fmul st(0), st(1)
        mov eax, dword ptr [esp + 0c4h]
        mov dword ptr [ecx + 0ch], eax
        fstp dword ptr [esp + 014ch]
        fld dword ptr [esp + 0cch]
        fmul st(0), st(1)
        fstp dword ptr [esp + 0150h]
        fmul dword ptr [esp + 0d0h]
        fld dword ptr [esp + 06ch]
        fadd dword ptr [esp + 014ch]
        fld dword ptr [esp + 070h]
        fadd dword ptr [esp + 0150h]
        fld dword ptr [esp + 074h]
        fxch st(3)
        faddp st(3), st(0)
        fxch st(2)
        fstp dword ptr [esp + 01c0h]
        mov ecx, dword ptr [esp + 01c0h]
        fstp dword ptr [ebx]
        mov dword ptr [ebx + 08h], ecx
        mov ecx, ebx
        fstp dword ptr [ebx + 04h]
        call normalize_ogl_material_vector_10058a20
        mov eax, dword ptr [esp + 030h]
        mov edx, dword ptr [esp + 010h]
        mov ecx, 010h
        add edi, 0ch
        mov dword ptr [eax], edx
        mov edx, dword ptr [esp + 020h]
        add edx, ecx
        add ebp, 0ch
        mov dword ptr [esp + 020h], edx
        mov edx, dword ptr [esp + 014h]
        add edx, 04h
        mov dword ptr [esp + 014h], edx
        mov edx, dword ptr [esp + 018h]
        add edx, ecx
        add ebx, 0ch
        mov dword ptr [esp + 018h], edx
        mov edx, dword ptr [esi + 05c58h]
        add eax, 04h
        mov dword ptr [esp + 030h], eax
        mov eax, dword ptr [esp + 028h]
        inc eax
        cmp eax, edx
        mov dword ptr [esp + 028h], eax
        jl loc_10047ceb
    loc_10048080:
        mov ecx, dword ptr [esp + 078h]
    loc_10048084:
        mov eax, dword ptr [esi + 05c08h]
        mov edi, dword ptr [esi + 05c04h]
        add eax, ecx
        add edi, ecx
        mov ecx, dword ptr [esp + 01c4h]
        mov dword ptr [esp + 03ch], eax
        lea eax, [esi + 04c04h]
        mov edx, dword ptr [esp + 0158h]
        mov dword ptr [esp + 018h], eax
        mov eax, dword ptr [esi + 05c10h]
        add eax, ecx
        mov dword ptr [esi + 05c20h], edx
        mov dword ptr [esp + 078h], eax
        mov eax, dword ptr [esi + 05c0ch]
        add eax, ecx
        mov ecx, dword ptr [esp + 018ch]
        mov dword ptr [esp + 024h], eax
        lea eax, [esi + 05604h]
        mov dword ptr [esp + 02ch], eax
        mov eax, dword ptr [esi + 05c14h]
        add eax, ecx
        mov dword ptr [esp + 020h], edi
        mov dword ptr [esp + 014h], eax
        mov eax, dword ptr [esi + 05c18h]
        add eax, ecx
        mov dword ptr [esp + 0a8h], 00h
        mov dword ptr [esp + 038h], eax
        lea eax, [esi + 05b04h]
        mov dword ptr [esp + 030h], eax
        mov eax, dword ptr [esi + 05c58h]
        test eax, eax
        mov dword ptr [esp + 018ch], eax
        jle loc_1004833c
    loc_10048125:
        mov eax, dword ptr [esi + 05c20h]
        mov ebp, dword ptr [edi]
        lea ebx, [eax + 080h]
        lea ecx, [eax + 01h]
        shl ebx, 04h
        add ebx, esi
        lea edx, [eax + 02h]
        mov dword ptr [ebx], ebp
        mov ebp, dword ptr [edi + 04h]
        mov dword ptr [ebx + 04h], ebp
        mov ebp, dword ptr [edi + 08h]
        mov edi, dword ptr [edi + 0ch]
        mov dword ptr [ebx + 08h], ebp
        mov dword ptr [ebx + 0ch], edi
        mov ebx, dword ptr [esp + 024h]
        lea edi, [eax + 2*eax + 0600h]
        mov ebp, dword ptr [ebx]
        lea edi, [esi + 4*edi]
        mov dword ptr [edi], ebp
        mov ebp, dword ptr [ebx + 04h]
        mov ebx, dword ptr [ebx + 08h]
        mov dword ptr [edi + 04h], ebp
        mov dword ptr [edi + 08h], ebx
        mov edi, dword ptr [esp + 014h]
        fld dword ptr [esi + 05c34h]
        fmul dword ptr [edi]
        mov ebx, dword ptr [esp + 03ch]
        fadd dword ptr [esi + 05c30h]
        mov ebp, dword ptr [ebx]
        fstp dword ptr [esi + 8*eax]
        fld dword ptr [esi + 05c3ch]
        fmul dword ptr [edi]
        lea edi, [ecx + 080h]
        shl edi, 04h
        fadd dword ptr [esi + 05c38h]
        add edi, esi
        fstp dword ptr [esi + 8*eax + 04h]
        mov dword ptr [edi], ebp
        mov ebp, dword ptr [ebx + 04h]
        mov dword ptr [edi + 04h], ebp
        mov ebp, dword ptr [ebx + 08h]
        mov ebx, dword ptr [ebx + 0ch]
        mov dword ptr [edi + 08h], ebp
        mov dword ptr [edi + 0ch], ebx
        mov ebx, dword ptr [esp + 078h]
        lea edi, [ecx + 2*ecx + 0600h]
        mov ebp, dword ptr [ebx]
        lea edi, [esi + 4*edi]
        mov dword ptr [edi], ebp
        mov ebp, dword ptr [ebx + 04h]
        mov ebx, dword ptr [ebx + 08h]
        mov dword ptr [edi + 04h], ebp
        mov dword ptr [edi + 08h], ebx
        mov edi, dword ptr [esp + 038h]
        mov ebx, dword ptr [esp + 018h]
        fld dword ptr [edi]
        fmul dword ptr [esi + 05c44h]
        fadd dword ptr [esi + 05c40h]
        fstp dword ptr [esi + 8*ecx]
        fld dword ptr [esi + 05c4ch]
        fmul dword ptr [edi]
        lea edi, [edx + 080h]
        shl edi, 04h
        fadd dword ptr [esi + 05c48h]
        add edi, esi
        fstp dword ptr [esi + 8*ecx + 04h]
        mov ebp, dword ptr [ebx]
        mov dword ptr [edi], ebp
        mov ebp, dword ptr [ebx + 04h]
        mov dword ptr [edi + 04h], ebp
        mov ebp, dword ptr [ebx + 08h]
        mov dword ptr [edi + 08h], ebp
        mov ebx, dword ptr [ebx + 0ch]
        mov dword ptr [edi + 0ch], ebx
        mov ebx, dword ptr [esp + 02ch]
        lea edi, [edx + 2*edx + 0600h]
        mov ebp, dword ptr [ebx]
        lea edi, [esi + 4*edi]
        mov dword ptr [edi], ebp
        mov ebp, dword ptr [ebx + 04h]
        mov dword ptr [edi + 04h], ebp
        mov ebp, dword ptr [ebx + 08h]
        mov dword ptr [edi + 08h], ebp
        mov edi, dword ptr [esp + 030h]
        fld dword ptr [esi + 8*ecx]
        fsub dword ptr [esi + 8*eax]
        mov ebp, dword ptr [esp + 018ch]
        fmul dword ptr [edi]
        fadd dword ptr [esi + 8*eax]
        fstp dword ptr [esi + 8*edx]
        fld dword ptr [esi + 8*ecx + 04h]
        fsub dword ptr [esi + 8*eax + 04h]
        fmul dword ptr [edi]
        fadd dword ptr [esi + 8*eax + 04h]
        fstp dword ptr [esi + 8*edx + 04h]
        mov edi, dword ptr [esi + 04400h]
        lea ebp, [edi + 2*ebp + 05h]
        mov dword ptr [esi + 4*edi + 03c00h], eax
        mov dword ptr [esi + 4*ebp + 03c00h], ecx
        mov dword ptr [esi + 4*edi + 03c04h], edx
        mov dword ptr [esi + 4*ebp + 03c04h], edx
        mov ecx, dword ptr [esi + 05c20h]
        mov edx, dword ptr [esp + 024h]
        add ecx, 03h
        mov eax, dword ptr [esi + 04400h]
        mov ebp, dword ptr [esp + 014h]
        mov dword ptr [esi + 05c20h], ecx
        mov ecx, 0ch
        add edx, ecx
        add eax, 02h
        mov dword ptr [esp + 024h], edx
        mov edx, 04h
        add ebp, edx
        mov dword ptr [esi + 04400h], eax
        mov dword ptr [esp + 014h], ebp
        mov ebp, dword ptr [esp + 03ch]
        mov eax, 010h
        mov edi, dword ptr [esp + 020h]
        add ebp, eax
        add ebx, ecx
        mov dword ptr [esp + 03ch], ebp
        mov ebp, dword ptr [esp + 078h]
        add ebp, ecx
        mov ecx, dword ptr [esi + 05c58h]
        mov dword ptr [esp + 078h], ebp
        mov ebp, dword ptr [esp + 038h]
        add ebp, edx
        mov dword ptr [esp + 02ch], ebx
        mov ebx, dword ptr [esp + 030h]
        mov dword ptr [esp + 038h], ebp
        mov ebp, dword ptr [esp + 018h]
        add edi, eax
        add ebp, eax
        mov eax, dword ptr [esp + 0a8h]
        add ebx, edx
        inc eax
        cmp eax, ecx
        mov dword ptr [esp + 020h], edi
        mov dword ptr [esp + 018h], ebp
        mov dword ptr [esp + 030h], ebx
        mov dword ptr [esp + 0a8h], eax
        jl loc_10048125
        mov edx, dword ptr [esp + 0158h]
    loc_1004833c:
        mov eax, dword ptr [esi + 04400h]
        mov ecx, dword ptr [esi + 05c20h]
        mov dword ptr [esi + 4*eax + 03c00h], ecx
        mov edi, dword ptr [esi + 04400h]
        inc edi
        lea eax, [edx - 02h]
        mov ecx, edi
        mov dword ptr [esi + 04400h], edi
        mov dword ptr [esi + 4*ecx + 03c00h], eax
        mov ecx, dword ptr [esi + 04400h]
        inc ecx
        mov dword ptr [esi + 04400h], ecx
        mov dword ptr [esi + 4*ecx + 03c00h], eax
        mov ebp, dword ptr [esi + 04400h]
        inc ebp
        lea eax, [edx - 01h]
        mov ecx, ebp
        mov dword ptr [esi + 04400h], ebp
        mov dword ptr [esi + 4*ecx + 03c00h], eax
        mov ebx, dword ptr [esi + 04400h]
        inc ebx
        mov ecx, ebx
        mov dword ptr [esi + 04400h], ebx
        mov dword ptr [esi + 4*ecx + 03c00h], eax
        mov edx, dword ptr [esi + 05c58h]
        mov edi, dword ptr [esi + 04400h]
        mov ecx, dword ptr [esi + 05c20h]
        lea eax, [edx + edx + 01h]
        add edi, eax
        inc ecx
        mov eax, edi
        mov dword ptr [esi + 04400h], edi
        pop edi
        pop ebp
        mov dword ptr [esi + 4*eax + 03c00h], ecx
        mov ecx, dword ptr [esi + 04400h]
        mov eax, dword ptr [esi + 05c5ch]
        inc ecx
        inc eax
        mov dword ptr [esi + 04400h], ecx
        mov dword ptr [esi + 05c5ch], eax
        pop ebx
    loc_100483f0:
        pop esi
        add esp, 01c8h
        ret
    }
}
}
