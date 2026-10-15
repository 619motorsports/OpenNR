#include "game_server_track_reactions.h"
#include "game_server_model_damage_adjust.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
extern const std::uint8_t track_finish_limit_006ef678[];

// NR2003.exe 0052A960, 457 bytes. The two real provider paths leave their product extended.
std::uint8_t __cdecl track_pair_gate_0052a960(void* input_model, void* input_other) {
    auto* volatile model = input_model;
    auto* volatile other = input_other;
    std::uint32_t gap, first_limit, difference, absolute;
    std::uint16_t status;
    std::uint8_t enabled;
    std::uint32_t row;
    __asm {
        mov esi, model
        mov ebx, other
        mov eax, dword ptr [ebx + 0186ah]
        mov ecx, dword ptr [esi + 0186ah]
        push eax
        push ecx
        call track_pair_wrap_00516d3a
        fld dword ptr [esi + 01ac2h]
        fadd dword ptr [ebx + 01ac2h]
        mov al, byte ptr [esi + 059bh]
        mov enabled, al
        add esp, 8
        fmulp st(1), st(0)
        mov eax, dword ptr [ebx + 0186eh]
        mov row, eax
        fmul dword ptr [track_half_006ea44c]
        fsub dword ptr [track_pair_three_006ea448]
        fstp gap
    }
    if (enabled) {
        __asm {
            mov esi, model
            mov edi, dword ptr [esi + 013b3h]
            push row
            push esi
            mov edx, dword ptr [edi]
            mov ecx, edi
            call dword ptr [edx + 020h]
            mov edx, dword ptr [edi]
            push esi
            fstp first_limit
            mov ecx, edi
            call dword ptr [edx + 034h]
            fmul first_limit
        }
    } else {
        __asm {
            mov esi, model
            push row
            push esi
            mov ecx, offset track_pair_default_00bd7954
            call TrackPairDefault::limit_00527560
            fstp first_limit
            push esi
            mov ecx, offset track_pair_default_00bd7954
            call TrackPairDefault::scale_00527970
            fmul first_limit
        }
    }
    __asm {
        fld gap
        fcomp dword ptr [track_pair_three_006ea448]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm fld dword ptr [track_zero_006ea454]
    } else {
        __asm {
            mov esi, model
            fld dword ptr [esi + 01872h]
            fcomp dword ptr [track_pair_gate_speed_006f516c]
            fld gap
            fsub dword ptr [track_pair_three_006ea448]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm fmul dword ptr [track_pair_gate_scale_006f5168]
        } else {
            __asm {
                mov esi, model
                fld dword ptr [damage_selection_threshold_006ea470]
                fdiv dword ptr [esi + 01872h]
                fmulp st(1), st(0)
            }
        }
        __asm {
            fcom dword ptr [track_one_006e97d8]
            fnstsw status
        }
        if ((status & 0x4100u) == 0) {
            __asm {
                fstp st(0)
                fld dword ptr [track_one_006e97d8]
            }
        }
    }
    __asm {
        mov esi, model
        mov ebx, other
        fld dword ptr [track_one_006e97d8]
        fsub st(0), st(1)
        fmul dword ptr [esi + 01872h]
        fxch st(1)
        fmul st(0), st(2)
        faddp st(1), st(0)
        fsub dword ptr [ebx + 01872h]
        fstp st(1)
        fcom dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fcom dword ptr [track_pair_gate_negative_006f5180]
            fnstsw status
        }
        if ((status & 0x4100u) == 0) {
            __asm {
                fstp st(0)
                fld dword ptr [track_pair_gate_negative_006f5180]
            }
        }
    } else {
        __asm {
            fcom dword ptr [track_pair_gate_positive_006f517c]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm {
                fstp st(0)
                fld dword ptr [track_pair_gate_positive_006f517c]
            }
        }
    }
    __asm {
        fld dword ptr [track_pair_gate_time_006f5178]
        fdiv st(0), st(1)
        fmul gap
        fstp gap
        fstp st(0)
        fld gap
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if ((status & 0x4100u) != 0) return 0;
    __asm {
        fld gap
        fcomp dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) == 0) return 0;
    __asm {
        mov esi, model
        mov ebx, other
        fld dword ptr [esi + 01886h]
        fsub dword ptr [ebx + 01886h]
        fstp difference
        mov eax, difference
        and eax, 07fffffffh
        mov absolute, eax
        fld absolute
        fld dword ptr [track_one_006e97d8]
        fsub gap
        fmul dword ptr [track_finish_limit_006ef678]
        fcompp
        fnstsw status
    }
    return (status & 0x4100u) == 0;
}
}
