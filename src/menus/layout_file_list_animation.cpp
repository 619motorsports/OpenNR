#include "layout_file_list_animation.h"
#include "core/task_clock_math.h"
#include "physics/track_coordinates.h"
namespace nr2003::menus {
// Native public tick scratch, observer packets, and partial returns remain observable.
__declspec(naked) std::uint32_t __fastcall advance_file_list_visibility_00606a30(void*, void*, std::uint32_t) {
    __asm {
        sub	esp, 018h
        push	ebx
        push	ebp
        push	esi
        mov	esi, ecx
        push	edi
        xor	ebx, ebx
        mov	edi, dword ptr [esi + 012h]
        cmp	edi, ebx
        je loc_00606c8c
        cmp	byte ptr [esi + 01d4h], bl
        je loc_00606c8c
        mov	al, byte ptr [esi + 01d7h]
        mov	byte ptr [esp + 013h], bl
        cmp	al, bl
        je loc_00606a8f
        lea	eax, [edi + 08h]
        mov	ebp, eax
        mov	eax, dword ptr [ebp]
        mov	dword ptr [esi + 01c3h], eax
        mov	ecx, dword ptr [ebp + 04h]
        mov	dword ptr [esi + 01c7h], ecx
        mov	edx, dword ptr [ebp + 08h]
        mov	dword ptr [esi + 01cbh], edx
        mov	ebp, dword ptr [ebp + 0ch]
        mov	dword ptr [esi + 01cfh], ebp
        mov	byte ptr [esi + 01d7h], bl
    loc_00606a8f:
        mov	ebp, dword ptr [esp + 02ch]
        cmp	ebp, 048h
        jbe loc_00606a9d
        mov	ebp, 048h
    loc_00606a9d:
        cmp	ebp, ebx
        mov	byte ptr [esp + 02ch], bl
        je loc_00606c8c
        cmp	byte ptr [esi + 01d6h], bl
        je loc_00606acc
        mov	ecx, dword ptr [esi + 01d8h]
        mov	byte ptr [esi + 01d6h], bl
        cmp	ecx, ebx
        je loc_00606acc
        mov	al, byte ptr [esi + 01d5h]
        mov	edx, dword ptr [ecx]
        push	eax
        call	dword ptr [edx]
    loc_00606acc:
        mov	ecx, 03f800000h
    loc_00606ad1:
        mov	al, byte ptr [esi + 01d4h]
        dec	ebp
        cmp	al, bl
        je loc_00606b9f
        mov	al, byte ptr [esi + 01d5h]
        mov	byte ptr [esp + 02ch], 01h
        cmp	al, bl
        jne loc_00606b86
        fld	dword ptr [esi + 01bfh]
        fcomp	dword ptr [file_list_animation_low_006f9758]
        fld	dword ptr [esi + 01bfh]
        fnstsw	ax
        test	ah, 05h
        jp loc_00606b14
        fdiv	dword ptr [file_list_animation_low_006f9758]
        jmp loc_00606b49
    loc_00606b14:
        fcomp	dword ptr [file_list_animation_high_006f9760]
        fnstsw	ax
        test	ah, 05h
        jp loc_00606b2f
        fld	dword ptr [file_list_animation_bias_006f975c]
        fadd	dword ptr [esi + 01bfh]
        jmp loc_00606b63
    loc_00606b2f:
        fld	dword ptr [nr::physics::track_one_006e97d8]
        fsub	dword ptr [esi + 01bfh]
        fld	dword ptr [nr::physics::track_one_006e97d8]
        fsub	dword ptr [file_list_animation_high_006f9760]
        fdivp	st(1), st
    loc_00606b49:
        fld	dword ptr [file_list_animation_bias_006f975c]
        fsub	dword ptr [file_list_animation_step_006f9754]
        fmulp	st(1), st
        fadd	dword ptr [esi + 01bfh]
        fadd	dword ptr [file_list_animation_step_006f9754]
    loc_00606b63:
        fstp	dword ptr [esi + 01bfh]
        fld	dword ptr [esi + 01bfh]
        fcomp	dword ptr [nr::physics::track_one_006e97d8]
        fnstsw	ax
        and	eax, 0100h
        jne loc_00606b97
        mov	dword ptr [esi + 01bfh], ecx
        jmp loc_00606b8c
    loc_00606b86:
        mov	dword ptr [esi + 01bfh], ebx
    loc_00606b8c:
        mov	byte ptr [esi + 01d4h], bl
        mov	byte ptr [esp + 013h], 01h
    loc_00606b97:
        cmp	ebp, ebx
        jne loc_00606ad1
    loc_00606b9f:
        cmp	byte ptr [esp + 013h], bl
        je loc_00606bed
        mov	ecx, dword ptr [esi + 01d8h]
        cmp	ecx, ebx
        je loc_00606bbb
        mov	al, byte ptr [esi + 01d5h]
        mov	edx, dword ptr [ecx]
        push	eax
        call	dword ptr [edx + 04h]
    loc_00606bbb:
        mov	ecx, dword ptr [esi + 01b7h]
        push	ebx
        mov	byte ptr [edi + 029h], bl
        mov	ecx, dword ptr [ecx]
        call clip_row_list_children_00605d60
        mov	eax, dword ptr [esi + 01c7h]
        mov	ecx, dword ptr [esi + 01c3h]
        mov	edx, dword ptr [edi]
        push	eax
        push	ecx
        mov	ecx, edi
        call	dword ptr [edx + 01ch]
        pop	edi
        pop	esi
        pop	ebp
        mov	al, 01h
        pop	ebx
        add	esp, 018h
        ret	04h
    loc_00606bed:
        cmp	byte ptr [esp + 02ch], bl
        je loc_00606c8c
        mov	ecx, dword ptr [esi + 01c7h]
        mov	eax, dword ptr [esi + 01cfh]
        fld	dword ptr [esi + 01bfh]
        fsub	dword ptr [nr::physics::track_one_006e97d8]
        sub	eax, ecx
        mov	dword ptr [esp + 02ch], ecx
        mov	dword ptr [esp + 014h], eax
        fimul	dword ptr [esp + 014h]
        fiadd	dword ptr [esp + 02ch]
        call nr2003::core::ftol_006c5018
        mov	ebp, eax
        mov	eax, dword ptr [edi + 0ch]
        cmp	ebp, eax
        je loc_00606c8c
        mov	ebx, dword ptr [esi + 01c3h]
        mov	edx, dword ptr [edi]
        push	ebp
        push	ebx
        mov	ecx, edi
        call	dword ptr [edx + 01ch]
        mov	ecx, dword ptr [esi + 01cbh]
        mov	eax, dword ptr [esp + 02ch]
        mov	edx, dword ptr [esp + 014h]
        mov	byte ptr [edi + 029h], 01h
        mov	dword ptr [esp + 020h], ecx
        mov	dword ptr [edi + 021h], ecx
        mov	ecx, dword ptr [esi + 01b7h]
        mov	dword ptr [esp + 01ch], eax
        mov	dword ptr [edi + 01dh], eax
        lea	eax, [esp + 018h]
        mov	ecx, dword ptr [ecx]
        add	edx, ebp
        push	eax
        mov	dword ptr [esp + 01ch], ebx
        mov	dword ptr [esp + 028h], edx
        mov	dword ptr [edi + 019h], ebx
        mov	dword ptr [edi + 025h], edx
        call clip_row_list_children_00605d60
        pop	edi
        pop	esi
        pop	ebp
        mov	al, 01h
        pop	ebx
        add	esp, 018h
        ret	04h
    loc_00606c8c:
        pop	edi
        pop	esi
        pop	ebp
        xor	al, al
        pop	ebx
        add	esp, 018h
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall clip_row_list_children_00605d60(void*, void*, const std::uint32_t*) {
    __asm {
        push	ecx
        mov	eax, dword ptr [ecx + 0afh]
        push	ebx
        mov	ebx, dword ptr [ecx + 0bbh]
        mov	ecx, ebx
        lea	ecx, [ecx + 4*eax]
        cmp	ebx, ecx
        mov	dword ptr [esp + 04h], ecx
        je loc_00605db9
        push	ebp
        mov	ebp, dword ptr [esp + 010h]
        push	esi
        push	edi
    loc_00605d82:
        mov	eax, dword ptr [ebx]
        test	ebp, ebp
        je loc_00605dab
        mov	edi, ebp
        mov	byte ptr [eax + 029h], 01h
        mov	ecx, dword ptr [edi]
        mov	dword ptr [eax + 019h], ecx
        mov	ecx, dword ptr [esp + 010h]
        mov	edx, dword ptr [edi + 04h]
        mov	dword ptr [eax + 01dh], edx
        mov	esi, dword ptr [edi + 08h]
        mov	dword ptr [eax + 021h], esi
        mov	edi, dword ptr [edi + 0ch]
        mov	dword ptr [eax + 025h], edi
        jmp loc_00605daf
    loc_00605dab:
        mov	byte ptr [eax + 029h], 00h
    loc_00605daf:
        add	ebx, 04h
        cmp	ebx, ecx
        jne loc_00605d82
        pop	edi
        pop	esi
        pop	ebp
    loc_00605db9:
        pop	ebx
        pop	ecx
        ret	04h
    }
}
}
