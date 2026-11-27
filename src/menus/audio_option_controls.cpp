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

// Preserve both x87 status tests and the raw final scalar copy.
__declspec(naked) void __cdecl set_audio_volume_004f37c0(float) {
    using nr::physics::track_zero_006ea454;
    using nr::physics::track_one_006e97d8;
    __asm {
        fld dword ptr [esp + 4]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp volume_upper
        mov dword ptr [audio_volume_00748504], 0
        ret
    volume_upper:
        fld dword ptr [esp + 4]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 4100h
        jnz volume_copy
        mov dword ptr [audio_volume_00748504], 3f800000h
        ret
    volume_copy:
        mov eax, [esp + 4]
        mov [audio_volume_00748504], eax
        ret
    }
}

}
