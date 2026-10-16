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

// NR2003.exe 005BEAC0, 45 bytes. The bounds are signed integer words, not floats.
__declspec(noinline) std::int32_t __cdecl pack_track_reset_value_005beac0(const void* descriptor, float value) {
    std::int32_t packed;
    __asm {
        mov esi, descriptor
        fld value
        fmul dword ptr [esi]
        fld1
        fpatan
        fmul dword ptr [esi + 4]
        call ftol_006c5018
        mov packed, eax
    }
    const auto lower = track_reset_field<std::int32_t>(descriptor, 0x10);
    if (packed < lower) return lower;
    const auto upper = track_reset_field<std::int32_t>(descriptor, 0x14);
    return packed > upper ? upper : packed;
}
}
