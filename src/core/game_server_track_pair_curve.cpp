#include "game_server_track_geometry.h"
#include "crt_curve_math.h"
#include "../menus/audio_buffer_layout.h"

namespace nr2003::core {
using nr::physics::track_length_00516e1a;
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using nr::physics::track_constant_006ea478;
using nr::physics::track_edge_constant_006ecfc8;
using nr::physics::track_edge_constant_006e9838;
using menus::audio_fade_step_006ea4cc;

// NR2003.exe 0052ACD0, 924 bytes. Incoming words retain their native scratch aliases.
void __cdecl track_pair_curve_0052acd0(void* input_model, void* input_other,
    std::uint32_t value, std::uint32_t grip, std::uint32_t ceiling, std::uint32_t range,
    std::uint32_t near_gain, std::uint32_t near_brake, std::uint32_t overlap_gain,
    std::uint32_t overlap_brake, std::uint32_t overlap_speed, std::uint32_t scaled) {
    struct Receivers { std::uint8_t* model; std::uint8_t* other; };
    volatile Receivers captured = {static_cast<std::uint8_t*>(input_model), nullptr};
    std::uint32_t distance, response;
    std::uint16_t status;
    if ((server_packet_field<std::uint32_t>(captured.model, 0x139F) & 0x400u) != 0) {
        __asm {
            call track_length_00516e1a
            mov esi, captured.model
            fdivr dword ptr [esi + 0186ah]
            fstp input_model
        }
        if (track_model_special_00535490(captured.model)) {
            __asm {
                fld input_model
                fmul dword ptr [track_half_006ea44c]
                fadd dword ptr [track_one_006e97d8]
                fmul value
                fstp value
            }
        }
    }
    const auto scale_mode = *reinterpret_cast<volatile std::uint8_t*>(&scaled);
    captured.other = static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&input_other));
    if (scale_mode != 0) {
        __asm {
            mov edi, captured.other
            push dword ptr [edi + 01866h]
            call track_segment_radius_00516f1a
            fst scaled
            fcomp dword ptr [track_zero_006ea454]
            add esp, 4
            fnstsw status
        }
        if (((status ^ (status >> 4)) & 0x400u) != 0) {
            __asm fld dword ptr [track_one_006e97d8]
        } else {
            __asm {
                mov esi, captured.model
                fld scaled
                fsub dword ptr [esi + 01886h]
                fld scaled
                fdivr st(0), st(1)
                fcomp dword ptr [audio_fade_step_006ea4cc]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm fdivr scaled
            } else {
                __asm {
                    fstp st(0)
                    fld dword ptr [track_constant_006ea478]
                }
            }
        }
        __asm {
            mov edi, captured.other
            mov esi, captured.model
            fdivr dword ptr [edi + 01abeh]
            fld grip
            fmul st(0), st(1)
            fstp grip
            fmul dword ptr [edi + 01872h]
            fsubr dword ptr [esi + 01872h]
        }
    } else {
        __asm {
            mov esi, captured.model
            mov edi, captured.other
            fld dword ptr [esi + 01872h]
            fsub dword ptr [edi + 01872h]
        }
    }
    __asm {
        mov esi, captured.model
        mov edi, captured.other
        mov ecx, dword ptr [esi + 013b3h]
        mov eax, dword ptr [edi + 0186ah]
        fstp input_other
        mov edx, dword ptr [ecx]
        push eax
        push esi
        call dword ptr [edx + 03ch]
        mov edi, captured.other
        mov esi, captured.model
        mov ecx, dword ptr [edi + 0186ah]
        mov edx, dword ptr [esi + 0186ah]
        fstp response
        push ecx
        push edx
        call track_pair_wrap_00516d3a
        fst scaled
        fstp distance
        add esp, 8
        mov eax, distance
        and eax, 07fffffffh
        mov input_model, eax
        fld input_model
        fcomp dword ptr [track_edge_constant_006ecfc8]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm fld dword ptr [track_zero_006ea454]
    } else {
        __asm {
            fld input_model
            fcomp dword ptr [track_pair_blend_upper_006f51a4]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) {
            __asm {
                fld input_model
                fsub dword ptr [track_edge_constant_006ecfc8]
                fmul dword ptr [track_pair_blend_scale_006f51a0]
            }
        } else {
            __asm fld dword ptr [track_one_006e97d8]
        }
    }
    __asm {
        mov esi, captured.model
        mov edi, captured.other
        fld dword ptr [esi + 01ac2h]
        fadd dword ptr [edi + 01ac2h]
        fld dword ptr [track_one_006e97d8]
        fsub st(0), st(2)
        fmulp st(1), st(0)
        fmul scaled
        fmul dword ptr [track_half_006ea44c]
        fxch st(1)
        fmul response
        faddp st(1), st(0)
        fsub value
        fst scaled
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) == 0) goto separated;
    __asm {
        fld dword ptr [track_pair_three_006ea448]
        fsub value
        fcom dword ptr [track_pair_braking_base_006e9820]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            fstp st(0)
            fld dword ptr [track_pair_braking_base_006e9820]
        }
    }
    __asm {
        fdivr scaled
        fcom dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov edi, captured.other
            mov eax, dword ptr [edi + 01876h]
            fstp st(0)
            fld dword ptr [track_one_006e97d8]
            mov grip, eax
        }
    } else {
        __asm {
            mov edi, captured.other
            fld dword ptr [track_one_006e97d8]
            fsub st(0), st(1)
            fmul grip
            fld st(1)
            fmul dword ptr [edi + 01876h]
            faddp st(1), st(0)
            fstp grip
        }
    }
    __asm {
        fld grip
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fld grip
            fmul dword ptr [track_curve_overlap_scale_006f49b0]
            fsubr dword ptr [track_one_006e97d8]
            fmulp st(1), st(0)
        }
    }
    __asm {
        fld st(0)
        fmulp st(1), st(0)
        fadd dword ptr [track_one_006e97d8]
        fld overlap_gain
        fmul st(0), st(1)
        fmul dword ptr [model_prepare_numerator_006e9818]
        fmul scaled
        fxch st(1)
        fmul overlap_brake
        fmul dword ptr [track_curve_brake_scale_006f519c]
        fmul input_other
        fsubp st(1), st(0)
        fld grip
        fmul overlap_speed
        faddp st(1), st(0)
    }
    goto store_response;
separated:
    __asm {
        fld scaled
        fcomp dword ptr [track_constant_006ea478]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) == 0) goto distant;
    __asm {
        fld near_gain
        fmul dword ptr [model_prepare_numerator_006e9818]
        fmul scaled
        fld near_brake
        fmul dword ptr [track_curve_brake_scale_006f519c]
        fmul input_other
        fsubp st(1), st(0)
        fld range
        fsub scaled
        fld grip
        fdiv range
        fmulp st(1), st(0)
        faddp st(1), st(0)
    }
    goto store_response;
distant:
    __asm {
        fld input_other
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm fld dword ptr [track_curve_negative_limit_006ea498]
        goto finish;
    }
    __asm {
        fld input_other
        fmul input_other
        fld scaled
        fadd st(0), st(0)
        fdivp st(1), st(0)
        fchs
        fst value
        fld scaled
        fcomp range
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fld range
            fsub scaled
            fld grip
            fdiv range
            fmulp st(1), st(0)
            faddp st(1), st(0)
            fst value
        }
    }
    __asm {
        fcom ceiling
        fnstsw status
    }
    if ((status & 0x4100u) != 0) goto soften;
    __asm {
        fld ceiling
        fadd dword ptr [track_curve_limit_bias_006f5198]
        fld st(1)
        fcomp
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            fstp st(0)
            fstp st(0)
            fld dword ptr [track_curve_negative_limit_006ea498]
        }
        goto finish;
    }
    __asm {
        fxch st(1)
        fsub st(0), st(1)
        fmul ceiling
        fmul dword ptr [track_curve_limit_scale_006f5194]
        fstp st(1)
    }
store_response:
    __asm fst value
soften:
    __asm {
        fcom dword ptr [track_curve_power_limit_006f5190]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fstp st(0)
            fld qword ptr [track_curve_power_exponent_006ed078]
            fld value
            fmul dword ptr [track_curve_overlap_scale_006f49b0]
            fadd qword ptr [track_edge_constant_006e9838]
            call crt_x87_pow_006c5c40
            fmul dword ptr [track_curve_power_scale_006f518c]
            fsub dword ptr [track_curve_power_bias_006f5188]
        }
    }
finish:
    __asm {
        mov esi, captured.model
        fld st(0)
        fadd dword ptr [esi + 01872h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            mov esi, captured.model
            fstp st(0)
            fld dword ptr [esi + 01872h]
            fchs
        }
    }
}
}
