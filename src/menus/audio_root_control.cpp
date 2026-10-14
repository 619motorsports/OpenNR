#include "audio_root.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

// Preserve the original x87 status tests and raw NaN copies.
__declspec(naked) void __fastcall set_audio_root_gain_004f33f0(AudioRoot*, void*, float) {
    using nr::physics::track_zero_006ea454;
    using nr::physics::track_one_006e97d8;
    __asm {
        fld dword ptr [esp + 4]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp gain_upper
        mov dword ptr [ecx + 0ch], 0
        ret 4
    gain_upper:
        fld dword ptr [esp + 4]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 4100h
        jnz gain_copy
        mov dword ptr [ecx + 0ch], 3f800000h
        ret 4
    gain_copy:
        mov eax, [esp + 4]
        mov [ecx + 0ch], eax
        ret 4
    }
}

__declspec(naked) void __fastcall set_audio_root_offset_004f3440(AudioRoot*, void*, float) {
    using nr::physics::track_zero_006ea454;
    __asm {
        fld dword ptr [esp + 4]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp offset_copy
        mov dword ptr [ecx + 10h], 0
        ret 4
    offset_copy:
        mov eax, [esp + 4]
        mov [ecx + 10h], eax
        ret 4
    }
}

}
