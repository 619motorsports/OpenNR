#include "game_server_track_reactions.h"

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_three_halves_006ea494;
using menus::audio_direction_power_006f1624;

// NR2003.exe 0052B120, 365 bytes. Preserve the rounded scratch value and the final extended maximum.
void __cdecl track_pair_limit_0052b120(void* input_model, void* input_other, std::uint32_t value) {
    struct Receivers { void* model; void* other; };
    volatile Receivers captured = {input_model, input_other};
    std::uint16_t status;
    __asm {
        mov esi, captured.other
        mov edi, captured.model
        push esi
        push edi
        call track_pair_distance_0052b070
        fsub value
        add esp, 8
        fcom dword ptr [audio_direction_power_006f1624]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov esi, captured.other
            mov edi, captured.model
            fld dword ptr [edi + 01872h]
            fsub dword ptr [esi + 01872h]
            fcom dword ptr [track_zero_006ea454]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm {
                fstp st(0)
                fstp st(0)
            }
            goto default_limit;
        }
        __asm {
            fld st(0)
            fmul st(0), st(1)
            fxch st(2)
            fadd st(0), st(0)
            fdivp st(2), st(0)
            fxch st(1)
            fchs
            fstp value
            fstp st(0)
            fld value
            fcomp dword ptr [track_pair_limit_lower_006f51b4]
            fnstsw status
        }
        if ((status & 0x4100u) != 0) goto finish_limit;
        __asm {
            fld value
            fcomp dword ptr [track_pair_limit_upper_006f51b0]
            fnstsw status
        }
        if ((status & 0x4100u) == 0) goto default_limit;
        __asm {
            fld value
            fsub dword ptr [track_pair_limit_upper_006f51b0]
            fmul dword ptr [track_three_halves_006ea494]
            fstp value
        }
        goto finish_limit;
    }
    __asm {
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        const auto grip = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(captured.other), 0x1876);
        track_pair_curve_0052acd0(captured.model, captured.other, value, grip, 0xBB14ACCBu, 0x42480000u,
            0x3DCCCCCDu, 0x3E800000u, 0x3E800000u, 0x3ECCCCCDu, 0x3F800000u, 1);
        __asm fstp value
        goto finish_limit;
    }
    __asm {
        mov edi, captured.model
        fld dword ptr [coefficient_records_0074aa70 + pace_speed_limit_offset]
        fmul dword ptr [track_pair_rate_006ea500]
        fadd dword ptr [track_pair_two_006ea450]
        fsubr dword ptr [edi + 01872h]
        fmul dword ptr [track_pair_limit_scale_006f51ac]
        fst value
        fcomp dword ptr [track_pair_limit_floor_006f51a8]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        value = 0xBAC63BB9u;
        goto finish_limit;
    }
    __asm {
        fld value
        fcomp dword ptr [track_pair_cap_006ea49c]
        fnstsw status
    }
    if ((status & 0x4100u) != 0) goto finish_limit;
default_limit:
    value = 0x3B14ACCBu;
finish_limit:
    track_pair_braking_00401b10(captured.model, captured.other, value);
    __asm {
        fcom value
        fnstsw status
    }
    if ((status & 0x4100u) != 0) {
        __asm {
            fstp st(0)
            fld value
        }
    }
}
}
