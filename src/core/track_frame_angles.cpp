#include "game_server_track_extended.h"

namespace nr2003::core {
using nr::physics::track_link_constant_006ef4c8;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;

// NR2003.exe 005F74C0, 171 bytes. EAX includes the original partial AX status write.
__declspec(noinline) std::uint32_t __cdecl extract_track_frame_angles_005f74c0(void*, void*, void*, const void*) {
    struct Capture { volatile std::uint32_t* incoming; void* first; void* second; const void* frame; } volatile saved;
    std::uint16_t status;
    __asm {
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        mov ecx, [eax + 0ch]
        mov saved.frame, ecx
        mov edx, [eax]
        mov saved.first, edx
        mov eax, [eax + 4]
        mov saved.second, eax
        fld dword ptr [ecx + 0ch]
        fld dword ptr [ecx]
        fpatan
        fstp dword ptr [edx]
        fld dword ptr [ecx + 0ch]
        fld dword ptr [ecx]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fsqrt
        fstp st(2)
        fstp st(0)
        fld dword ptr [ecx + 018h]
        fchs
        fld st(1)
        fpatan
        fstp dword ptr [eax]
        fcom qword ptr [track_link_constant_006ef4c8]
        fnstsw ax
        mov status, ax
    }
    const auto gate = (status >> 8) & 5u;
    if (gate == 0 || gate == 5) {
        __asm {
            mov ecx, saved.frame
            fdivr dword ptr [track_one_006e97d8]
            fld st(0)
            fmul dword ptr [ecx + 0ch]
            fchs
            fxch st(1)
            fmul dword ptr [ecx]
            fld st(0)
            fmul dword ptr [ecx + 014h]
            fld st(2)
            fmul dword ptr [ecx + 8]
            faddp st(1), st(0)
            fchs
            fxch st(1)
            fmul dword ptr [ecx + 010h]
            fxch st(2)
            fmul dword ptr [ecx + 4]
            mov ecx, saved.incoming
            mov ecx, [ecx + 8]
            faddp st(2), st(0)
            fxch st(1)
            fpatan
            fstp dword ptr [ecx]
        }
        return (reinterpret_cast<std::uint32_t>(saved.second) & 0xFFFF0000u) | status;
    }
    void* third;
    __asm {
        mov ecx, saved.frame
        mov edx, saved.first
        fstp st(0)
        fld dword ptr [ecx + 014h]
        fld dword ptr [ecx + 8]
        fpatan
        fsubr dword ptr [edx]
        mov eax, saved.incoming
        mov edx, [eax + 8]
        mov third, edx
        fld st(0)
        fstp dword ptr [edx]
        fld dword ptr [ecx + 018h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov edx, third
            fld dword ptr [track_frame_angle_006f4a4c]
            fsub st(0), st(1)
            fstp dword ptr [edx]
        }
    }
    __asm fstp st(0)
    return status & 0x4100u;
}
}
