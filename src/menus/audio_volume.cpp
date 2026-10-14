#include "audio_backend_dispatch.h"
#include "../core/task_clock_math.h"

namespace nr2003::menus {

// Preserve the original x87 logarithm, status mask, and conversion.
__declspec(naked) std::int32_t __cdecl convert_audio_volume_006c3b70(float) {
    using nr2003::core::ftol_006c5018;
    __asm {
        fld dword ptr [esp + 4]
        fcomp qword ptr [audio_volume_threshold_006f3c68]
        fnstsw ax
        and eax, 4100h
        jnz volume_minimum
        fldlg2
        fld dword ptr [esp + 4]
        fyl2x
        fmul qword ptr [audio_volume_scale_006ee688]
        call ftol_006c5018
        test eax, eax
        jle volume_lower
        xor eax, eax
        ret
    volume_lower:
        cmp eax, 0ffffda8eh
        jge volume_done
    volume_minimum:
        mov eax, 0ffffda8eh
    volume_done:
        ret
    }
}

}
