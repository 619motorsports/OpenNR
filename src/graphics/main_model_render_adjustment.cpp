#include "main_model_render_transform.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_model_damage_adjust.h"
#include "core/platform_input.h"
#include "menus/audio_tick.h"
#include "physics/track_coordinates.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using core::damage_selection_threshold_006ea470;
using core::input_span_threshold_006e9824;
namespace render_adjustment_detail {
template<class T> volatile T& field(const void* p, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
}
using render_adjustment_detail::field;

// NR2003.exe 00563530..005635B1. C0/C2 predicates retain the native unordered paths.
void __cdecl model_render_strength_00563530(void* model_home, void* packet_home) {
    void* volatile packet = packet_home;
    void* volatile model = model_home;
    if (!packet) packet = core::server_model_packet_00592db0(static_cast<std::uint8_t*>(model));
    std::uint16_t status;
    __asm {
        mov eax, packet
        fld dword ptr [eax + 58h]
        fadd dword ptr [eax + 4ch]
        fcom dword ptr [track_one_006e97d8]
        fnstsw ax
        mov status, ax
    }
    bool enabled = true;
    if ((status & 0x4100u) == 0) {
        __asm {
            fstp st(0)
            fld dword ptr [track_one_006e97d8]
        }
    } else {
        __asm {
            fcom dword ptr [damage_selection_threshold_006ea470]
            fnstsw ax
            mov status, ax
        }
        enabled = (status & 0x4100u) == 0;
    }
    if (enabled) {
        __asm {
            mov esi, model
            fld dword ptr [esi + 1510h]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status, ax
        }
        enabled = (status & 0x4100u) == 0;
    }
    if (enabled) {
        __asm {
            mov esi, model
            fld dword ptr [esi + 1510h]
            fcom dword ptr [input_span_threshold_006e9824]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x500u) == 0x100u) {
            __asm {
                fstp st(0)
                fld dword ptr [input_span_threshold_006e9824]
            }
        }
        __asm fmulp st(1), st(0)
    } else {
        __asm {
            fstp st(0)
            fld dword ptr [track_zero_006ea454]
        }
    }
}

// NR2003.exe 005634A0..00563526. The first public word becomes the frame pointer.
__declspec(noinline) void __cdecl model_render_direction_005634a0(void*, void*) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    const auto old_guard = field<std::uint8_t>(model_render_guard_00c08764);
    if ((old_guard & 1u) == 0) {
        __asm {
            fld dword ptr [model_render_constant_006f5d00]
            fmul dword ptr [model_render_constant_006f5e24]
        }
        field<std::uint32_t>(model_render_direction_00c5345c, 4) = 0;
        field<std::uint8_t>(model_render_guard_00c08764) = old_guard | 1u;
        field<std::uint32_t>(model_render_direction_00c5345c, 8) = 0;
        __asm fstp dword ptr [model_render_direction_00c5345c]
    }
    auto* model = reinterpret_cast<void*>(incoming[0]);
    auto* output = reinterpret_cast<float*>(incoming[1]);
    auto* frame = field<std::uint8_t*>(model, 0x5AE);
    incoming[0] = reinterpret_cast<std::uintptr_t>(frame);
    menus::transform_audio_voice_vector_005f6d20(output,
        reinterpret_cast<const float*>(frame + 0x58), reinterpret_cast<const float*>(model_render_direction_00c5345c));
    auto* destination = reinterpret_cast<void*>(incoming[1]);
    auto* captured_frame = reinterpret_cast<void*>(incoming[0]);
    auto* source = reinterpret_cast<void*>(incoming[1]);
    __asm {
        mov ebx, captured_frame
        mov ecx, source
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        mov eax, destination
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
    }
}

// NR2003.exe 00564B80..00564BDC. Store the float into the actual first public home.
__declspec(noinline) void __cdecl adjust_model_render_frame_00564b80(void*, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    void* volatile model = reinterpret_cast<void*>(incoming[0]);
    auto* packet = core::server_model_packet_00592db0(static_cast<std::uint8_t*>(model));
    std::uint16_t status;
    __asm {
        push packet
        push model
        call model_render_strength_00563530
        mov ecx, incoming
        fst dword ptr [ecx]
        fcomp dword ptr [track_zero_006ea454]
        add esp, 8
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) != 0) return;
    std::uint32_t vector[3];
    auto* volatile frame = field<std::uint8_t*>(model, 0x5AE);
    model_render_direction_005634a0(model, vector);
    const auto strength = incoming[0];
    const auto bank = field<std::uint32_t>(frame, 0x3C);
    emit_model_render_adjustment_00583a00(vector, frame + 0xC, bank, strength);
}

// NR2003.exe 00583A00..00583A1E. The bank word is intentionally unused.
std::uint32_t __cdecl emit_model_render_adjustment_00583a00(void* position, void* velocity,
    std::uint32_t, std::uint32_t strength) {
    const auto captured_strength = strength;
    auto* captured_velocity = velocity;
    auto* captured_position = position;
    return emit_model_render_particles_005835b0(captured_position, captured_velocity, 0x3E4CCCCD, captured_strength, 0x10);
}
}
#pragma optimize("", on)
