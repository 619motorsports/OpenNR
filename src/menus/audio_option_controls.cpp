#include "audio_startup.h"
#include "audio_backend_dispatch.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

std::int32_t __cdecl set_audio_selection_00453210(std::int32_t value) {
    if (value > 2) value = 2;
    else if (value < 0) value = 0;
    audio_selection_007325a4 = value;
    return value;
}

#pragma optimize("y", on)
__declspec(noinline) void __cdecl set_audio_flag_004548d0(std::uint32_t value) {
    audio_flag_0089e458 = static_cast<std::uint8_t>(value);
}

__declspec(noinline) void __cdecl set_audio_flag_004548e0(std::uint32_t value) {
    audio_flag_008a1a44 = static_cast<std::uint8_t>(value);
}
#pragma optimize("y", off)

// Keep x87 status-word comparisons; C++ float comparisons compile to SSE here.
__declspec(noinline) void __cdecl set_audio_volume_004f37c0(float value) {
    unsigned short status;
    const float* p_bound = &nr::physics::track_zero_006ea454;
    __asm {
        fld dword ptr [value]
        mov eax, p_bound
        fcomp dword ptr [eax]
        fnstsw ax
        mov status, ax
    }
    const unsigned short lower_flags = status & 0x0500u;
    if (lower_flags == 0x0100u || lower_flags == 0x0400u) {
        audio_volume_00748504 = 0.0f;
        return;
    }

    p_bound = &nr::physics::track_one_006e97d8;
    __asm {
        fld dword ptr [value]
        mov eax, p_bound
        fcomp dword ptr [eax]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0) {
        audio_volume_00748504 = 1.0f;
        return;
    }
    audio_volume_00748504 = value;
}

}
