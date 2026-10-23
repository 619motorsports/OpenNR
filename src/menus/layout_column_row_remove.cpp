#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "view_tables.h"

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Preserve the iterator output and the two nested free packets at native stack homes.
__declspec(naked) std::uint32_t __fastcall remove_column_cell_006074f0(void*, void*, std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 4h]
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	edi, dword ptr [esi + 18h]
        test	eax, eax
        jle loc_00607512
        mov	ecx, dword ptr [esi + 0ch]
        mov	edx, edi
        lea	ecx, [edx + 4*ecx]
    loc_00607508:
        cmp	edi, ecx
        je loc_0060750f
        add	edi, 4h
    loc_0060750f:
        dec	eax
        jne loc_00607508
    loc_00607512:
        mov	eax, dword ptr [esi + 0ch]
        mov	ecx, dword ptr [esi + 18h]
        lea	edx, [ecx + 4*eax]
        cmp	edi, edx
        je loc_00607541
        mov	ebx, dword ptr [edi]
        test	ebx, ebx
        je loc_00607541
        mov	eax, dword ptr [ebx]
        test	eax, eax
        je loc_00607534
        push	eax
        call mem_free_005cfccc
        add	esp, 4h
    loc_00607534:
        test	ebx, ebx
        je loc_00607541
        push	ebx
        call mem_free_005cfccc
        add	esp, 4h
    loc_00607541:
        mov	eax, dword ptr [esi + 0ch]
        mov	ecx, dword ptr [esi + 18h]
        lea	edx, [ecx + 4*eax]
        cmp	edi, edx
        je loc_00607572
        mov	edx, eax
        test	edx, edx
        je loc_00607572
        mov	eax, ecx
        lea	ecx, [eax + 4*edx]
        lea	eax, [edi + 4h]
        cmp	eax, ecx
        je loc_0060756e
        sub	edi, eax
    loc_00607562:
        mov	ebx, dword ptr [eax]
        mov	dword ptr [edi + eax], ebx
        add	eax, 4h
        cmp	eax, ecx
        jne loc_00607562
    loc_0060756e:
        dec	edx
        mov	dword ptr [esi + 0ch], edx
    loc_00607572:
        pop	edi
        pop	esi
        pop	ebx
        ret	4h
    }
}

__declspec(naked) std::uint32_t __fastcall remove_column_row_00607c30(void*, void*, std::int32_t) {
    __asm {
        push	ecx
        push	ebx
        push	ebp
        mov	ebp, ecx
        mov	ecx, dword ptr [ebp + 53h]
        push	esi
        push	edi
        lea	eax, [ebp + 47h]
        test	ecx, ecx
        je loc_00607c4c
        call bff_minimum_0045b2b0
        mov	dword ptr [esp + 10h], eax
        jmp loc_00607c5c
    loc_00607c4c:
        lea	ecx, [esp + 10h]
        push	ecx
        mov	ecx, eax
        call column_tree_end_00609500
        mov	eax, dword ptr [esp + 10h]
    loc_00607c5c:
        mov	ebx, dword ptr [esp + 18h]
        lea	edi, [ebp + 4bh]
        cmp	eax, edi
        mov	esi, eax
        je loc_00607c7f
    loc_00607c69:
        mov	ecx, dword ptr [esi + 14h]
        push	ebx
        call remove_column_cell_006074f0
        mov	ecx, esi
        call bff_successor_0045b280
        mov	esi, eax
        cmp	esi, edi
        jne loc_00607c69
    loc_00607c7f:
        mov	eax, dword ptr [ebp + 67h]
        test	ebx, ebx
        jle loc_00607c98
        mov	edx, dword ptr [ebp + 5bh]
        mov	ecx, eax
        lea	ecx, [ecx + 8*edx]
    loc_00607c8e:
        cmp	eax, ecx
        je loc_00607c95
        add	eax, 8h
    loc_00607c95:
        dec	ebx
        jne loc_00607c8e
    loc_00607c98:
        mov	edx, dword ptr [ebp + 5bh]
        mov	ecx, dword ptr [ebp + 67h]
        lea	edx, [ecx + 8*edx]
        cmp	eax, edx
        je loc_00607ced
        mov	ecx, dword ptr [ebp + 5bh]
        test	ecx, ecx
        je loc_00607ced
        mov	edx, dword ptr [ebp + 67h]
        lea	ebx, [edx + 8*ecx]
        lea	ecx, [eax + 8h]
        cmp	ecx, ebx
        je loc_00607ce6
        mov	edi, 0fffffffch
        sub	edi, eax
    loc_00607cc0:
        mov	eax, dword ptr [ecx]
        lea	edx, [ecx - 8h]
        mov	esi, ecx
        mov	dword ptr [edx], eax
        lea	eax, [ecx - 4h]
        sub	esi, edx
    loc_00607cce:
        mov	dl, byte ptr [esi + eax]
        mov	byte ptr [eax], dl
        inc	eax
        lea	edx, [edi + eax]
        cmp	edx, 4h
        jl loc_00607cce
        add	ecx, 8h
        sub	edi, 8h
        cmp	ecx, ebx
        jne loc_00607cc0
    loc_00607ce6:
        mov	eax, dword ptr [ebp + 5bh]
        dec	eax
        mov	dword ptr [ebp + 5bh], eax
    loc_00607ced:
        mov	eax, dword ptr [ebp]
        mov	ecx, ebp
        call	dword ptr [eax + 8h]
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        pop	ecx
        ret	4h
    }
}

__declspec(naked) void** __fastcall column_tree_end_00609500(void*, void*, void**) {
    __asm {
        mov	eax, dword ptr [esp + 4h]
        add	ecx, 4h
        mov	dword ptr [eax], ecx
        ret	4h
    }
}

#pragma runtime_checks("", restore)
}
