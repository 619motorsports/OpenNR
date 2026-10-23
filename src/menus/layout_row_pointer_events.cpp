#include "layout_row_pointer_events.h"
namespace nr2003::menus {
// Preserve captured coordinates, public callback words, signed division, and partial results.
__declspec(naked) std::int32_t __fastcall hit_row_list_00605a80(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push	ebx
        push	ebp
        push	esi
        mov	esi, ecx
        push	edi
        mov	eax, dword ptr [esi + 05bh]
        test	eax, eax
        jl loc_00605aa0
        cmp	eax, dword ptr [esi + 0afh]
        jge loc_00605aa0
        mov	ecx, dword ptr [esi + 0bbh]
        lea	eax, [ecx + 4*eax]
        jmp loc_00605aaf
    loc_00605aa0:
        mov	edx, dword ptr [esi + 0afh]
        mov	eax, dword ptr [esi + 0bbh]
        lea	eax, [eax + 4*edx]
    loc_00605aaf:
        mov	ecx, dword ptr [esi + 0afh]
        mov	edx, dword ptr [esi + 0bbh]
        mov	ebx, dword ptr [esp + 018h]
        mov	ebp, dword ptr [esp + 014h]
        lea	ecx, [edx + 4*ecx]
        cmp	eax, ecx
        je loc_00605aee
        mov	ecx, dword ptr [eax]
        push	ebx
        push	ebp
        mov	edx, dword ptr [ecx]
        call	dword ptr [edx + 068h]
        mov	edi, eax
        test	edi, edi
        jl loc_00605aee
        mov	eax, dword ptr [esi + 05bh]
        mov	ecx, esi
        push	eax
        call select_file_list_row_00605a30
        lea	eax, [edi + 01h]
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        ret	08h
    loc_00605aee:
        cmp	ebp, dword ptr [esi + 08h]
        jl loc_00605b68
        cmp	ebp, dword ptr [esi + 010h]
        jg loc_00605b68
        mov	ecx, dword ptr [esi + 0ch]
        cmp	ebx, ecx
        jl loc_00605b68
        cmp	ebx, dword ptr [esi + 014h]
        jg loc_00605b68
        mov	eax, ebx
        sub	eax, ecx
        mov	ecx, dword ptr [esi + 05fh]
        dec	eax
        cdq
        idiv	dword ptr [esi + 053h]
        add	eax, ecx
        js loc_00605b27
        cmp	eax, dword ptr [esi + 0afh]
        jge loc_00605b27
        mov	ecx, dword ptr [esi + 0bbh]
        lea	ecx, [ecx + 4*eax]
        jmp loc_00605b36
    loc_00605b27:
        mov	edx, dword ptr [esi + 0afh]
        mov	ecx, dword ptr [esi + 0bbh]
        lea	ecx, [ecx + 4*edx]
    loc_00605b36:
        mov	edx, dword ptr [esi + 0afh]
        mov	edi, dword ptr [esi + 0bbh]
        lea	edx, [edi + 4*edx]
        cmp	ecx, edx
        je loc_00605b52
        mov	ecx, dword ptr [ecx]
        mov	edx, dword ptr [ecx + 06fh]
        test	edx, edx
        jg loc_00605b68
    loc_00605b52:
        cmp	eax, dword ptr [esi + 057h]
        je loc_00605b5f
        push	eax
        mov	ecx, esi
        call select_file_list_row_00605a30
    loc_00605b5f:
        pop	edi
        pop	esi
        pop	ebp
        xor	eax, eax
        pop	ebx
        ret	08h
    loc_00605b68:
        pop	edi
        pop	esi
        pop	ebp
        or	eax, -01h
        pop	ebx
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall hover_row_list_00605c30(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	al, byte ptr [esi + 018h]
        test	al, al
        je loc_00605d4e
        mov	eax, dword ptr [esi + 05bh]
        test	eax, eax
        jl loc_00605c5a
        cmp	eax, dword ptr [esi + 0afh]
        jge loc_00605c5a
        mov	ecx, dword ptr [esi + 0bbh]
        lea	eax, [ecx + 4*eax]
        jmp loc_00605c69
    loc_00605c5a:
        mov	edx, dword ptr [esi + 0afh]
        mov	eax, dword ptr [esi + 0bbh]
        lea	eax, [eax + 4*edx]
    loc_00605c69:
        mov	ecx, dword ptr [esi + 0afh]
        mov	edx, dword ptr [esi + 0bbh]
        mov	edi, dword ptr [esp + 014h]
        mov	ebx, dword ptr [esp + 010h]
        lea	ecx, [edx + 4*ecx]
        cmp	eax, ecx
        je loc_00605c8f
        mov	eax, dword ptr [eax]
        push	edi
        push	ebx
        mov	ecx, eax
        mov	edx, dword ptr [eax]
        call	dword ptr [edx + 06ch]
    loc_00605c8f:
        cmp	ebx, dword ptr [esi + 08h]
        jl loc_00605d4e
        cmp	ebx, dword ptr [esi + 010h]
        jg loc_00605d4e
        mov	ebx, dword ptr [esi + 0ch]
        mov	ecx, dword ptr [esi + 053h]
        mov	eax, edi
        push	ebp
        sub	eax, ebx
        mov	dword ptr [esi + 047h], 00h
        dec	eax
        cdq
        idiv	ecx
        mov	ebp, eax
        lea	eax, [edi - 01h]
        cmp	eax, ebx
        jge loc_00605cf5
        mov	ecx, ebx
        xor	ebp, ebp
        sub	ecx, edi
        mov	eax, 051eb851fh
        inc	ecx
        mov	dword ptr [esi + 047h], 01h
        imul	ecx
        sar	edx, 03h
        mov	ecx, edx
        mov	eax, 05h
        shr	ecx, 01fh
        add	edx, ecx
        sub	eax, edx
        cmp	eax, 01h
        mov	dword ptr [esi + 06bh], eax
        jge loc_00605cf5
        mov	dword ptr [esi + 06bh], 01h
    loc_00605cf5:
        mov	eax, dword ptr [esi + 063h]
        cmp	ebp, eax
        jl loc_00605d36
        lea	ebp, [eax - 01h]
        imul	eax, dword ptr [esi + 053h]
        sub	edi, eax
        mov	eax, 051eb851fh
        sub	edi, ebx
        mov	dword ptr [esi + 047h], 02h
        dec	edi
        imul	edi
        sar	edx, 03h
        mov	eax, edx
        shr	eax, 01fh
        add	edx, eax
        mov	eax, 05h
        sub	eax, edx
        cmp	eax, 01h
        mov	dword ptr [esi + 06bh], eax
        jge loc_00605d36
        mov	dword ptr [esi + 06bh], 01h
    loc_00605d36:
        mov	edx, dword ptr [esi + 05fh]
        mov	eax, dword ptr [esi + 06fh]
        add	ebp, edx
        cmp	ebp, eax
        jl loc_00605d45
        lea	ebp, [eax - 01h]
    loc_00605d45:
        push	ebp
        mov	ecx, esi
        call select_file_list_popup_00605b80
        pop	ebp
    loc_00605d4e:
        pop	edi
        pop	esi
        pop	ebx
        ret	08h
    }
}
}
