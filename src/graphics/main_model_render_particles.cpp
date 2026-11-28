#include "main_model_render_particles.h"
#include "core/random.h"
#include "core/game_server_session_engine.h"
#include "core/game_server_track_step.h"
#include "core/game_server_track_reset_providers.h"
#include "core/task_clock_math.h"
#include "network/socket_service.h"
#include "menus/audio_buffer_layout.h"
#include "physics/track_links.h"
#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::core {
double __cdecl server_random_uniform_005f51c0(std::uint32_t);
}

namespace nr2003::server {
std::int32_t __cdecl task_get_rate_005f7760();
const std::uint8_t* __cdecl background_configuration_0055a190();
extern std::uint8_t server_zero_state_00760000[0x84f000];

std::uint32_t particle_flags_0074f198 = 0xffffffffu;

namespace {
constexpr auto* frame_origin = server_zero_state_00760000 + (0x00e0a8b0 - 0x00760000);
// Exact Server .rdata words, addressed as Float32 by x87.
const std::uint32_t track_one_006e87d8 = 0x3f800000;
const std::uint32_t track_half_006e944c = 0x3f000000;
const std::uint32_t particle_jitter_006e94cc = 0x3dcccccd;
const std::uint32_t particle_jitter_bias_006e9508 = 0x3d4ccccd;
const std::uint32_t particle_strength_scale_006ee640 = 0x3e99999a;
const std::uint32_t particle_strength_bias_006f39dc = 0x3f59999a;
const std::uint32_t particle_spacing_006f5878 = 0x3faaaaab;
#pragma pack(push, 1)
struct ConfigurationWord { std::uint32_t value; };
#pragma pack(pop)
}

// server.exe 00582C60..00582C77. The configuration can force bit zero.
std::uint32_t __cdecl particle_emission_flags_00582c60() {
    const auto* configuration = background_configuration_0055a190();
    const auto options = reinterpret_cast<const volatile ConfigurationWord*>(configuration + 0x4c)->value;
    const auto flags = static_cast<const volatile std::uint32_t&>(particle_flags_0074f198);
    return (options & 0x80000u) != 0 ? flags | 1u : flags;
}

#define EMITTER emit_model_render_particles_005830c0
#define TASK_RATE task_get_rate_005f7760
#define FLAGS particle_emission_flags_00582c60
#define SPAWN spawn_model_render_particle_00583310
#define UNIFORM core::server_random_uniform_005f51c0
#define ONE track_one_006e87d8
#define HALF track_half_006e944c
#define JITTER particle_jitter_006e94cc
#define JITTER_BIAS particle_jitter_bias_006e9508
#define STRENGTH_SCALE particle_strength_scale_006ee640
#define STRENGTH_BIAS particle_strength_bias_006f39dc
#define SPACING particle_spacing_006f5878
#else
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using nr::physics::track_link_constant_006ea508;
using core::track_frame_origin_00e0b840;
using core::controller_step_constant_006ef640;
using core::track_reset_literal_006f49dc;
using menus::audio_fade_step_006ea4cc;
constexpr auto* frame_origin = track_frame_origin_00e0b840;
#define EMITTER emit_model_render_particles_005835b0
#define TASK_RATE task_rate_005f7c50
#define FLAGS particle_emission_flags_00583150
#define SPAWN spawn_model_render_particle_00583800
#define UNIFORM core::random_uniform_005f56b0
#define ONE track_one_006e97d8
#define HALF track_half_006ea44c
#define JITTER audio_fade_step_006ea4cc
#define JITTER_BIAS track_link_constant_006ea508
#define STRENGTH_SCALE controller_step_constant_006ef640
#define STRENGTH_BIAS track_reset_literal_006f49dc
#define SPACING particle_spacing_006f6878
// NR2003.exe 00583150..00583167. The caller's pending time-step word is unused.
std::uint32_t __cdecl particle_emission_flags_00583150() {
    auto* configuration = core::background_configuration_0055a680();
    const auto options = *reinterpret_cast<volatile std::uint32_t*>(configuration + 0x4C);
    const auto flags = *reinterpret_cast<volatile std::uint32_t*>(particle_flags_00750130);
    return (options & 0x80000u) != 0 ? flags | 1u : flags;
}

#endif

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

// Readable body behind the native outer frame. This helper has no separate recovery credit.
static std::uint32_t __cdecl emit_particle_packet(
    volatile std::uint32_t* incoming, particle_emission_detail::Scratch* packet) {
    packet->time_step = static_cast<std::uint32_t>(TASK_RATE());
    __asm {
        mov edi, packet
        fild dword ptr [edi + 0]
        fdivr dword ptr [ONE]
        fstp dword ptr [edi + 0]
    }
    if ((FLAGS() & 1u) == 0) return 1;

    const auto* const origin = frame_origin;
    std::uint32_t count;
#if defined(NR2003_SERVER_FOREGROUND)
    std::uint16_t saved_control, truncate_control;
    std::int64_t converted_count;
#endif
    // Z stays wide for length, but the packet keeps the raw Z difference
    // for the subsequent step division.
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
        mov eax, origin
        fld dword ptr [eax]
        fmul dword ptr [HALF]
        fld dword ptr [eax + 4]
        fmul dword ptr [HALF]
        fstp dword ptr [edi + 38h]
        fld dword ptr [eax + 8]
        fmul dword ptr [HALF]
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
        fmul dword ptr [SPACING]
#if defined(NR2003_SERVER_FOREGROUND)
        // 006C4B28..006C4B4E: signed qword conversion, then use only EAX.
        fstcw word ptr saved_control
        fwait
        mov ax, word ptr saved_control
        or ah, 0Ch
        mov word ptr truncate_control, ax
        fldcw word ptr truncate_control
        fistp qword ptr converted_count
        fldcw word ptr saved_control
        mov eax, dword ptr converted_count
#else
        call core::_ftol
#endif
        mov count, eax
    }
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
        fdivr dword ptr [ONE]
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
        call UNIFORM
        add esp, 4
        fmul dword ptr [STRENGTH_SCALE]
    }
    const auto kind = incoming[4];
    __asm {
        fadd dword ptr [STRENGTH_BIAS]
        mov ecx, incoming
        fmul dword ptr [ecx + 0Ch]
        fstp dword ptr [ecx + 8]
    }
    SPAWN(packet->current, packet->velocity, incoming[2], kind);
    if (static_cast<std::int32_t>(count) <= 0) return 1;
    incoming[1] = reinterpret_cast<std::uintptr_t>(packet->step);
    incoming[0] = reinterpret_cast<std::uintptr_t>(packet->current);
    incoming[4] = reinterpret_cast<std::uintptr_t>(packet->current);
    do {
        __asm {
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
        }
        // Keep all three position reads ahead of the stores above. Each
        // jitter draw then uses the newly stored component as a memory operand.
        for (unsigned axis = 0; axis != 3; ++axis) {
            __asm {
                push 0
                call UNIFORM
                add esp, 4
                mov edi, packet
                mov eax, axis
                fmul dword ptr [JITTER]
                fadd dword ptr [edi + eax*4 + 10h]
                fsub dword ptr [JITTER_BIAS]
                fstp dword ptr [edi + eax*4 + 28h]
            }
        }
        __asm {
            push 0
            call UNIFORM
            add esp, 4
            fmul dword ptr [STRENGTH_SCALE]
            fadd dword ptr [STRENGTH_BIAS]
            mov ecx, incoming
            fmul dword ptr [ecx + 0Ch]
            fstp dword ptr [ecx + 8]
        }
        SPAWN(packet->jitter, packet->velocity, incoming[2], kind);
        --count;
    } while (count != 0);
    return 1;
}

// Main 005835B0..005837F3 / Server 005830C0..00583303.
// The exposed packet starts at entry ESP minus 40h.
__declspec(naked) std::uint32_t __cdecl EMITTER(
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
