#include "pit_lane_query.h"
#include "track_initialization.h"
namespace nr::physics {
// Tail dispatch retains the caller's rewritten index word and raw ST0.
// Main 00536210.
__declspec(naked) void __thiscall PitLaneMap::distance_00536210(std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	esi
        cmp	eax, 07fffffffh
        mov	esi, ecx
        jne branch_00536228
        fld	dword ptr [track_constant_006ea478]
        pop	esi
        ret	04h
    branch_00536228:
        lea	ecx, [esp + 08h]
        push	ecx
        push	eax
        mov	ecx, esi
        call PitLaneMap::select_00536180
        lea	edx, [eax + 8*eax]
        lea	ecx, [eax + 2*edx]
        lea	ecx, [ecx + 2*ecx]
        lea	edx, [eax + 4*ecx]
        mov	eax, dword ptr [esi + 4*edx + 0ch]
        lea	ecx, [esi + 4*edx + 0ch]
        mov	edx, dword ptr [esp + 08h]
        pop	esi
        mov	dword ptr [esp + 04h], edx
        jmp	dword ptr [eax + 04h]
    }
}

// Main 00536280.
__declspec(naked) float* __thiscall PitLaneMap::entry_00536280(std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	esi
        cmp	eax, 07fffffffh
        mov	esi, ecx
        jne branch_0053629b
        mov	eax, dword ptr [esi + 08h]
        push	eax
        call PitLaneMap::special_entry_005362d0
        pop	esi
        ret	04h
    branch_0053629b:
        lea	ecx, [esp + 08h]
        push	ecx
        push	eax
        mov	ecx, esi
        call PitLaneMap::select_00536180
        lea	edx, [eax + 8*eax]
        lea	ecx, [eax + 2*edx]
        lea	ecx, [ecx + 2*ecx]
        lea	edx, [eax + 4*ecx]
        mov	eax, dword ptr [esi + 4*edx + 0ch]
        lea	ecx, [esi + 4*edx + 0ch]
        mov	edx, dword ptr [esp + 08h]
        pop	esi
        mov	dword ptr [esp + 04h], edx
        jmp	dword ptr [eax]
    }
}

// Main 005362D0.
__declspec(naked) float* __thiscall PitLaneMap::special_entry_005362d0(std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        test	eax, eax
        jge branch_005362db
        mov	eax, dword ptr [ecx + 08h]
    branch_005362db:
        lea	edx, [eax + 8*eax]
        lea	edx, [eax + 2*edx]
        lea	edx, [edx + 2*edx]
        lea	eax, [eax + 4*edx]
        lea	ecx, [ecx + 4*eax + 0ch]
        call PitLaneSegment::special_entry_00536010
        ret	04h
    }
}

}
