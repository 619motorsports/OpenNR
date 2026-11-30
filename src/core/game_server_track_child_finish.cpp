#include "game_server_track_reactions.h"
#include "game_server_model_prepare.h"
#include "crt_curve_math.h"
#include "../menus/sound_bank_pcm.h"
#include "../network/discovery_configuration.h"

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::track_field_three_006ea62c;
using nr::physics::track_constant_006ea478;
extern const std::uint8_t controller_step_constant_006ea504[];
using network::discovery_minimum_interval_006e9804;
using menus::audio_direction_power_006f1624;
extern const std::uint8_t track_child_wrap_scale_006f5270[];
extern const std::uint8_t track_child_forward_scale_006f410c[];
extern const std::uint8_t track_child_backward_scale_006f4168[];
extern const std::uint8_t track_child_speed_bias_006ea628[];
extern const std::uint8_t controller_step_constant_006e9830[];
extern const std::uint8_t track_child_power_scale_006f5268[];
extern const std::uint8_t track_child_blend_limit_006ea488[];
extern const std::uint8_t track_child_blend_bias_006f5264[];
extern const std::uint8_t track_child_blend_scale_006f5260[];

// NR2003.exe 00530110, 2880 bytes. Raw scratch words retain the original FLOAT stores.
void __thiscall SessionTrackFinishChild::finish_00530110(void* input_model) {
    auto* child = reinterpret_cast<std::uint8_t*>(this);
    const auto kind = server_packet_field<std::uint32_t>(child, 0x10);
    server_packet_field<std::uint32_t>(child, 0x4D) = 0;
    server_packet_field<std::uint32_t>(child, 0x49) = 0;
    if (kind == 0) return;
    auto* other = server_packet_field<std::uint8_t*>(child, 0x1C);
    if (server_packet_field<std::uint32_t>(other, 4) == 0) goto reset_child;
    {
        struct Receivers { std::uint8_t* child; std::uint8_t* model; bool forward; };
        volatile Receivers captured = {child, static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&input_model)), false};
        std::uint32_t step, second_rate, first_rate, capacity, damp, sample, query_result;
        std::uint8_t* projection_other;
        std::uint16_t status;
        auto mode = server_packet_field<std::uint32_t>(child, 0x14);
        using Query = std::uint32_t (__thiscall*)(void*, void*);
        std::uint8_t* receiver;
        std::uint8_t* table;
        __asm {
            mov esi, captured.model
            fld dword ptr [coefficient_records_0074aa70 + ai_dlat_pad_offset]
            fmul dword ptr [esi + 01beeh]
            fstp step
        }
        if (kind == 6) {
            if ((server_packet_field<std::uint32_t>(other, 0x139F) & 0x200u) == 0 ||
                (server_packet_field<std::uint32_t>(captured.model, 0x139F) & 0x200u) != 0)
                step = 0x40200000u;
            mode = server_packet_field<std::uint32_t>(child, 0x18);
        }
        switch (mode) {
        case 0:
        case 1:
            if (kind != 6 && kind != 4) break;
            if ((server_packet_field<std::uint32_t>(other, 0x139F) & 0x200u) == 0 ||
                (server_packet_field<std::uint32_t>(captured.model, 0x139F) & 0x200u) != 0) break;
            if (reinterpret_cast<TrackPitSelection*>(server_packet_field<void*>(other, 0x21E8))->flag_004fffa0()) {
                __asm {
                    mov edi, captured.child
                    fld step
                    fadd dword ptr [edi + 4]
                    fcom dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm {
                        fstp st(0)
                        fld dword ptr [track_zero_006ea454]
                    }
                }
                goto store_second;
            }
            __asm {
                mov edi, captured.child
                fld dword ptr [edi]
                fsub step
                fcom dword ptr [track_zero_006ea454]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    fstp st(0)
                    fld dword ptr [track_zero_006ea454]
                }
            }
            __asm fchs
            goto store_first;
        case 2:
            receiver = server_packet_field<std::uint8_t*>(captured.model, 0x13B3);
            table = server_packet_field<std::uint8_t*>(receiver, 0);
            query_result = server_packet_field<Query>(table, 0x4C)(receiver, captured.model);
            if (query_result != server_packet_field<std::uint32_t>(other, 0x1BCE))
                reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(captured.model);
            __asm {
                mov ebx, other
                mov edi, captured.child
                mov esi, captured.model
                fld dword ptr [ebx + 01bd2h]
                fst dword ptr [edi + 049h]
                fld dword ptr [esi + 01badh]
                fst sample
                fcomp
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    fstp st(0)
                    fld sample
                }
            }
            __asm {
                mov esi, captured.model
                mov edi, captured.child
                mov ecx, dword ptr [esi + 013b3h]
                push esi
                fstp dword ptr [esi + 01badh]
                mov edx, dword ptr [ecx]
                mov ebx, dword ptr [edi + 01ch]
                mov other, ebx
                call dword ptr [edx + 04ch]
                mov query_result, eax
            }
            if (query_result != server_packet_field<std::uint32_t>(other, 0x1BCE))
                reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(captured.model);
            __asm {
                mov ebx, other
                fld dword ptr [ebx + 01bd6h]
            }
            goto store_second;
        case 3:
            __asm {
                mov esi, captured.model
                mov ebx, other
                fld step
                mov ecx, dword ptr [esi + 013b3h]
                push esi
                fadd st(0), st(0)
                mov eax, dword ptr [ecx]
                fadd dword ptr [ebx + 018f2h]
                fstp sample
                call dword ptr [eax + 04ch]
                mov query_result, eax
            }
            if (query_result != server_packet_field<std::uint32_t>(other, 0x1BCE))
                reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(captured.model);
            __asm {
                mov ebx, other
                fld dword ptr [ebx + 01bd2h]
                fadd sample
            }
            goto store_first;
        case 4:
            __asm {
                mov esi, captured.model
                mov ebx, other
                fld step
                mov ecx, dword ptr [esi + 013b3h]
                push esi
                fadd st(0), st(0)
                mov eax, dword ptr [ecx]
                fadd dword ptr [ebx + 018f2h]
                fstp sample
                call dword ptr [eax + 04ch]
                mov query_result, eax
            }
            if (query_result != server_packet_field<std::uint32_t>(other, 0x1BCE))
                reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(captured.model);
            __asm {
                mov ebx, other
                fld dword ptr [ebx + 01bd6h]
                fadd sample
            }
            goto store_second;
        case 5:
        case 7:
        case 6:
        case 8:
            captured.forward = mode == 5 || mode == 7;
            __asm {
                mov edi, captured.child
                mov esi, captured.model
                mov ebx, other
                fld dword ptr [edi + 038h]
                fadd dword ptr [track_one_006e97d8]
                mov ecx, dword ptr [esi + 013b3h]
                mov edx, dword ptr [ebx + 0186eh]
                push edx
                push esi
                fmul dword ptr [ebx + 018f2h]
                mov eax, dword ptr [ecx]
                fmul dword ptr [track_half_006ea44c]
                fstp sample
                call dword ptr [eax + 040h]
                fstp capacity
                fld dword ptr [esi + 016f6h]
                mov eax, dword ptr [edi + 01ch]
                mov edx, dword ptr [esi + 0186ah]
                fmul dword ptr [track_half_006ea44c]
                mov ecx, dword ptr [eax + 0186ah]
                push ecx
                push edx
                fstp damp
                call track_pair_wrap_00516d3a
                fmul dword ptr [track_child_wrap_scale_006f5270]
                add esp, 8
                fadd dword ptr [track_half_006ea44c]
                fcom dword ptr [track_one_006e97d8]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    fstp st(0)
                    fld dword ptr [track_one_006e97d8]
                }
            } else {
                __asm {
                    fcom dword ptr [controller_step_constant_006ea504]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm {
                        fstp st(0)
                        fld dword ptr [controller_step_constant_006ea504]
                    }
                }
            }
            __asm {
                mov edi, captured.child
                mov esi, captured.model
                fld damp
                fmul dword ptr [track_half_006ea44c]
                mov edx, dword ptr [edi + 01ch]
                mov projection_other, edx
                fsubr dword ptr [model_prepare_history_scale_006ed070]
                fmul st(0), st(1)
                fmul step
                fmul dword ptr [model_prepare_history_scale_006ed070]
                fadd sample
                fstp sample
                fld dword ptr [esi + 0188ah]
                fcomp dword ptr [edx + 0188ah]
                fnstsw status
            }
            if (captured.forward ? (status & 0x4100u) == 0 : ((status ^ (status >> 2)) & 0x100u) != 0) {
                if (captured.forward) {
                    __asm {
                        mov edi, captured.child
                        mov esi, captured.model
                        mov edx, projection_other
                        fld dword ptr [edx + 01886h]
                        fsub dword ptr [esi + 01886h]
                    }
                } else {
                    __asm {
                        mov edi, captured.child
                        mov esi, captured.model
                        mov edx, projection_other
                        fld dword ptr [esi + 01886h]
                        fsub dword ptr [edx + 01886h]
                    }
                }
                __asm {
                    fld dword ptr [edx + 018f2h]
                    fadd dword ptr [esi + 018f2h]
                    fmul dword ptr [track_half_006ea44c]
                    fsubp st(1), st(0)
                    fcom dword ptr [track_one_006e97d8]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm {
                        fstp st(0)
                        fld dword ptr [track_one_006e97d8]
                    }
                }
                __asm {
                    mov edi, captured.child
                    mov esi, captured.model
                    mov edx, projection_other
                    fsqrt
                    fdivr dword ptr [track_one_006e97d8]
                    fld damp
                    fmul dword ptr [discovery_minimum_interval_006e9804]
                    fsubr dword ptr [track_child_speed_bias_006ea628]
                    fmulp st(1), st(0)
                    fld dword ptr [esi + 0188ah]
                    fsub dword ptr [edx + 0188ah]
                    fmulp st(1), st(0)
                    fmulp st(1), st(0)
                }
                if (captured.forward) { __asm fmul dword ptr [track_child_forward_scale_006f410c] }
                else { __asm fmul dword ptr [track_child_backward_scale_006f4168] }
                __asm {
                    fld dword ptr [track_field_three_006ea62c]
                    fsub damp
                    fstp damp
                    fcom damp
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) {
                    __asm {
                        fstp st(0)
                        fld damp
                    }
                }
                __asm {
                    fadd sample
                    fstp sample
                }
            } else {
                __asm fstp st(0)
            }
            __asm {
                mov edi, captured.child
                mov esi, captured.model
                mov edx, projection_other
                mov ecx, dword ptr [esi + 013b3h]
                mov edx, dword ptr [edx + 0186eh]
                lea ebx, second_rate
                mov eax, dword ptr [ecx]
                push ebx
                lea ebx, first_rate
                push ebx
                push edx
                push esi
                call dword ptr [eax + 048h]
                fld qword ptr [controller_step_constant_006e9830]
            }
            if (captured.forward) {
                __asm {
                    fld first_rate
                    fmul capacity
                    fmul sample
                    fchs
                    fmul qword ptr [track_child_power_scale_006f5268]
                    call crt_x87_pow_006c5c40
                    fmul first_rate
                    mov esi, captured.model
                    mov edi, captured.child
                    mov ecx, dword ptr [esi + 013b3h]
                    mov ebx, dword ptr [edi + 01ch]
                    push esi
                    fsub second_rate
                    mov eax, dword ptr [ecx]
                    fdivr sample
                    fstp sample
                    call dword ptr [eax + 04ch]
                    mov other, ebx
                    mov query_result, eax
                }
            } else {
                __asm {
                    fld second_rate
                    fmul capacity
                    fmul sample
                    fmul qword ptr [track_child_power_scale_006f5268]
                    call crt_x87_pow_006c5c40
                    fmul second_rate
                    mov esi, captured.model
                    mov edi, captured.child
                    mov ecx, dword ptr [esi + 013b3h]
                    mov ebx, dword ptr [edi + 01ch]
                    push esi
                    fsubr first_rate
                    mov eax, dword ptr [ecx]
                    fdivr sample
                    fstp sample
                    call dword ptr [eax + 04ch]
                    mov other, ebx
                    mov query_result, eax
                }
            }
            if (query_result != server_packet_field<std::uint32_t>(other, 0x1BCE))
                reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(captured.model);
            if (captured.forward) {
                __asm {
                    mov edi, captured.child
                    mov esi, captured.model
                    mov ebx, other
                    fld dword ptr [ebx + 01bd2h]
                    fadd sample
                    mov ebx, dword ptr [edi + 01ch]
                    push esi
                    fstp dword ptr [edi + 049h]
                    mov ecx, dword ptr [esi + 013b3h]
                    mov edx, dword ptr [ecx]
                    call dword ptr [edx + 04ch]
                    mov other, ebx
                    mov query_result, eax
                }
            } else {
                __asm {
                    mov edi, captured.child
                    mov esi, captured.model
                    mov ebx, other
                    fld dword ptr [ebx + 01bd6h]
                    fadd sample
                    mov ebx, dword ptr [edi + 01ch]
                    push esi
                    fstp dword ptr [edi + 04dh]
                    mov ecx, dword ptr [esi + 013b3h]
                    mov edx, dword ptr [ecx]
                    call dword ptr [edx + 04ch]
                    mov other, ebx
                    mov query_result, eax
                }
            }
            if (query_result != server_packet_field<std::uint32_t>(other, 0x1BDA))
                reinterpret_cast<SessionTrackModel*>(other)->refresh_secondary_0052c010(captured.model);
            if (captured.forward) {
                __asm {
                    mov ebx, other
                    mov edi, captured.child
                    fld dword ptr [ebx + 01be2h]
                    fsubr capacity
                    fadd sample
                    fld dword ptr [edi + 049h]
                    fst sample
                    fcomp
                    fnstsw status
                }
            } else {
                __asm {
                    mov ebx, other
                    mov edi, captured.child
                    fld dword ptr [ebx + 01bdeh]
                    fsubr capacity
                    fadd sample
                    fld dword ptr [edi + 04dh]
                    fst sample
                    fcomp
                    fnstsw status
                }
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) { __asm {
                fstp st(0)
                fld sample
            } }
            if (captured.forward) { __asm {
                mov edi, captured.child
                fcom dword ptr [track_zero_006ea454]
                fst dword ptr [edi + 049h]
                fnstsw status
            } }
            else { __asm {
                mov edi, captured.child
                fcom dword ptr [track_zero_006ea454]
                fst dword ptr [edi + 04dh]
                fnstsw status
            } }
            if ((status & 0x4100u) != 0) { __asm {
                fstp st(0)
                fld dword ptr [track_zero_006ea454]
            } }
            if (captured.forward) goto store_first;
            goto store_second;
        case 9:
            __asm {
                mov edi, captured.child
                fld dword ptr [edi]
                fsub step
                fst sample
                fcomp dword ptr [track_zero_006ea454]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) { sample = 0; goto apply_first_sample; }
            __asm {
                mov edi, captured.child
                fld dword ptr [edi + 020h]
                fcomp dword ptr [track_child_blend_limit_006ea488]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    mov edi, captured.child
                    fld dword ptr [track_child_blend_bias_006f5264]
                    fsub dword ptr [edi + 020h]
                    fmul sample
                    fmul dword ptr [track_child_blend_scale_006f5260]
                    fst sample
                    fcomp dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if ((status & 0x4100u) == 0) sample = 0;
            }
            __asm {
                mov esi, captured.model
                mov edi, captured.child
                mov ecx, dword ptr [esi + 013b3h]
                lea eax, second_rate
                push eax
                lea eax, first_rate
                mov edx, dword ptr [ecx]
                push eax
                mov eax, dword ptr [edi + 028h]
                push eax
                push esi
                call dword ptr [edx + 048h]
                fld sample
                fdiv second_rate
                mov eax, dword ptr [edi + 01ch]
                mov ecx, dword ptr [esi + 013b3h]
                mov eax, dword ptr [eax + 0186eh]
                mov edx, dword ptr [ecx]
                push eax
                push esi
                fstp sample
                call dword ptr [edx + 040h]
                fld sample
                fcomp
                fnstsw status
            }
            if ((status & 0x4100u) == 0) { __asm fstp sample }
            else { __asm fstp st(0) }
        apply_first_sample:
            __asm {
                mov edi, captured.child
                mov esi, captured.model
                mov ecx, sample
                mov dword ptr [edi + 049h], ecx
                fld dword ptr [esi + 01badh]
                fcom sample
                fnstsw status
            }
            if ((status & 0x4100u) != 0) { __asm {
                fstp st(0)
                fld sample
            } }
            goto finish_first;
        case 10:
            __asm {
                mov edi, captured.child
                fld step
                fadd dword ptr [edi + 4]
                fst sample
                fcomp dword ptr [track_zero_006ea454]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0) { sample = 0; goto apply_second_sample; }
            __asm {
                mov edi, captured.child
                fld dword ptr [edi + 020h]
                fcomp dword ptr [track_child_blend_limit_006ea488]
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                __asm {
                    mov edi, captured.child
                    fld dword ptr [track_child_blend_bias_006f5264]
                    fsub dword ptr [edi + 020h]
                    fmul sample
                    fmul dword ptr [track_child_blend_scale_006f5260]
                    fst sample
                    fcomp dword ptr [track_zero_006ea454]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) sample = 0;
            }
            __asm {
                mov esi, captured.model
                mov edi, captured.child
                mov ecx, dword ptr [esi + 013b3h]
                lea eax, second_rate
                push eax
                lea eax, first_rate
                mov edx, dword ptr [ecx]
                push eax
                mov eax, dword ptr [edi + 02ch]
                push eax
                push esi
                call dword ptr [edx + 048h]
                fld sample
                fdiv first_rate
                mov eax, dword ptr [edi + 01ch]
                mov ecx, dword ptr [esi + 013b3h]
                mov eax, dword ptr [eax + 0186eh]
                mov edx, dword ptr [ecx]
                push eax
                push esi
                fstp sample
                call dword ptr [edx + 040h]
                fld sample
                fcomp
                fnstsw status
            }
            if ((status & 0x4100u) == 0) { __asm fstp sample }
            else { __asm fstp st(0) }
        apply_second_sample:
            __asm {
                mov edi, captured.child
                mov esi, captured.model
                mov ecx, sample
                mov dword ptr [edi + 04dh], ecx
                fld dword ptr [esi + 01bb1h]
                fcom sample
                fnstsw status
            }
            if ((status & 0x4100u) != 0) { __asm {
                fstp st(0)
                fld sample
            } }
            goto finish_second;
        }
        goto response_phase;
    store_first:
        __asm {
            mov edi, captured.child
            mov esi, captured.model
            fst dword ptr [edi + 049h]
            fld dword ptr [esi + 01badh]
            fst sample
            fcomp
            fnstsw status
        }
        if ((status & 0x4100u) == 0) { __asm {
            fstp st(0)
            fld sample
        } }
    finish_first:
        __asm {
            mov esi, captured.model
            fstp dword ptr [esi + 01badh]
        }
        goto response_phase;
    store_second:
        __asm {
            mov edi, captured.child
            mov esi, captured.model
            fst dword ptr [edi + 04dh]
            fld dword ptr [esi + 01bb1h]
            fst sample
            fcomp
            fnstsw status
        }
        if ((status & 0x4100u) == 0) { __asm {
            fstp st(0)
            fld sample
        } }
    finish_second:
        __asm {
            mov esi, captured.model
            fstp dword ptr [esi + 01bb1h]
        }
    response_phase:
        switch (server_packet_field<std::uint32_t>(child, 0x10)) {
        case 1:
        case 2:
            if ((server_packet_field<std::uint8_t>(child, 0x48) & 0x10u) == 0) return;
            __asm {
                fld dword ptr [coefficient_records_0074aa70 + ai_pacing_distance_offset]
                fmul dword ptr [track_pair_three_006ea448]
                fstp sample
            }
            track_pair_mode_limit_0052b290(captured.model, server_packet_field<void*>(child, 0x1C), sample);
            goto minimum_first;
        case 3:
            mode = server_packet_field<std::uint32_t>(child, 0x14);
            if (mode != 0 && mode != 1 && mode != 2) return;
            __asm {
                fld dword ptr [coefficient_records_0074aa70 + ai_drafting_distance_offset]
                fmul dword ptr [track_pair_three_006ea448]
                fstp sample
            }
            track_pair_response_0052ac80(captured.model, server_packet_field<void*>(child, 0x1C), sample);
            goto minimum_both;
        case 4:
        case 6:
            if ((server_packet_field<std::uint8_t>(child, 0x48) & 0x10u) == 0) {
                mode = server_packet_field<std::uint32_t>(child, 0x14);
                if (mode != 0 && mode != 1 && mode != 2 &&
                    !track_pair_gate_0052a960(captured.model, server_packet_field<void*>(child, 0x1C))) return;
            }
            mode = server_packet_field<std::uint32_t>(child, 0x14);
            sample = server_packet_field<std::uint32_t>(captured.model, 0x1BE6);
            if (mode == 1) {
                __asm {
                    mov edi, captured.child
                    fld dword ptr [track_one_006e97d8]
                    fsub dword ptr [edi + 051h]
                    fld st(0)
                    fmul st(0), st(1)
                    fsubr dword ptr [track_one_006e97d8]
                    fmul sample
                    fstp sample
                    fstp st(0)
                }
            }
            track_pair_mode_limit_0052b290(captured.model, server_packet_field<void*>(child, 0x1C), sample);
            goto minimum_first;
        case 5:
            if ((server_packet_field<std::uint8_t>(child, 0x48) & 0x10u) != 0) goto scaled_response;
            __asm {
                mov esi, captured.model
                mov ecx, dword ptr [esi + 013a7h]
                mov eax, dword ptr [ecx]
                call dword ptr [eax + 044h]
                mov query_result, eax
            }
            if (static_cast<std::uint8_t>(query_result)) {
                reinterpret_cast<TrackPitSelection*>(server_packet_field<void*>(captured.model, 0x21E8))->speed_004fff80();
                __asm {
                    mov esi, captured.model
                    fcomp dword ptr [esi + 01872h]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) goto scaled_response;
            }
            if (server_packet_field<std::uint32_t>(child, 0x14) == 0) {
                __asm {
                    mov esi, captured.model
                    fld dword ptr [coefficient_records_0074aa70 + pace_speed_limit_offset]
                    fmul dword ptr [track_pair_scale_006e9810]
                    fcomp dword ptr [esi + 01872h]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    sample = server_packet_field<std::uint32_t>(captured.model, 0x1BE6);
                    track_pair_mode_limit_0052b290(captured.model, server_packet_field<void*>(child, 0x1C), sample);
                    goto minimum_both;
                }
            }
            __asm {
                fld dword ptr [coefficient_records_0074aa70 + ai_pacing_distance_offset]
                fmul dword ptr [track_pair_three_006ea448]
                fstp sample
            }
            track_pair_limit_0052b120(captured.model, server_packet_field<void*>(child, 0x1C), sample);
            goto minimum_both;
        case 7:
            track_pair_limit_0052b120(captured.model, server_packet_field<void*>(child, 0x1C),
                server_packet_field<std::uint32_t>(child, 0xC));
            mode = server_packet_field<std::uint32_t>(child, 0x14);
            __asm fstp sample
            if (mode == 0) {
              other = server_packet_field<std::uint8_t*>(child, 0x1C);
              if (other != nr::physics::selected_model_00760b38) {
                track_pair_forward_wrap_00516daa(server_packet_field<std::uint32_t>(captured.model, 0x186A),
                    server_packet_field<std::uint32_t>(other, 0x186A));
                __asm {
                    fcomp dword ptr [audio_direction_power_006f1624]
                    fnstsw status
                }
                if (((status ^ (status >> 2)) & 0x100u) != 0) {
                    __asm {
                        mov esi, captured.model
                        fld dword ptr [coefficient_records_0074aa70 + pace_speed_limit_offset]
                        fadd dword ptr [track_constant_006ea478]
                        fmul dword ptr [track_pair_scale_006e9810]
                        fcomp dword ptr [esi + 01872h]
                        fnstsw status
                    }
                    if (((status ^ (status >> 2)) & 0x100u) != 0) {
                        track_pair_response_0052ac80(captured.model, server_packet_field<void*>(child, 0x1C), 0x40B27F1Cu);
                        __asm {
                            fcom sample
                            fnstsw status
                        }
                        if (((status ^ (status >> 2)) & 0x100u) != 0) { __asm fstp sample }
                        else { __asm fstp st(0) }
                    }
                }
            }
              }
            __asm {
                mov esi, captured.model
                fld sample
                fcomp dword ptr [esi + 01b75h]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0)
                server_packet_field<std::uint32_t>(captured.model, 0x1B75) = sample;
            __asm {
                mov esi, captured.model
                fld sample
                fcomp dword ptr [esi + 01b79h]
                fnstsw status
            }
            if (((status ^ (status >> 2)) & 0x100u) != 0)
                server_packet_field<std::uint32_t>(captured.model, 0x1B79) = sample;
            goto reset_child;
        default:
            return;
        }
    scaled_response:
        __asm {
            fld dword ptr [coefficient_records_0074aa70 + ai_pacing_distance_offset]
            fmul dword ptr [track_pair_three_006ea448]
            fstp sample
        }
        track_pair_scaled_response_0052b3d0(captured.model, server_packet_field<void*>(child, 0x1C), sample);
    minimum_both:
        __asm {
            mov esi, captured.model
            fcom dword ptr [esi + 01b75h]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) { __asm {
            mov esi, captured.model
            fst dword ptr [esi + 01b75h]
        } }
        __asm {
            mov esi, captured.model
            fcom dword ptr [esi + 01b79h]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) { __asm {
            mov esi, captured.model
            fstp dword ptr [esi + 01b79h]
        } }
        else { __asm fstp st(0) }
        return;
    minimum_first:
        __asm {
            mov esi, captured.model
            fcom dword ptr [esi + 01b75h]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) { __asm {
            mov esi, captured.model
            fstp dword ptr [esi + 01b75h]
        } }
        else { __asm fstp st(0) }
        return;
    }
reset_child:
    const auto flags = server_packet_field<std::uint8_t>(child, 0x48);
    server_packet_field<std::uint32_t>(child, 8) = 0;
    server_packet_field<std::uint32_t>(child, 4) = 0;
    server_packet_field<std::uint32_t>(child, 0) = 0;
    server_packet_field<std::uint32_t>(child, 0xC) = 0;
    server_packet_field<std::uint32_t>(child, 0x10) = 0;
    server_packet_field<std::uint32_t>(child, 0x14) = 0;
    server_packet_field<std::uint32_t>(child, 0x18) = 0;
    server_packet_field<std::uint32_t>(child, 0x1C) = 0;
    server_packet_field<std::uint32_t>(child, 0x20) = 0;
    server_packet_field<std::uint32_t>(child, 0x24) = 0;
    server_packet_field<std::uint8_t>(child, 0x48) = flags & 0xEFu;
}
}
