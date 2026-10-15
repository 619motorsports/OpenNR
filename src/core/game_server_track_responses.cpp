#include "game_server_track_reactions.h"
#include "game_server_model_prepare.h"
#include "../physics/track_links.h"

namespace nr2003::core {
using nr::physics::surface_eighth_006f4614;
using nr::physics::track_link_constant_006efad8;
using menus::audio_direction_power_006f1624;

// NR2003.exe 0052AC80, 68 bytes. Arguments are the native raw DWORD values.
void __cdecl track_pair_response_0052ac80(void* model, void* other, std::uint32_t value) {
    const auto grip = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(other), 0x1876);
    track_pair_curve_0052acd0(model, other, value, grip, 0xBB77CAA7u, 0x42480000u,
        0x3DCCCCCDu, 0x3E800000u, 0x3F800000u, 0x3E924925u, 0x3F800000u, 0);
}

// NR2003.exe 0052B3D0, 77 bytes. The FLOAT store precedes the extended result from the real curve.
void __cdecl track_pair_scaled_response_0052b3d0(void* model, void* other, std::uint32_t value) {
    std::uint32_t grip;
    __asm {
        mov eax, other
        fld dword ptr [eax + 019ceh]
        fmul dword ptr [track_pair_grip_006f4164]
        fstp grip
    }
    track_pair_curve_0052acd0(model, other, value, grip, 0xBB77CAA7u, 0x42C80000u,
        0x3E4CCCCDu, 0x3F000000u, 0x3E4CCCCDu, 0x3ECCCCCDu, 0x3F800000u, 0);
}

// NR2003.exe 0052B290, 309 bytes. Keep the live mode-five values across the original comparisons.
void __cdecl track_pair_mode_limit_0052b290(void* model, void* other, std::uint32_t value) {
    std::uint32_t ceiling, adjustment, grip;
    std::uint16_t status;
    if (*reinterpret_cast<volatile std::uint32_t*>(model_weight_selection_00bdbd00) == 5) {
        __asm {
            mov edx, model
            mov ecx, other
            fild dword ptr [edx + 016b3h]
            fmul dword ptr [surface_eighth_006f4614]
            fld dword ptr [audio_direction_power_006f1624]
            fmul st(0), st(1)
            fadd dword ptr [track_pair_mode_base_006ee370]
            fstp ceiling
            fld dword ptr [ecx + 019ceh]
            fmul dword ptr [track_link_constant_006efad8]
            fld dword ptr [ecx + 01876h]
            fsub st(0), st(1)
            fld st(2)
            fmul dword ptr [track_pair_cap_006ea49c]
            fsub dword ptr [track_pair_mode_offset_006f51c4]
            fst adjustment
            fld st(2)
            fcomp dword ptr [track_pair_mode_cap_006f51c0]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm {
                fld st(2)
                fcomp dword ptr [track_pair_small_006e9814]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) {
                __asm fadd dword ptr [track_pair_mode_bias_006f51bc]
            } else {
                __asm {
                    fld dword ptr [track_pair_mode_cap_006f51c0]
                    fsub st(0), st(3)
                    fmul dword ptr [track_pair_mode_scale_006f51b8]
                    faddp st(1), st(0)
                }
            }
            __asm fst adjustment
        }
        __asm {
            fcomp dword ptr [track_pair_mode_cap_006f51c0]
            fnstsw status
        }
        if ((status & 0x4100u) == 0) adjustment = 0xBAF7CAA7u;
        __asm {
            fmul st(0), st(2)
            fadd st(0), st(1)
            fstp grip
            fstp st(0)
            fstp st(0)
        }
        track_pair_curve_0052acd0(model, other, value, grip, adjustment, ceiling,
            0x3DCCCCCDu, 0x3E800000u, 0x3E124925u, 0x3EAAAAABu, 0x3F800000u, 0);
        return;
    }
    __asm {
        mov eax, other
        fld dword ptr [eax + 019ceh]
        fmul dword ptr [track_pair_grip_006f4164]
        fstp grip
    }
    track_pair_curve_0052acd0(model, other, value, grip, 0xBBAD7442u, 0x41F00000u,
        0x3E124925u, 0x3EAAAAABu, 0x3DCCCCCDu, 0x3E800000u, 0x3F800000u, 0);
}
}
