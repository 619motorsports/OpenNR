#include "startup_video.h"
#include "../core/crt_c_initializers.h"
#include "../core/crt_formatted_output.h"

namespace nr2003::graphics {

using nr2003::core::crt_multiply_006c69f0;
using nr2003::core::crt_unsigned_divide64_006c6980;

// NR2003.exe 4E8190..4E8268; native paths remain unrun.
__declspec(naked) std::int32_t __cdecl pace_startup_video_004e8190(std::int32_t) {
    __asm {
        mov eax, dword ptr [startup_video_frequency_ready_00986d00]
        sub esp, 010h
        test eax, eax
        jne loc_4e81b1
        push OFFSET startup_video_frequency_00748408
        mov dword ptr [startup_video_frequency_ready_00986d00], 01h
        call dword ptr [QueryPerformanceFrequency]
    loc_4e81b1:
        mov eax, dword ptr [startup_video_pending_00986cf8]
        mov edx, dword ptr [startup_video_compensation_00986cfc]
        push esi
        mov esi, dword ptr [esp + 018h]
        add eax, esi
        mov dword ptr [startup_video_pending_00986cf8], eax
        sub eax, edx
        cmp eax, 03e8h
        jle loc_4e8264
        mov esi, dword ptr [QueryPerformanceCounter]
        mov dword ptr [startup_video_pending_00986cf8], eax
        lea eax, [esp + 0ch]
        push eax
        call esi
        mov ecx, dword ptr [startup_video_pending_00986cf8]
        mov eax, 010624dd3h
        imul ecx
        sar edx, 06h
        mov ecx, edx
        shr ecx, 01fh
        add edx, ecx
        push edx
        call dword ptr [Sleep]
        lea edx, [esp + 04h]
        push edx
        call esi
        mov eax, dword ptr [esp + 04h]
        mov ecx, dword ptr [esp + 0ch]
        mov esi, dword ptr [esp + 010h]
        sub eax, ecx
        mov ecx, dword ptr [esp + 08h]
        push 00h
        sbb ecx, esi
        push 0f4240h
        push ecx
        push eax
        call crt_multiply_006c69f0
        mov ecx, dword ptr [startup_video_frequency_00748408+4]
        push ecx
        mov ecx, dword ptr [startup_video_frequency_00748408]
        push ecx
        push edx
        push eax
        call crt_unsigned_divide64_006c6980
        mov ecx, dword ptr [startup_video_pending_00986cf8]
        mov dword ptr [esp + 08h], edx
        sub eax, ecx
        mov dword ptr [startup_video_compensation_00986cfc], eax
        mov eax, ecx
        cdq
        mov ecx, 03e8h
        idiv ecx
        mov dword ptr [startup_video_pending_00986cf8], edx
    loc_4e8264:
        pop esi
        add esp, 010h
        ret
    }
}

}
