#include "game_server_track_reset_providers.h"

namespace nr2003::core {
// NR2003.exe 00516DFA, 15 bytes. The tail call consumes ST0 and retains EDX:EAX.
__declspec(naked) std::uint32_t __cdecl quantize_track_reset_position_00516dfa(float) {
    __asm {
        fld dword ptr [nr::physics::track_float_00bad910]
        fmul dword ptr [esp + 4]
        jmp ftol_006c5018
    }
}

// Main 005BEAC0, 45 bytes. Keep native pending arguments and x87 operands.
__declspec(naked) std::int32_t __cdecl pack_track_reset_value_005beac0(const void*, float) {
    __asm {
        fld	dword ptr [esp + 08h]
        push	esi
        mov	esi, dword ptr [esp + 08h]
        fmul	dword ptr [esi]
        fld1
        fpatan
        fmul	dword ptr [esi + 04h]
        call ftol_006c5018
        mov	ecx, dword ptr [esi + 010h]
        cmp	eax, ecx
        jge loc_005beae2
        mov	eax, ecx
        pop	esi
        ret
    loc_005beae2:
        mov	esi, dword ptr [esi + 014h]
        cmp	eax, esi
        jle loc_005beaeb
        mov	eax, esi
    loc_005beaeb:
        pop	esi
        ret
    }
}
}
