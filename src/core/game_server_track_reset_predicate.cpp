#include "game_server_track_reset_providers.h"

namespace nr2003::core {
// NR2003.exe 0052E210, 65 bytes.
__declspec(noinline) std::uint32_t __thiscall TrackResetModelPredicate::flags_0052e210() {
    std::uint16_t status;
    __asm {
        mov ecx, this
        fld dword ptr [ecx + 01b40h]
        fcomp dword ptr [nr::physics::track_half_006ea44c]
        fnstsw ax
        mov status, ax
    }
    std::uint32_t flags = (status & 0x4100u) == 0 ? 1u : 0u;
    if (track_reset_field<std::int32_t>(this, 0x1B22) > 0) return flags | 3u;
    __asm {
        mov ecx, this
        fild dword ptr [ecx + 01b0eh]
        fcomp dword ptr [track_response_baseline_006ee5e0]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x4100u) == 0 ? flags | 3u : flags;
}
}
