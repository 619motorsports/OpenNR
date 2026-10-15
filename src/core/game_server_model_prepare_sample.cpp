#include "game_server_model_prepare.h"
#include "random.h"
#include "../network/discovery_configuration.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using network::discovery_minimum_interval_006e9804;

// NR2003.exe 004F6E10, 113 bytes. Keep the rejection loop and extended result without an adapter.
__declspec(naked) void __thiscall ModelPreparationWeights::sample_004f6e10(std::uint32_t, std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        push esi
        push 0
        lea eax, [eax + eax * 2 + 0ch]
        lea esi, [ecx + eax * 4]
        call random_normal_005f56e0
        fld dword ptr [model_sample_gate_0074b7b8]
        fcomp dword ptr [track_zero_006ea454]
        add esp, 4
        fnstsw ax
        and eax, 04100h
        jnz L004f6e43
        fstp st(0)
        fld dword ptr [track_zero_006ea454]
    L004f6e43:
        fcom dword ptr [model_sample_lower_006f3e24]
        fnstsw ax
        test ah, 5
        jnp L004f6e5f
        fcom dword ptr [discovery_minimum_interval_006e9804]
        fnstsw ax
        and eax, 04100h
        jnz L004f6e6d
    L004f6e5f:
        fstp st(0)
        push 0
        call random_normal_005f56e0
        add esp, 4
        jmp L004f6e43
    L004f6e6d:
        fmul dword ptr [esi + 4]
        mov al, byte ptr [esp + 0ch]
        test al, al
        fadd dword ptr [esi]
        jz L004f6e7d
        fst dword ptr [esi + 8]
    L004f6e7d:
        pop esi
        ret 8
    }
}
}
