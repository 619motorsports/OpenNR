#include "game_server_track_notify_gates.h"

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_half_006ea44c;
using nr::physics::surface_three_quarters_006ed6c8;

// NR2003.exe 00401A00, 73 bytes. The model remains captured across both mode queries.
__declspec(noinline) void __thiscall TrackNotifyModel::limit_00401a00() {
    auto* volatile model = reinterpret_cast<std::uint8_t*>(this);
    if (nr::physics::race_mode_005099b0() == 7 && track_session_rules_00415210()->mode_00417fc0() != 7) {
        __asm {
            fld dword ptr [coefficient_records_0074aa70 + pace_speed_limit_offset]
            fmul dword ptr [track_pair_scale_006e9810]
        }
        return;
    }
    __asm {
        mov esi, model
        mov eax, dword ptr [esi + 0186eh]
        mov edx, dword ptr [track_notify_rows_00749378]
        lea ecx, [eax * 8]
        sub ecx, eax
        mov eax, dword ptr [edx]
        fld dword ptr [eax + ecx * 4 + 018h]
    }
}

// NR2003.exe 0052AB30, 87 bytes. The actual incoming word becomes the raw lateral value.
__declspec(noinline) std::uint32_t __cdecl track_model_notify_default_0052ab30(void* input) {
    auto* volatile model = static_cast<std::uint8_t*>(input);
    std::uint32_t absolute;
    std::uint16_t status;
    __asm {
        mov esi, model
        mov eax, dword ptr [esi + 018a6h]
        mov input, eax
        mov eax, input
        and eax, 07fffffffh
        mov absolute, eax
        fld absolute
        fcomp dword ptr [track_neighbor_lateral_006f5184]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) return 1;
    reinterpret_cast<TrackNotifyModel*>(model)->limit_00401a00();
    __asm {
        mov esi, model
        fdivr dword ptr [esi + 01872h]
        fcomp dword ptr [surface_three_quarters_006ed6c8]
        fnstsw status
    }
    return ((status ^ (status >> 2)) & 0x100u) != 0;
}

// NR2003.exe 0052AB90, 36 bytes. The fallback must share the caller's actual argument word.
__declspec(naked) std::uint8_t __cdecl track_model_notify_enabled_0052ab90(void*) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov cl, byte ptr [eax + 059bh]
        test cl, cl
        jz fallback
        mov ecx, dword ptr [eax + 013a7h]
        push eax
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 028h]
        _emit 0c3h
    fallback:
        mov dword ptr [esp + 4], eax
        jmp track_model_notify_default_0052ab30
    }
}

// NR2003.exe 0052A860, 207 bytes. The second actual incoming word becomes the rounded limit.
__declspec(noinline) std::uint8_t __cdecl track_pair_notify_gate_0052a860(void* input_first, void* input_second) {
    struct Capture { std::uint8_t* first; std::uint8_t* second; std::uint16_t status; };
    volatile Capture saved = {static_cast<std::uint8_t*>(input_first), static_cast<std::uint8_t*>(input_second)};
    if (track_pair_notify_0052abc0(saved.first, saved.second)) return 1;
    if (server_packet_field<std::uint8_t>(saved.first, 0x59B)) {
        __asm {
            mov esi, saved.first
            mov edi, saved.second
            mov ecx, dword ptr [esi + 013b3h]
            mov edx, dword ptr [edi + 0186eh]
            push edx
            push esi
            mov eax, dword ptr [ecx]
            call dword ptr [eax + 020h]
            mov esi, saved.first
            mov ecx, dword ptr [esi + 013b3h]
            fstp input_second
            push esi
            mov eax, dword ptr [ecx]
            call dword ptr [eax + 034h]
        }
    } else {
        __asm {
            mov esi, saved.first
            mov edi, saved.second
            mov ecx, dword ptr [edi + 0186eh]
            push ecx
            push esi
            mov ecx, offset track_pair_default_00bd7954
            call TrackPairDefault::limit_00527560
            fstp input_second
            mov esi, saved.first
            push esi
            mov ecx, offset track_pair_default_00bd7954
            call TrackPairDefault::scale_00527970
        }
    }
    __asm {
        fmul input_second
        fld dword ptr [track_notify_speed_limit_006f49d8]
        fld input_second
        fcomp st(2)
        fnstsw saved.status
    }
    if ((saved.status & 0x4100u) == 0) {
        __asm {
            fstp st(0)
            fld input_second
            fsub st(0), st(1)
            fmul dword ptr [track_half_006ea44c]
            fsubr dword ptr [track_notify_speed_limit_006f49d8]
            fcom dword ptr [track_pair_two_006ea450]
            fnstsw saved.status
        }
        if (((saved.status ^ (saved.status >> 2)) & 0x100u) != 0) {
            __asm {
                fstp st(0)
                fld dword ptr [track_pair_two_006ea450]
            }
        }
    }
    __asm {
        mov edi, saved.second
        fadd dword ptr [edi + 01872h]
        fxch st(1)
        fcompp
        fnstsw saved.status
    }
    return (saved.status & 0x4100u) == 0;
}

// NR2003.exe 0052A6E0, 377 bytes. Both actual incoming words retain their native scratch aliases.
__declspec(noinline) std::uint8_t __cdecl track_pair_lateral_gate_0052a6e0(void* input_first, void* input_second) {
    struct Capture { std::uint8_t* first; std::uint8_t* second; };
    volatile Capture saved = {static_cast<std::uint8_t*>(input_first), static_cast<std::uint8_t*>(input_second)};
    std::uint32_t index;
    __asm {
        mov esi, saved.first
        mov edi, saved.second
        fld dword ptr [esi + 01872h]
        fmul dword ptr [esi + 01b8dh]
        push ecx
        fadd dword ptr [edi + 0186ah]
        fstp dword ptr [esp]
        call track_position_wrap_0051700a
        fld dword ptr [track_cache_wrap_00bd79d0]
        fmul st(0), st(1)
        add esp, 4
        fstp input_first
        fstp st(0)
        fld input_first
        fistp input_second
        mov esi, saved.first
        mov edi, saved.second
        fld dword ptr [esi + 01b8dh]
        fadd dword ptr [track_child_forward_scale_006f410c]
        push ecx
        fmul dword ptr [esi + 01872h]
        fadd dword ptr [edi + 0186ah]
        fstp dword ptr [esp]
        call track_position_wrap_0051700a
        fld dword ptr [track_cache_wrap_00bd79d0]
        fmul st(0), st(1)
        add esp, 4
        fstp input_first
        fstp st(0)
        fld input_first
        fistp index
    }
    if (server_packet_field<std::uint8_t>(saved.first, 0x59B)) {
        __asm {
            mov esi, saved.first
            push esi
            mov ecx, dword ptr [esi + 013b3h]
            mov eax, dword ptr [ecx]
            call dword ptr [eax + 034h]
            mov esi, saved.first
            mov ecx, dword ptr [esi + 013b3h]
            mov eax, input_second
            fstp input_first
            mov edx, dword ptr [ecx]
            push eax
            push esi
            call dword ptr [edx + 020h]
            fmul input_first
            mov esi, saved.first
            mov ecx, dword ptr [esi + 013b3h]
            mov eax, index
            push eax
            push esi
            mov edx, dword ptr [ecx]
            fstp input_second
            call dword ptr [edx + 020h]
        }
    } else {
        __asm {
            mov esi, saved.first
            push esi
            mov ecx, offset track_pair_default_00bd7954
            call TrackPairDefault::scale_00527970
            mov edx, input_second
            fstp input_first
            push edx
            push esi
            mov ecx, offset track_pair_default_00bd7954
            call TrackPairDefault::limit_00527560
            fmul input_first
            mov eax, index
            push eax
            push esi
            mov ecx, offset track_pair_default_00bd7954
            fstp input_second
            call TrackPairDefault::limit_00527560
        }
    }
    std::uint16_t status;
    __asm {
        fmul input_first
        fld input_second
        fcomp st(1)
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            mov ecx, input_second
            fstp st(0)
            mov input_first, ecx
        }
    } else {
        __asm fstp input_first
    }
    __asm {
        mov edi, saved.second
        fld dword ptr [edi + 01872h]
        fcomp input_first
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) == 0) return 0;
    __asm {
        mov edi, saved.second
        mov esi, saved.first
        mov edx, dword ptr [edi + 0186ah]
        mov eax, dword ptr [esi + 0186ah]
        push edx
        push eax
        call track_pair_forward_wrap_00516daa
        fld input_first
        mov edi, saved.second
        fsub dword ptr [edi + 01872h]
        add esp, 8
        fdivp st(1), st(0)
        fcomp dword ptr [track_notify_time_006f5174]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) == 0) return 0;
    __asm {
        mov edi, saved.second
        fld dword ptr [edi + 01872h]
        fadd dword ptr [track_notify_speed_bias_006f49e4]
        fcomp input_first
        fnstsw status
    }
    return ((status ^ (status >> 2)) & 0x100u) != 0;
}
}
