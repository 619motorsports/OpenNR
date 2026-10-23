#include "main_model_render_particles.h"
#include "core/random.h"
#include "core/game_server_session_engine.h"
#include "core/game_server_track_reset_providers.h"
#include "core/task_clock_math.h"
#include "network/socket_service.h"
#include "menus/audio_buffer_layout.h"
#include "physics/track_links.h"
#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using nr::physics::track_link_constant_006ea508;
using core::track_frame_origin_00e0b840;
using core::session_engine_scale_006ef640;
using core::track_reset_literal_006f49dc;
using menus::audio_fade_step_006ea4cc;
namespace particle_emission_detail {
struct Scratch {
    std::uint32_t time_step;
    float step[3];
    std::uint32_t current[3];
    float velocity[3];
    float jitter[3];
    std::uint32_t untouched;
    float origin_y, origin_z;
};
static_assert(sizeof(Scratch) == 0x40 && offsetof(Scratch, current) == 0x10);
static_assert(offsetof(Scratch, velocity) == 0x1C && offsetof(Scratch, jitter) == 0x28);
}

// NR2003.exe 00583150..00583167. The caller's pending time-step word is unused.
std::uint32_t __cdecl particle_emission_flags_00583150() {
    auto* configuration = core::background_configuration_0055a680();
    const auto options = *reinterpret_cast<volatile std::uint32_t*>(configuration + 0x4C);
    const auto flags = *reinterpret_cast<volatile std::uint32_t*>(particle_flags_00750130);
    return (options & 0x80000u) != 0 ? flags | 1u : flags;
}

// Readable body behind the native outer frame. This helper has no separate recovery credit.
static std::uint32_t __cdecl emit_particle_packet(
    volatile std::uint32_t* incoming, particle_emission_detail::Scratch* packet) {
    const auto rate = task_rate_005f7c50();
    __asm {
        mov edi, packet
        fild dword ptr rate
        fdivr dword ptr [track_one_006e97d8]
        fstp dword ptr [edi + 0]
    }
    if ((particle_emission_flags_00583150() & 1u) == 0) return 1;
    __asm {
        mov edi, packet
        mov ecx, incoming
        mov eax, [ecx + 4]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax]
        fstp dword ptr [edi + 1Ch]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax + 4]
        fstp dword ptr [edi + 20h]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax + 8]
        fstp dword ptr [edi + 24h]
        fld dword ptr [eax]
        fsub dword ptr [edi + 1Ch]
        fld dword ptr [eax + 4]
        fsub dword ptr [edi + 20h]
        fld dword ptr [eax + 8]
        fsub dword ptr [edi + 24h]
        fstp dword ptr [edi + 0Ch]
        fld dword ptr [track_frame_origin_00e0b840]
        fmul dword ptr [track_half_006ea44c]
        fld dword ptr [track_frame_origin_00e0b840 + 4]
        fmul dword ptr [track_half_006ea44c]
        fstp dword ptr [edi + 38h]
        fld dword ptr [track_frame_origin_00e0b840 + 8]
        fmul dword ptr [track_half_006ea44c]
        fstp dword ptr [edi + 3Ch]
        fxch st(2)
        fsub st(0), st(2)
        fstp dword ptr [edi + 4]
        fstp st(1)
        fsub dword ptr [edi + 38h]
        fld dword ptr [edi + 0Ch]
        fsub dword ptr [edi + 3Ch]
        fld dword ptr [edi + 0]
        fchs
        fld dword ptr [edi + 4]
        fmul st(0), st(1)
        fstp dword ptr [edi + 4]
        fxch st(2)
        fmul st(0), st(2)
        fstp dword ptr [edi + 8]
        fmulp st(1), st(0)
        fld st(0)
        fmul st(0), st(1)
        fld dword ptr [edi + 8]
        fmul dword ptr [edi + 8]
        faddp st(1), st(0)
        fld dword ptr [edi + 4]
        fmul dword ptr [edi + 4]
        faddp st(1), st(0)
        fsqrt
        fmul dword ptr [particle_spacing_006f6878]
        call core::ftol_006c5018
    }
    std::uint32_t count;
    __asm mov count, eax
    incoming[2] = count + 1u;
    __asm {
        mov edi, packet
        mov ecx, incoming
        mov eax, [ecx]
        fild dword ptr [ecx + 8]
        mov ecx, [eax]
        mov edx, [eax + 4]
        mov eax, [eax + 8]
        mov [edi + 10h], ecx
        fdivr dword ptr [track_one_006e97d8]
        mov [edi + 14h], edx
        mov [edi + 18h], eax
        fld dword ptr [edi + 4]
        fmul st(0), st(1)
        fstp dword ptr [edi + 4]
        fld dword ptr [edi + 8]
        fmul st(0), st(1)
        fstp dword ptr [edi + 8]
        fxch st(1)
        fmul st(0), st(1)
        fstp dword ptr [edi + 0Ch]
        fstp st(0)
        push 0
        call core::random_uniform_005f56b0
        fmul dword ptr [session_engine_scale_006ef640]
    }
    const auto kind = incoming[4];
    __asm {
        mov edi, packet
        fadd dword ptr [track_reset_literal_006f49dc]
        mov ecx, incoming
        fmul dword ptr [ecx + 0Ch]
        fstp dword ptr [ecx + 8]
    }
    spawn_model_render_particle_00583800(packet->current, packet->velocity, incoming[2], kind);
    __asm add esp, 4
    if (static_cast<std::int32_t>(count) <= 0) return 1;
    incoming[1] = reinterpret_cast<std::uintptr_t>(packet->step);
    incoming[0] = reinterpret_cast<std::uintptr_t>(packet->current);
    incoming[4] = reinterpret_cast<std::uintptr_t>(packet->current);
    do {
        __asm {
        mov edi, packet
            mov edx, incoming
            mov eax, [edx + 10h]
            mov ebx, [edx]
            mov ecx, [edx + 4]
            fld dword ptr [ebx]
            fadd dword ptr [ecx]
            fld dword ptr [ebx + 4]
            fadd dword ptr [ecx + 4]
            fld dword ptr [ebx + 8]
            fadd dword ptr [ecx + 8]
            fxch st(2)
            fstp dword ptr [eax]
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            push 0
            call core::random_uniform_005f56b0
            fmul dword ptr [audio_fade_step_006ea4cc]
            push 0
            fadd dword ptr [edi + 10h]
            fsub dword ptr [track_link_constant_006ea508]
            fstp dword ptr [edi + 28h]
            call core::random_uniform_005f56b0
            fmul dword ptr [audio_fade_step_006ea4cc]
            push 0
            fadd dword ptr [edi + 14h]
            fsub dword ptr [track_link_constant_006ea508]
            fstp dword ptr [edi + 2Ch]
            call core::random_uniform_005f56b0
            fmul dword ptr [audio_fade_step_006ea4cc]
            push 0
            fadd dword ptr [edi + 18h]
            fsub dword ptr [track_link_constant_006ea508]
            fstp dword ptr [edi + 30h]
            call core::random_uniform_005f56b0
            fmul dword ptr [session_engine_scale_006ef640]
            fadd dword ptr [track_reset_literal_006f49dc]
            mov ecx, incoming
            fmul dword ptr [ecx + 0Ch]
            fstp dword ptr [ecx + 8]
        }
        spawn_model_render_particle_00583800(packet->jitter, packet->velocity, incoming[2], kind);
        __asm add esp, 10h
        --count;
    } while (count != 0);
    return 1;
}

// NR2003.exe 005835B0..005837F3. Keep the exposed packet at entry ESP minus 40h.
__declspec(naked) std::uint32_t __cdecl emit_model_render_particles_005835b0(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 40h
        lea eax, [esp + 44h]
        lea edx, [esp]
        push edx
        push eax
        call emit_particle_packet
        add esp, 8
        add esp, 40h
        ret
    }
}

}
#pragma optimize("", on)
