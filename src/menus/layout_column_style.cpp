#include "layout_column_style.h"
#include "layout_column_selection.h"

namespace nr2003::menus {
// Indexed style packets and source overlaps expose the original stack words.
__declspec(naked) std::uint32_t __fastcall set_column_style_00608840(void*, void*, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        sub	esp, 010h
        xor	eax, eax
        push	esi
        mov	esi, ecx
        mov	dword ptr [esp + 04h], 0ffffffffh
        mov	dword ptr [esp + 08h], eax
        mov	dword ptr [esp + 0ch], 0ffffffffh
        mov	dword ptr [esp + 010h], eax
        call column_selection_enabled_00608c60
        dec	eax
        je	loc_0060887b
        dec	eax
        jne	loc_00608883
        mov	eax, dword ptr [esp + 020h]
        mov	cl, 01h
        mov	byte ptr [esp + eax + 08h], cl
        mov	byte ptr [esp + eax + 010h], cl
        jmp	loc_00608883
    loc_0060887b:
        mov	eax, dword ptr [esp + 020h]
        mov	dword ptr [esp + 04h], eax
    loc_00608883:
        mov	eax, dword ptr [esp + 018h]
        cmp	eax, -01h
        jle	loc_0060889f
        mov	edx, dword ptr [esi + 01b6h]
        lea	ecx, [esp + 04h]
        push	ecx
        push	eax
        mov	ecx, dword ptr [edx]
        call set_column_row_style_00607f90
    loc_0060889f:
        mov	eax, dword ptr [esp + 01ch]
        cmp	eax, -01h
        jle	loc_006088bb
        mov	edx, dword ptr [esi + 01b6h]
        lea	ecx, [esp + 0ch]
        push	ecx
        push	eax
        mov	ecx, dword ptr [edx]
        call set_column_column_style_00608050
    loc_006088bb:
        pop	esi
        add	esp, 010h
        ret	0ch
    }
}
__declspec(naked) std::uint32_t __fastcall set_column_row_style_00607f90(void*, void*, std::int32_t, const void*) {
    __asm {
        sub	esp, 08h
        push	ebp
        mov	ebp, ecx
        mov	ecx, dword ptr [esp + 010h]
        push	esi
        mov	eax, dword ptr [ebp + 067h]
        test	ecx, ecx
        jle	loc_00607fb4
        mov	edx, dword ptr [ebp + 05bh]
        mov	esi, eax
        lea	edx, [esi + 8*edx]
    loc_00607faa:
        cmp	eax, edx
        je	loc_00607fb1
        add	eax, 08h
    loc_00607fb1:
        dec	ecx
        jne	loc_00607faa
    loc_00607fb4:
        mov	ecx, dword ptr [ebp + 05bh]
        mov	edx, dword ptr [ebp + 067h]
        lea	ecx, [edx + 8*ecx]
        cmp	eax, ecx
        je	loc_00608040
        mov	esi, dword ptr [esp + 018h]
        mov	edx, dword ptr [eax]
        mov	byte ptr [esp + 0bh], 01h
        mov	ecx, dword ptr [esi]
        cmp	ecx, edx
        mov	dword ptr [esp + 0ch], ecx
        je	loc_00607fdb
        mov	byte ptr [esp + 0bh], 00h
    loc_00607fdb:
        push	ebx
        push	edi
        mov	edi, eax
        lea	ecx, [esi + 04h]
        sub	edi, esi
        mov	edx, ecx
        mov	dword ptr [esp + 020h], edi
        mov	edi, 0fffffffch
        sub	edi, esi
    loc_00607ff1:
        mov	esi, dword ptr [esp + 020h]
        mov	bl, byte ptr [edx]
        cmp	bl, byte ptr [esi + edx]
        je	loc_00608001
        mov	byte ptr [esp + 013h], 00h
    loc_00608001:
        inc	edx
        lea	esi, [edi + edx]
        cmp	esi, 04h
        jl	loc_00607ff1
        mov	dl, byte ptr [esp + 013h]
        pop	edi
        test	dl, dl
        pop	ebx
        jne	loc_00608040
        mov	edx, dword ptr [esp + 0ch]
        mov	ecx, dword ptr [ecx]
        mov	dword ptr [eax], edx
        add	eax, 04h
        mov	dword ptr [eax], ecx
        mov	eax, dword ptr [ebp + 07bh]
        mov	ecx, dword ptr [esp + 014h]
        cmp	ecx, eax
        jl	loc_00608040
        mov	edx, dword ptr [ebp + 083h]
        add	edx, eax
        cmp	ecx, edx
        jge	loc_00608040
        mov	eax, dword ptr [ebp]
        mov	ecx, ebp
        call	dword ptr [eax + 08h]
    loc_00608040:
        pop	esi
        pop	ebp
        add	esp, 08h
        ret	08h
    }
}
__declspec(naked) std::uint32_t __fastcall set_column_column_style_00608050(void*, void*, std::int32_t, const void*) {
    __asm {
        sub	esp, 08h
        push	ebp
        mov	ebp, ecx
        mov	ecx, dword ptr [esp + 010h]
        push	esi
        mov	eax, dword ptr [ebp + 077h]
        test	ecx, ecx
        jle	loc_00608074
        mov	edx, dword ptr [ebp + 06bh]
        mov	esi, eax
        lea	edx, [esi + 8*edx]
    loc_0060806a:
        cmp	eax, edx
        je	loc_00608071
        add	eax, 08h
    loc_00608071:
        dec	ecx
        jne	loc_0060806a
    loc_00608074:
        mov	ecx, dword ptr [ebp + 06bh]
        mov	edx, dword ptr [ebp + 077h]
        lea	ecx, [edx + 8*ecx]
        cmp	eax, ecx
        je	loc_00608100
        mov	esi, dword ptr [esp + 018h]
        mov	edx, dword ptr [eax]
        mov	byte ptr [esp + 0bh], 01h
        mov	ecx, dword ptr [esi]
        cmp	ecx, edx
        mov	dword ptr [esp + 0ch], ecx
        je	loc_0060809b
        mov	byte ptr [esp + 0bh], 00h
    loc_0060809b:
        push	ebx
        push	edi
        mov	edi, eax
        lea	ecx, [esi + 04h]
        sub	edi, esi
        mov	edx, ecx
        mov	dword ptr [esp + 020h], edi
        mov	edi, 0fffffffch
        sub	edi, esi
    loc_006080b1:
        mov	esi, dword ptr [esp + 020h]
        mov	bl, byte ptr [edx]
        cmp	bl, byte ptr [esi + edx]
        je	loc_006080c1
        mov	byte ptr [esp + 013h], 00h
    loc_006080c1:
        inc	edx
        lea	esi, [edi + edx]
        cmp	esi, 04h
        jl	loc_006080b1
        mov	dl, byte ptr [esp + 013h]
        pop	edi
        test	dl, dl
        pop	ebx
        jne	loc_00608100
        mov	edx, dword ptr [esp + 0ch]
        mov	ecx, dword ptr [ecx]
        mov	dword ptr [eax], edx
        add	eax, 04h
        mov	dword ptr [eax], ecx
        mov	eax, dword ptr [ebp + 07bh]
        mov	ecx, dword ptr [esp + 014h]
        cmp	ecx, eax
        jl	loc_00608100
        mov	edx, dword ptr [ebp + 083h]
        add	edx, eax
        cmp	ecx, edx
        jge	loc_00608100
        mov	eax, dword ptr [ebp]
        mov	ecx, ebp
        call	dword ptr [eax + 08h]
    loc_00608100:
        pop	esi
        pop	ebp
        add	esp, 08h
        ret	08h
    }
}
}
