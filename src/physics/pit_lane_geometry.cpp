#include "pit_lane_query.h"
#include "track_frame.h"
#include "track_coordinates.h"
#include "track_edges.h"
namespace nr::physics {
namespace {
const float pit_upper_006f5350 = 3.5f;
const float pit_lower_006f534c = -3.5f;
}
// Keep the 88-byte state copy, pending arguments and original argument stores.
// Separate FCOS/FSIN paths preserve the native operation and store order.
// Main 00536660.
__declspec(naked) std::uint8_t __thiscall PitLaneMap::contains_00536660(void*, std::int32_t, std::uint8_t*) {
    __asm {
        mov	eax, dword ptr [esp + 0ch]
        push	esi
        push	eax
        mov	eax, dword ptr [esp + 010h]
        push	eax
        push	eax
        mov	esi, ecx
        call PitLaneMap::entry_00536280
        mov	ecx, dword ptr [esp + 010h]
        push	eax
        push	ecx
        mov	ecx, esi
        call PitLaneMap::contains_entry_00536760
        pop	esi
        ret	0ch
    }
}

// Main 00536760.
__declspec(naked) std::uint8_t __thiscall PitLaneMap::contains_entry_00536760(void*, const float*, std::int32_t, std::uint8_t*) {
    __asm {
        sub	esp, 058h
        push	ebx
        mov	ebx, dword ptr [esp + 060h]
        push	ebp
        push	esi
        test	ebx, ebx
        push	edi
        mov	ebp, ecx
        je branch_005368aa
        mov	eax, dword ptr [esp + 074h]
        test	eax, eax
        jl branch_00536838
        cmp	dword ptr [ebx + 050h], 04h
        jne branch_005368aa
        mov	ecx, 016h
        mov	esi, ebx
        lea	edi, [esp + 010h]
        push	00h
        rep movsd
        mov	esi, dword ptr [esp + 074h]
        lea	edx, [esp + 014h]
        mov	eax, dword ptr [esi + 04h]
        mov	ecx, dword ptr [esi]
        push	eax
        push	ecx
        push	edx
        call calculate_track_frame_005f5960
        fld	dword ptr [esp + 058h]
        fld	dword ptr [esp + 054h]
        fpatan
        mov	eax, dword ptr [esp + 084h]
        add	esp, 010h
        mov	ecx, ebp
        push	eax
        fadd	dword ptr [esi + 08h]
        fld	st(0)
        fcos
        fstp	dword ptr [esp + 070h]
        fsin
        fstp	dword ptr [esp + 074h]
        call PitLaneMap::distance_00536210
        fsub	dword ptr [track_five_006ea514]
        fsubr	dword ptr [pit_upper_006f5350]
        fst	dword ptr [esp + 074h]
        fcomp	dword ptr [pit_lower_006f534c]
        fnstsw	ax
        and	eax, 04100h
        jne branch_00536803
        mov	dword ptr [esp + 074h], 0c0600000h
    branch_00536803:
        mov	ecx, dword ptr [esp + 078h]
        mov	edx, dword ptr [esp + 074h]
        mov	eax, dword ptr [esp + 070h]
        push	ecx
        mov	ecx, dword ptr [esp + 070h]
        push	041a00000h
        push	edx
        push	040600000h
        push	eax
        lea	edx, [esp + 024h]
        push	ecx
        push	edx
        push	ebx
        mov	ecx, ebp
        call PitLaneMap::rectangle_005368c0
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 058h
        ret	010h
    branch_00536838:
        mov	ecx, 016h
        mov	esi, ebx
        lea	edi, [esp + 010h]
        push	00h
        rep movsd
        mov	esi, dword ptr [esp + 074h]
        lea	edx, [esp + 014h]
        mov	eax, dword ptr [esi + 04h]
        mov	ecx, dword ptr [esi]
        push	eax
        push	ecx
        push	edx
        call calculate_track_frame_005f5960
        fld	dword ptr [esp + 058h]
        fld	dword ptr [esp + 054h]
        fpatan
        mov	eax, dword ptr [esp + 088h]
        add	esp, 010h
        lea	ecx, [esp + 010h]
        push	eax
        push	040400000h
        push	0c0600000h
        push	040600000h
        sub	esp, 08h
        fadd	dword ptr [esi + 08h]
        fld	st(0)
        fsin
        fstp	dword ptr [esp + 04h]
        fcos
        fstp	dword ptr [esp]
        push	ecx
        push	ebx
        mov	ecx, ebp
        call PitLaneMap::rectangle_005368c0
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 058h
        ret	010h
    branch_005368aa:
        pop	edi
        pop	esi
        pop	ebp
        xor	al, al
        pop	ebx
        add	esp, 058h
        ret	010h
    }
}

// Main 005368C0.
__declspec(naked) std::uint8_t __thiscall PitLaneMap::rectangle_005368c0(void*, const void*, float, float, float, float, float, std::uint8_t*) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        mov	ecx, dword ptr [esp + 08h]
        fld	dword ptr [eax]
        fsub	dword ptr [ecx]
        fstp	dword ptr [esp + 08h]
        fld	dword ptr [eax + 04h]
        fsub	dword ptr [ecx + 04h]
        fstp	dword ptr [esp + 04h]
        fld	dword ptr [esp + 08h]
        fmul	dword ptr [esp + 0ch]
        fld	dword ptr [esp + 04h]
        fmul	dword ptr [esp + 010h]
        faddp	st(1), st(0)
        fcom	dword ptr [esp + 014h]
        fnstsw	ax
        test	ah, 05h
        jp branch_00536944
        fcomp	dword ptr [esp + 018h]
        fnstsw	ax
        and	eax, 04100h
        jne branch_00536946
        mov	eax, dword ptr [esp + 020h]
        test	eax, eax
        je branch_0053690f
        mov	byte ptr [eax], 01h
    branch_0053690f:
        fld	dword ptr [esp + 04h]
        fmul	dword ptr [esp + 0ch]
        fld	dword ptr [esp + 08h]
        fmul	dword ptr [esp + 010h]
        fsubp	st(1), st(0)
        fcom	dword ptr [esp + 01ch]
        fnstsw	ax
        test	ah, 05h
        jp branch_00536956
        fld	dword ptr [esp + 01ch]
        fchs
        fxch	st(1)
        fcompp
        fnstsw	ax
        and	eax, 04100h
        jne branch_00536958
        mov	al, 01h
        ret	020h
    branch_00536944:
        fstp	st(0)
    branch_00536946:
        mov	eax, dword ptr [esp + 020h]
        test	eax, eax
        je branch_00536958
        mov	byte ptr [eax], 00h
        xor	al, al
        ret	020h
    branch_00536956:
        fstp	st(0)
    branch_00536958:
        xor	al, al
        ret	020h
    }
}

// Main 00536960.
__declspec(naked) std::uint32_t __thiscall PitLaneMap::slow_entry_00536960(void*, std::int32_t) {
    __asm {
        mov	edx, dword ptr [esp + 04h]
        fld	dword ptr [edx + 014h]
        fld	dword ptr [edx + 010h]
        fld	dword ptr [edx + 0ch]
        fld	st(0)
        fmul	st(0), st(1)
        fld	st(2)
        fmul	st(0), st(3)
        faddp	st(1), st(0)
        fld	st(3)
        fmul	st(0), st(4)
        faddp	st(1), st(0)
        fcomp	dword ptr [track_edge_constant_006f3e2c]
        fstp	st(0)
        fnstsw	ax
        fstp	st(0)
        test	ah, 05h
        fstp	st(0)
        jp branch_005369a9
        mov	eax, dword ptr [esp + 08h]
        push	00h
        push	eax
        push	edx
        call PitLaneMap::contains_00536660
        test	al, al
        je branch_005369a9
        mov	eax, 01h
        ret	08h
    branch_005369a9:
        xor	eax, eax
        ret	08h
    }
}

}
