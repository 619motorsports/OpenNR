#include "game_server_model_prepare.h"
#include "random.h"
#include "../network/discovery_configuration.h"
#include "../physics/track_edges.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_edge_constant_006f3e2c;
using network::discovery_minimum_interval_006e9804;

// Main 004F7396 multiplies by the FLOAT at 006F3E28.
static const std::uint32_t model_weight_speed_scale_006f3e28 = 0x40666666u;

// NR2003.exe 004F7200, 676 bytes. Keep extended timers and random samples until their native stores.
void __thiscall ModelPreparationWeights::update_004f7200() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto rate = network::task_rate_005f7c50();
    std::uint32_t step, speed, absolute;
    std::uint16_t status;
    __asm {
        mov esi, model
        fild rate
        fdivr dword ptr [track_one_006e97d8]
        fstp step
        fld dword ptr [esi + 0158h]
        fsub step
        fst dword ptr [esi + 0158h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 6)) & 0x100u) != 0) {
        __asm {
            push 0
            call random_normal_005f56e0
            mov esi, model
            fmul dword ptr [esi + 0148h]
            push 0
            fadd dword ptr [esi + 014ch]
            fstp dword ptr [esi + 0150h]
            call random_uniform_005f56b0
            fmul dword ptr [discovery_minimum_interval_006e9804]
            add esp, 8
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [esi + 0158h]
        }
    }
    __asm {
        mov esi, model
        fld dword ptr [esi + 0150h]
        fsub dword ptr [esi + 0154h]
        fmul step
        fmul dword ptr [track_edge_constant_006f3e2c]
        fadd dword ptr [esi + 0154h]
        fst dword ptr [esi + 0154h]
        fmul dword ptr [esi + 019ch]
        fstp dword ptr [esi + 013ch]
        fld dword ptr [esi + 015ch]
        fsub step
        fst dword ptr [esi + 015ch]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 6)) & 0x100u) != 0) {
        __asm {
            push 0
            call random_normal_005f56e0
            mov esi, model
            fmul dword ptr [esi + 016ch]
            push 0
            fstp dword ptr [esi + 0178h]
            call random_uniform_005f56b0
            fmul dword ptr [discovery_minimum_interval_006e9804]
            add esp, 8
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [esi + 015ch]
        }
    }
    __asm {
        mov esi, model
        fld dword ptr [esi + 0178h]
        fsub dword ptr [esi + 0188h]
        fmul step
        fmul dword ptr [track_edge_constant_006f3e2c]
        fadd dword ptr [esi + 0188h]
        fstp dword ptr [esi + 0188h]
        fld dword ptr [esi + 0160h]
        fsub step
        fst dword ptr [esi + 0160h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 6)) & 0x100u) != 0) {
        __asm {
            push 0
            call random_normal_005f56e0
            mov esi, model
            fmul dword ptr [esi + 0170h]
            push 0
            fstp dword ptr [esi + 017ch]
            call random_uniform_005f56b0
            fmul dword ptr [discovery_minimum_interval_006e9804]
            add esp, 8
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [esi + 0160h]
        }
    }
    __asm {
        mov esi, model
        fld dword ptr [esi + 017ch]
        fsub dword ptr [esi + 018ch]
        mov eax, dword ptr [esi]
        fmul step
        fmul dword ptr [track_edge_constant_006f3e2c]
        fadd dword ptr [esi + 018ch]
        fstp dword ptr [esi + 018ch]
        mov ecx, dword ptr [eax + 01872h]
        mov speed, ecx
        mov eax, speed
        and eax, 07fffffffh
        mov absolute, eax
        fld absolute
        fmul dword ptr [model_weight_speed_scale_006f3e28]
        fst speed
        fcomp dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) speed = 0x3F800000u;
    __asm {
        mov esi, model
        fld dword ptr [esi + 0164h]
        fsub step
        fst dword ptr [esi + 0164h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 6)) & 0x100u) != 0) {
        __asm {
            push 0
            call random_normal_005f56e0
            mov esi, model
            fabs
            fmul dword ptr [esi + 0174h]
            push 0
            fstp dword ptr [esi + 0180h]
            call random_uniform_005f56b0
            fmul dword ptr [discovery_minimum_interval_006e9804]
            add esp, 8
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [esi + 0164h]
        }
    }
    __asm {
        mov esi, model
        fld speed
        fmul dword ptr [esi + 0180h]
        fsub dword ptr [esi + 0190h]
        fmul step
        fmul dword ptr [track_edge_constant_006f3e2c]
        fadd dword ptr [esi + 0190h]
        fstp dword ptr [esi + 0190h]
        fld dword ptr [esi + 0168h]
        fsub step
        fst dword ptr [esi + 0168h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 6)) & 0x100u) != 0) {
        __asm {
            push 0
            call random_normal_005f56e0
            mov esi, model
            fabs
            fmul dword ptr [esi + 0174h]
            push 0
            fstp dword ptr [esi + 0184h]
            call random_uniform_005f56b0
            fmul dword ptr [discovery_minimum_interval_006e9804]
            add esp, 8
            fadd dword ptr [track_one_006e97d8]
            fstp dword ptr [esi + 0168h]
        }
    }
    __asm {
        mov esi, model
        fld speed
        fmul dword ptr [esi + 0184h]
        fsub dword ptr [esi + 0194h]
        fmul step
        fmul dword ptr [track_edge_constant_006f3e2c]
        fadd dword ptr [esi + 0194h]
        fstp dword ptr [esi + 0194h]
    }
}
}
