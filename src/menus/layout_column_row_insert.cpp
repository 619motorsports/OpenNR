#include "layout_column_row_insert.h"
#include "layout_column_row_selection.h"
#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "view_tables.h"

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Preserve published allocation outputs, pending state words and native failure publication.
__declspec(naked) std::uint32_t __fastcall append_column_control_row_00608f60(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	eax, dword ptr [esi + 1b6h]
        mov	ecx, dword ptr [eax]
        test	ecx, ecx
        je loc_00608f7c
        call append_column_row_00607b00
        mov	ecx, esi
        pop	esi
        jmp notify_column_row_scroll_00608ca0
    loc_00608f7c:
        pop	esi
        ret
    }
}

__declspec(naked) std::uint32_t __fastcall append_column_row_00607b00(void*, void*) {
    __asm {
        sub	esp, 14h
        push	ebp
        push	edi
        mov	edi, ecx
        mov	ecx, dword ptr [edi + 53h]
        test	ecx, ecx
        lea	eax, [edi + 47h]
        mov	dword ptr [esp + 10h], edi
        je loc_00607b20
        call bff_minimum_0045b2b0
        mov	dword ptr [esp + 0ch], eax
        jmp loc_00607b30
    loc_00607b20:
        lea	ecx, [esp + 0ch]
        push	ecx
        mov	ecx, eax
        call column_tree_end_00609500
        mov	eax, dword ptr [esp + 0ch]
    loc_00607b30:
        lea	ecx, [edi + 4bh]
        mov	ebp, eax
        cmp	eax, ecx
        je loc_00607c00
        push	ebx
        push	esi
    loc_00607b3f:
        mov	esi, dword ptr [ebp + 14h]
        add	esi, 0ch
        mov	ebx, dword ptr [esi]
        mov	eax, dword ptr [esi + 4h]
        cmp	ebx, eax
        jl loc_00607bb1
        mov	edx, dword ptr [esi + 8h]
        lea	ecx, [esp + 10h]
        mov	dword ptr [esp + 10h], 0h
        lea	edi, [edx + eax]
        lea	eax, [4*edi]
        push	eax
        push	ecx
        call mem_allocate_005cfce4
        add	esp, 8h
        test	eax, eax
        je loc_00607bc6
        xor	eax, eax
        mov	dword ptr [esi + 4h], edi
        test	ebx, ebx
        jle loc_00607b96
    loc_00607b7e:
        mov	edx, dword ptr [esp + 10h]
        lea	ecx, [edx + 4*eax]
        test	ecx, ecx
        je loc_00607b91
        mov	edx, dword ptr [esi + 0ch]
        mov	edx, dword ptr [edx + 4*eax]
        mov	dword ptr [ecx], edx
    loc_00607b91:
        inc	eax
        cmp	eax, ebx
        jl loc_00607b7e
    loc_00607b96:
        mov	eax, dword ptr [esi + 0ch]
        test	eax, eax
        je loc_00607ba6
        push	eax
        call mem_free_005cfccc
        add	esp, 4h
    loc_00607ba6:
        mov	eax, dword ptr [esp + 10h]
        mov	edi, dword ptr [esp + 18h]
        mov	dword ptr [esi + 0ch], eax
    loc_00607bb1:
        mov	ecx, dword ptr [esi + 0ch]
        lea	eax, [ecx + 4*ebx]
        test	eax, eax
        je loc_00607bc1
        mov	dword ptr [eax], 0h
    loc_00607bc1:
        inc	ebx
        mov	dword ptr [esi], ebx
        jmp loc_00607bca
    loc_00607bc6:
        mov	edi, dword ptr [esp + 18h]
    loc_00607bca:
        mov	edx, dword ptr [edi]
        mov	ecx, edi
        call	dword ptr [edx + 8h]
        mov	ecx, dword ptr [ebp + 0ch]
        test	ecx, ecx
        je loc_00607bdf
        call bff_minimum_004712e0
        jmp loc_00607bf1
    loc_00607bdf:
        mov	eax, dword ptr [ebp + 4h]
        cmp	ebp, dword ptr [eax + 0ch]
        jne loc_00607bf1
    loc_00607be7:
        mov	ecx, eax
        mov	eax, dword ptr [eax + 4h]
        cmp	ecx, dword ptr [eax + 0ch]
        je loc_00607be7
    loc_00607bf1:
        lea	ecx, [edi + 4bh]
        mov	ebp, eax
        cmp	eax, ecx
        jne loc_00607b3f
        pop	esi
        pop	ebx
    loc_00607c00:
        lea	eax, [esp + 14h]
        lea	ecx, [esp + 10h]
        push	eax
        push	ecx
        lea	ecx, [edi + 5bh]
        mov	dword ptr [esp + 1ch], 0ffffffffh
        mov	dword ptr [esp + 20h], 0h
        call append_column_row_state_006093e0
        pop	edi
        pop	ebp
        add	esp, 14h
        ret
    }
}

__declspec(naked) void** __fastcall append_column_row_state_006093e0(void*, void*, void**, const std::uint32_t*) {
    __asm {
        push	ecx
        push	ebx
        push	ebp
        push	esi
        push	edi
        mov	edi, ecx
        mov	ebx, dword ptr [edi]
        mov	eax, dword ptr [edi + 4h]
        cmp	ebx, eax
        jl loc_00609475
        mov	ecx, dword ptr [edi + 8h]
        xor	ebp, ebp
        mov	dword ptr [esp + 10h], ebp
        lea	esi, [ecx + eax]
        lea	eax, [esp + 10h]
        lea	edx, [8*esi]
        push	edx
        push	eax
        call mem_allocate_005cfce4
        add	esp, 8h
        test	eax, eax
        je loc_006094a9
        test	ebx, ebx
        mov	dword ptr [edi + 4h], esi
        jle loc_0060945e
    loc_00609424:
        mov	edx, dword ptr [esp + 10h]
        lea	ecx, [8*ebp]
        lea	eax, [ecx + edx]
        test	eax, eax
        je loc_00609459
        mov	edx, dword ptr [edi + 0ch]
        mov	esi, 0fffffffch
        add	edx, ecx
        mov	ecx, dword ptr [edx]
        sub	edx, eax
        mov	dword ptr [eax], ecx
        lea	ecx, [eax + 4h]
        sub	esi, eax
    loc_0060944b:
        mov	al, byte ptr [edx + ecx]
        mov	byte ptr [ecx], al
        inc	ecx
        lea	eax, [esi + ecx]
        cmp	eax, 4h
        jl loc_0060944b
    loc_00609459:
        inc	ebp
        cmp	ebp, ebx
        jl loc_00609424
    loc_0060945e:
        mov	eax, dword ptr [edi + 0ch]
        test	eax, eax
        je loc_0060946e
        push	eax
        call mem_free_005cfccc
        add	esp, 4h
    loc_0060946e:
        mov	ecx, dword ptr [esp + 10h]
        mov	dword ptr [edi + 0ch], ecx
    loc_00609475:
        mov	ecx, dword ptr [edi + 0ch]
        lea	eax, [ecx + 8*ebx]
        test	eax, eax
        je loc_00609492
        mov	edx, dword ptr [esp + 1ch]
        add	eax, 4h
        mov	esi, dword ptr [edx]
        add	edx, 4h
        mov	dword ptr [eax - 4h], esi
        mov	edx, dword ptr [edx]
        mov	dword ptr [eax], edx
    loc_00609492:
        lea	eax, [ebx + 1h]
        mov	dword ptr [edi], eax
        pop	edi
        lea	ecx, [ecx + 8*eax - 8h]
        mov	eax, dword ptr [esp + 14h]
        pop	esi
        pop	ebp
        mov	dword ptr [eax], ecx
        pop	ebx
        pop	ecx
        ret	8h
    loc_006094a9:
        mov	edx, dword ptr [edi + 0ch]
        mov	eax, dword ptr [esp + 18h]
        pop	edi
        pop	esi
        lea	ecx, [edx + 8*ebx]
        pop	ebp
        mov	dword ptr [eax], ecx
        pop	ebx
        pop	ecx
        ret	8h
    }
}

#pragma runtime_checks("", restore)
}
