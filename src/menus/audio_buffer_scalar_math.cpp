#include "audio_buffer_layout.h"
#include "../core/task_clock_math.h"
#include "../physics/track_initialization.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

using nr2003::core::ftol_006c5018;
using nr::physics::track_constant_006e9808;
using nr::physics::track_constant_006ea4b0;
using nr::physics::track_one_006e97d8;

__declspec(naked) std::uint32_t __cdecl convert_audio_rate_006c3b30(float) {
    __asm {
        fld dword ptr [esp + 4]
        fcomp qword ptr [track_constant_006e9808]
        xor ecx, ecx
        fnstsw ax
        test ah, 44h
        jnp rate_clamp
        fld dword ptr [esp + 4]
        fmul dword ptr [audio_rate_scale_006ff9c8]
        call ftol_006c5018
        mov ecx, dword ptr [audio_min_rate_0075ca34]
        cmp eax, ecx
        jb rate_clamp
        mov ecx, dword ptr [audio_max_rate_0075ca38]
        cmp eax, ecx
        jbe rate_done
    rate_clamp:
        mov eax, ecx
    rate_done:
        ret
    }
}

__declspec(naked) std::int32_t __cdecl convert_audio_pan_006c3bb0(float) {
    __asm {
        fld dword ptr [esp + 4]
        fcomp qword ptr [track_constant_006ea4b0]
        fnstsw ax
        test ah, 5
        jnp pan_convert
        fld dword ptr [esp + 4]
        fcomp qword ptr [track_constant_006ea4b0]
        fnstsw ax
        and eax, 4100h
        je pan_convert
        xor eax, eax
        ret
    pan_convert:
        fld dword ptr [esp + 4]
        fmul dword ptr [audio_pan_scale_006f5214]
        call ftol_006c5018
        cmp eax, 0ffffd8f0h
        jge pan_upper
        mov eax, 0ffffd8f0h
        ret
    pan_upper:
        cmp eax, 2710h
        jle pan_done
        mov eax, 2710h
    pan_done:
        ret
    }
}

__declspec(naked) float __fastcall audio_buffer_relative_rate_004f4330(void*) {
    __asm {
        push ecx
        mov eax, dword ptr [ecx + 0ch]
        push eax
        call convert_audio_rate_006c3b30
        add esp, 4
        // The original store retains its zero displacement byte.
        _emit 089h
        _emit 044h
        _emit 024h
        _emit 000h
        test eax, eax
        jne relative_convert
        fld dword ptr [track_one_006e97d8]
        pop ecx
        ret
    relative_convert:
        _emit 0dbh
        _emit 044h
        _emit 024h
        _emit 000h
        fmul dword ptr [audio_relative_rate_scale_006f39f0]
        pop ecx
        ret
    }
}

}
