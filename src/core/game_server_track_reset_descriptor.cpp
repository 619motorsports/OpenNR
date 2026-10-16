#include "game_server_track_reset_startup.h"

namespace nr2003::core {
// NR2003.exe 005BEA40, 118 bytes. The fifth incoming word also stores the upper bound.
__declspec(noinline) void __cdecl initialize_track_reset_descriptor_005bea40(
    void*, float, float, std::uint32_t, std::uint32_t) {
    struct Capture {
        volatile std::uint32_t* incoming;
        void* descriptor;
        std::uint32_t shifted;
        std::uint32_t upper;
        std::uint32_t lower;
        std::uint8_t sign;
    } volatile saved;
    __asm {
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        fld dword ptr [eax + 4]
        fsqrt
        fdivr qword ptr [nr::physics::track_constant_006e9808]
        call crt_x87_acos_006c72b0
        fld st(0)
        fptan
    }
    saved.sign = *reinterpret_cast<volatile std::uint8_t*>(saved.incoming + 4);
    const auto bits = saved.incoming[3];
    saved.shifted = 1u << ((bits - static_cast<std::uint32_t>(saved.sign != 0)) & 31u);
    saved.descriptor = reinterpret_cast<void*>(saved.incoming[0]);
    saved.upper = saved.shifted - 1u;
    saved.incoming[4] = saved.upper;
    track_reset_field<std::uint32_t>(saved.descriptor, 0x14) = saved.upper;
    __asm fstp st(0)
    saved.lower = saved.sign ? 0u - saved.upper : 0u;
    __asm {
        mov eax, saved.incoming
        fld dword ptr [eax + 8]
        fdivr st(0), st(1)
    }
    track_reset_field<std::uint32_t>(saved.descriptor, 0x10) = saved.lower;
    __asm {
        mov ecx, saved.descriptor
        fstp dword ptr [ecx]
        mov eax, saved.incoming
        fild dword ptr [eax + 010h]
        fld dword ptr [nr::physics::track_half_006ea44c]
        fadd st(0), st(1)
        fdiv st(0), st(3)
        fstp dword ptr [ecx + 4]
        fxch st(2)
        fdiv st(0), st(2)
        fstp dword ptr [ecx + 8]
        fstp st(1)
        mov eax, saved.incoming
        fld dword ptr [eax + 8]
        fdiv st(0), st(1)
        fstp dword ptr [ecx + 0ch]
        fstp st(0)
    }
}
}
