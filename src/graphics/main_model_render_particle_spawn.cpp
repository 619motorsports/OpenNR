#include "main_model_render_particles.h"
#include "core/random.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_model_damage_adjust.h"
#include "menus/sound_curves.h"
#include "physics/track_links.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::core {
double __cdecl server_random_uniform_005f51c0(std::uint32_t);
}
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
constexpr auto* particle_head = server_zero_state_00760000 + (0x00d69650 - 0x00760000);
const std::uint64_t particle_type_chance = 0x3fc999999999999a; // 006EE720
const std::uint64_t particle_power_exponent = 0x3fd5555555555555; // 006EE688
const std::uint64_t particle_power_base = 0x4000000000000000; // 006E8830
const std::uint32_t particle_random_scale = 0x3ecccccd; // 006E9470
const std::uint32_t particle_half = 0x3f000000; // 006E944C
const std::uint32_t particle_one = 0x3f800000; // 006E87D8
const std::uint32_t particle_result_scale = 0x43800000; // 006F2814
}
#define SPAWN_POOL_HOME server_zero_state_00760000 + 609648h
#define SPAWN_ALLOCATE ModelRenderParticlePool::allocate_00581e30
#define SPAWN_PARTICLE spawn_model_render_particle_00583310
#define SPAWN_NEIGHBORS find_model_render_particle_neighbors_00583440
#define SPAWN_UNIFORM core::server_random_uniform_005f51c0
#define SPAWN_POWER particle_power_x87
#else
namespace nr2003::network {
using core::track_object_free_00d6a5d8;
constexpr auto* particle_head = core::track_object_head_00d6a5e0;
#define particle_type_chance core::controller_step_constant_006ef720
#define particle_power_exponent core::track_initial_power_006ef688
#define particle_power_base core::controller_step_constant_006e9830
#define particle_random_scale core::damage_selection_threshold_006ea470
#define particle_half nr::physics::track_half_006ea44c
#define particle_one nr::physics::track_one_006e97d8
#define particle_result_scale menus::bezier_curve_slope_scale_006f3814
#define SPAWN_POOL_HOME track_object_free_00d6a5d8
#define SPAWN_ALLOCATE ModelRenderParticlePool::allocate_00582320
#define SPAWN_PARTICLE spawn_model_render_particle_00583800
#define SPAWN_NEIGHBORS find_model_render_particle_neighbors_00583930
#define SPAWN_UNIFORM core::random_uniform_005f56b0
#define SPAWN_POWER core::crt_x87_pow_006c5c40
#endif

// Both images copy the packet in the same order after allocation.
static void __cdecl initialize_particle_packet(volatile std::uint32_t* incoming, std::uint8_t* node) {
    auto* position = reinterpret_cast<volatile std::uint32_t*>(incoming[0]);
    const auto x = position[0];
    auto kind = incoming[3];
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x2C) = x;
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x30) = position[1];
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x34) = position[2];
    if (kind == 2) {
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x20) = 0x3FC00000;
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x24) = 0x40200000;
    } else if (kind == 16) {
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x20) = 0x40200000;
        // The kind changes after both size words are visible to the random call.
        std::uint16_t status;
        __asm {
            push 0
            mov esi, node
            mov dword ptr [esi + 24h], 40400000h
            call SPAWN_UNIFORM
            fcomp qword ptr [particle_type_chance]
            add esp, 4
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x0500) == 0x0100) kind = 1;
    } else {
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x20) = 0x40400000;
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x24) = 0x40800000;
    }
    auto* velocity = reinterpret_cast<volatile std::uint32_t*>(incoming[1]);
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x28) = kind;
    __asm {
        mov ecx, incoming
        fld dword ptr [ecx + 8]
        mov edx, velocity
        mov eax, [edx]
        mov esi, node
        fld qword ptr [particle_power_exponent]
        mov [esi + 44h], eax
        mov eax, [edx + 4]
        mov [esi + 48h], eax
        mov edx, [edx + 8]
        mov eax, [ecx + 8]
        mov [esi + 4Ch], edx
        mov [esi + 8], eax
        call SPAWN_POWER
        mov esi, node
        fstp dword ptr [esi + 0Ch]
        push 0
        call SPAWN_UNIFORM
        fmul dword ptr [particle_random_scale]
        fadd dword ptr [particle_half]
        mov ecx, incoming
        mov esi, node
        fst dword ptr [ecx + 8]
        fstp dword ptr [esi + 14h]
        fld qword ptr [particle_power_base]
        fld dword ptr [esi + 20h]
        fmul dword ptr [esi + 8]
        fld dword ptr [ecx + 8]
        fmul dword ptr [ecx + 8]
        fdivp st(1), st(0)
        fchs
        call SPAWN_POWER
        mov esi, node
        fsubr dword ptr [particle_one]
        push esi
        fmul dword ptr [particle_result_scale]
        fstp dword ptr [esi + 10h]
        mov dword ptr [esi + 1Ch], 0
        mov dword ptr [esi], 447A0000h
        call SPAWN_NEIGHBORS
        add esp, 8
    }
}

// NR2003.exe 00583800..0058392A and server.exe 00583310..0058343A.
// The allocator receives the saved ECX word at the original entry ESP minus four.
__declspec(naked) std::uint32_t __cdecl SPAWN_PARTICLE(
    void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push ecx
        lea eax, [esp]
        push 1
        push eax
        mov ecx, offset SPAWN_POOL_HOME
        call SPAWN_ALLOCATE
        test eax, eax
        jz allocation_failed
        lea eax, [esp + 8]
        push dword ptr [esp]
        push eax
        call initialize_particle_packet
        add esp, 8
        mov eax, 1
        pop ecx
        ret
    allocation_failed:
        xor eax, eax
        pop ecx
        ret
    }
}

// NR2003.exe 00583930..005839FE and server.exe 00583440..0058350E.
// Only inserted distances are rounded to float.
void __cdecl SPAWN_NEIGHBORS(void* particle) {
    auto* target = static_cast<std::uint8_t*>(particle);
    volatile std::uint32_t distance_bounds[3];
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB0) = 0;
    distance_bounds[0] = 0x441C4000;
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB4) = 0;
    distance_bounds[1] = 0x441C4000;
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB8) = 0;
    auto* cursor = *reinterpret_cast<std::uint8_t* volatile*>(particle_head);
    distance_bounds[2] = 0x441C4000;
    for (; cursor != nullptr; cursor = *reinterpret_cast<std::uint8_t* volatile*>(cursor + 0xA8)) {
        if (cursor == target) continue;
        const auto candidate_kind = *reinterpret_cast<volatile std::uint32_t*>(cursor + 0x28);
        const auto target_kind = *reinterpret_cast<volatile std::uint32_t*>(target + 0x28);
        if (candidate_kind != target_kind) continue;

        __asm {
            mov esi, cursor
            mov edi, target
            fld dword ptr [esi + 2Ch]
            fsub dword ptr [edi + 2Ch]
            fld dword ptr [esi + 30h]
            fsub dword ptr [edi + 30h]
            fld dword ptr [esi + 34h]
            fsub dword ptr [edi + 34h]
            fld st(0)
            fmul st(0), st(1)
            fld st(3)
            fmul st(0), st(4)
            faddp st(1), st(0)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fstp st(3)
            fstp st(0)
            fstp st(0)
        }
        int index = 0;
        for (; index != 3; ++index) {
            std::uint16_t status;
            __asm {
                mov ecx, index
                fcom dword ptr distance_bounds[ecx * 4]
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x0500) == 0x0100) break;
        }
        if (index != 3) {
            for (int slot = 2; slot > index; --slot) {
                *reinterpret_cast<volatile std::uint32_t*>(target + 0xB0 + 4 * slot) =
                    *reinterpret_cast<volatile std::uint32_t*>(target + 0xAC + 4 * slot);
                distance_bounds[slot] = distance_bounds[slot - 1];
            }
            __asm {
                mov ecx, index
                fstp dword ptr distance_bounds[ecx * 4]
            }
            *reinterpret_cast<std::uint8_t* volatile*>(target + 0xB0 + 4 * index) = cursor;
        } else {
            __asm fstp st(0)
        }
    }
}
}
#pragma optimize("", on)
