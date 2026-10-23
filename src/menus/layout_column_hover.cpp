#include "layout_column_hover.h"
#include "layout_column_selection.h"
#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "view_manager_pump.h"
#include "core/task_state_exchange.h"

namespace nr2003::menus {
// Native iterator homes, signed division, callback frames, and final tails are observable.
__declspec(naked) std::uint32_t __fastcall update_column_hover_00608980(void*, void*) {
    __asm {
        push	esi
        push	edi
        mov	esi, ecx
        call column_selection_enabled_00608c60
        test	eax, eax
        je loc_00608a00
        mov	eax, dword ptr [esi + 01b6h]
        mov	ecx, offset core::game_foreground_view_00f75168
        mov	edi, dword ptr [eax]
        call scaled_pointer_y_00619af0
        push	eax
        mov	ecx, edi
        call column_row_at_y_006085f0
        mov	edx, dword ptr [edi + 07bh]
        mov	ecx, dword ptr [esi + 01bbh]
        add	eax, edx
        cmp	eax, ecx
        je loc_006089c9
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        mov	dword ptr [esi + 01bbh], eax
        mov	dword ptr [edi + 08fh], eax
        call	dword ptr [edx + 070h]
    loc_006089c9:
        mov	eax, dword ptr [esi + 01b6h]
        mov	ecx, offset core::game_foreground_view_00f75168
        mov	edi, dword ptr [eax]
        call scaled_pointer_x_00619ab0
        push	eax
        mov	ecx, edi
        call column_at_x_00608610
        cmp	eax, dword ptr [esi + 01bfh]
        je loc_00608a00
        mov	edx, dword ptr [esi]
        mov	dword ptr [edi + 093h], eax
        mov	dword ptr [esi + 01bfh], eax
        mov	ecx, esi
        pop	edi
        pop	esi
        jmp	dword ptr [edx + 070h]
    loc_00608a00:
        pop	edi
        pop	esi
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall clear_column_hover_00608a10(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        call column_selection_enabled_00608c60
        test	eax, eax
        je loc_00608a59
        mov	eax, dword ptr [esi + 01bbh]
        or	ecx, -01h
        cmp	eax, ecx
        jne loc_00608a31
        cmp	dword ptr [esi + 01bfh], ecx
        je loc_00608a59
    loc_00608a31:
        mov	eax, dword ptr [esi + 01b6h]
        mov	edx, dword ptr [esi]
        mov	dword ptr [esi + 01bbh], ecx
        mov	dword ptr [esi + 01bfh], ecx
        mov	eax, dword ptr [eax]
        mov	dword ptr [eax + 08fh], ecx
        mov	dword ptr [eax + 093h], ecx
        mov	ecx, esi
        pop	esi
        jmp	dword ptr [edx + 070h]
    loc_00608a59:
        pop	esi
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall column_row_at_y_006085f0(void*, void*, std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	edx, dword ptr [ecx + 0ch]
        sub	eax, edx
        sub	eax, 03h
        cdq
        idiv	dword ptr [ecx + 087h]
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall column_at_x_00608610(void*, void*, std::int32_t) {
    __asm {
        sub	esp, 01ch
        push	ebx
        push	ebp
        push	esi
        push	edi
        mov	edi, ecx
        lea	eax, [esp + 018h]
        push	eax
        lea	esi, [edi + 047h]
        mov	ecx, esi
        call column_tree_begin_006094d0
        mov	ebx, dword ptr [eax]
        lea	ecx, [esp + 014h]
        push	ecx
        mov	ecx, esi
        call column_tree_end_00609500
        mov	eax, dword ptr [eax]
        xor	ebp, ebp
        cmp	ebx, eax
        mov	dword ptr [esp + 014h], eax
        mov	dword ptr [esp + 010h], ebp
        je loc_006086c2
    loc_00608646:
        mov	esi, dword ptr [ebx + 014h]
        xor	edx, edx
        mov	dword ptr [esp + 028h], edx
        xor	ecx, ecx
        mov	edx, dword ptr [esi + 08h]
        xor	eax, eax
        mov	dword ptr [esp + 020h], eax
        sub	edx, ecx
        mov	eax, ebp
        je loc_0060868b
        dec	edx
        je loc_0060867d
        dec	edx
        jne loc_0060869c
        mov	eax, dword ptr [esi]
        mov	esi, dword ptr [esi + 04h]
        cdq
        sub	eax, edx
        mov	edx, dword ptr [edi + 08h]
        sar	eax, 1
        mov	ecx, edx
        sub	ecx, eax
        add	ecx, esi
        add	edx, esi
        jmp loc_00608698
    loc_0060867d:
        mov	edx, dword ptr [edi + 08h]
        mov	eax, dword ptr [esi + 04h]
        mov	ecx, edx
        sub	ecx, dword ptr [esi]
        add	ecx, eax
        jmp loc_00608698
    loc_0060868b:
        mov	eax, dword ptr [esi + 04h]
        mov	edx, dword ptr [edi + 08h]
        lea	ecx, [edx + eax]
        add	edx, eax
        mov	eax, dword ptr [esi]
    loc_00608698:
        lea	eax, [edx + eax - 01h]
    loc_0060869c:
        mov	edx, dword ptr [esp + 030h]
        cmp	edx, ecx
        jl loc_006086a8
        cmp	edx, eax
        jle loc_006086cf
    loc_006086a8:
        mov	ecx, ebx
        call bff_successor_0045b280
        mov	ecx, dword ptr [esp + 010h]
        mov	ebx, eax
        mov	eax, dword ptr [esp + 014h]
        inc	ecx
        cmp	ebx, eax
        mov	dword ptr [esp + 010h], ecx
        jne loc_00608646
    loc_006086c2:
        pop	edi
        pop	esi
        pop	ebp
        or	eax, -01h
        pop	ebx
        add	esp, 01ch
        ret	04h
    loc_006086cf:
        mov	eax, dword ptr [esp + 010h]
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 01ch
        ret	04h
    }
}
__declspec(naked) std::uint32_t __fastcall column_tree_begin_006094d0(void*, void*, void**) {
    __asm {
        mov	eax, dword ptr [ecx + 0ch]
        test	eax, eax
        je loc_006094f2
        mov	ecx, eax
        mov	eax, dword ptr [ecx + 08h]
        test	eax, eax
        je loc_006094f5
    loc_006094e0:
        mov	ecx, eax
        mov	eax, dword ptr [ecx + 08h]
        test	eax, eax
        jne loc_006094e0
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [eax], ecx
        ret	04h
    loc_006094f2:
        add	ecx, 04h
    loc_006094f5:
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [eax], ecx
        ret	04h
    }
}
}

