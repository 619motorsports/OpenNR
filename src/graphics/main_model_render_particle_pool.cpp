#include "main_model_render_particles.h"
#include "core/game_server_track_initialize.h"
#include "menus/audio_buffer_layout.h"
#include "menus/sound_curves.h"
#include "physics/track_links.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "physics/track_coordinates.h"
#endif

#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
long double __cdecl crt_power_006c5750(long double base, long double exponent);

namespace {
const std::uint32_t particle_pool_limit_006eee54 = 0x4479c000;
const std::uint32_t track_zero_006e9454 = 0;
const std::uint32_t particle_merge_distance_006e94cc = 0x3dcccccd;
const std::uint32_t particle_merge_threshold_006f5868 = 0x3fa66666;
const std::uint32_t particle_merge_minimum_006f312c = 0x3089705f;
const std::uint32_t track_one_006e87d8 = 0x3f800000;
const std::uint64_t track_initial_power_006ee688 = 0x3fd5555555555555;
const std::uint64_t controller_step_constant_006e8830 = 0x4000000000000000;
const std::uint32_t particle_merge_scale_006f2814 = 0x43800000;
const std::uint32_t particle_merge_offset_006eee7c = 0x42000000;
const std::uint32_t track_half_006e944c = 0x3f000000;
}

// Adapt ST1=base, ST0=exponent to the extended Server power object.
__declspec(naked) void __cdecl particle_power_x87() {
    __asm {
        push ebp
        mov ebp, esp
        and esp, -16
        sub esp, 20h
        fstp tbyte ptr [esp + 10h]
        fstp tbyte ptr [esp]
        call crt_power_006c5750
        mov esp, ebp
        pop ebp
        ret
    }
}

#define PARTICLE_ALLOCATE ModelRenderParticlePool::allocate_00581e30
#define PARTICLE_MERGE merge_model_render_particle_00581f60
#define PARTICLE_LIMIT particle_pool_limit_006eee54
#define PARTICLE_ZERO track_zero_006e9454
#define PARTICLE_DISTANCE particle_merge_distance_006e94cc
#define PARTICLE_THRESHOLD particle_merge_threshold_006f5868
#define PARTICLE_MINIMUM particle_merge_minimum_006f312c
#define PARTICLE_ONE track_one_006e87d8
#define PARTICLE_EXPONENT track_initial_power_006ee688
#define PARTICLE_BASE controller_step_constant_006e8830
#define PARTICLE_POWER particle_power_x87
#define PARTICLE_SCALE particle_merge_scale_006f2814
#define PARTICLE_OFFSET particle_merge_offset_006eee7c
#define PARTICLE_HALF track_half_006e944c
#else
namespace nr2003::network {
using core::track_initial_power_006ef688;
using core::controller_step_constant_006e9830;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using menus::audio_fade_step_006ea4cc;
using menus::bezier_curve_slope_scale_006f3814;

alignas(4) const std::uint8_t particle_pool_limit_006efe54[]{0x00, 0xc0, 0x79, 0x44};
alignas(4) const std::uint8_t particle_merge_threshold_006f6868[]{0x66, 0x66, 0xa6, 0x3f};
alignas(4) const std::uint8_t particle_merge_minimum_006f412c[]{0x5f, 0x70, 0x89, 0x30};
alignas(4) const std::uint8_t particle_merge_offset_006efe7c[]{0x00, 0x00, 0x00, 0x42};

#define PARTICLE_ALLOCATE ModelRenderParticlePool::allocate_00582320
#define PARTICLE_MERGE merge_model_render_particle_00582450
#define PARTICLE_LIMIT particle_pool_limit_006efe54
#define PARTICLE_ZERO track_zero_006ea454
#define PARTICLE_DISTANCE audio_fade_step_006ea4cc
#define PARTICLE_THRESHOLD particle_merge_threshold_006f6868
#define PARTICLE_MINIMUM particle_merge_minimum_006f412c
#define PARTICLE_ONE track_one_006e97d8
#define PARTICLE_EXPONENT track_initial_power_006ef688
#define PARTICLE_BASE controller_step_constant_006e9830
#define PARTICLE_POWER core::crt_x87_pow_006c5c40
#define PARTICLE_SCALE bezier_curve_slope_scale_006f3814
#define PARTICLE_OFFSET particle_merge_offset_006efe7c
#define PARTICLE_HALF track_half_006ea44c
#endif

// Main 00582320..005823E2 / Server 00581E30..00581EF2.
// Publishing the output can change the pool itself.
std::uint32_t __thiscall PARTICLE_ALLOCATE(void** output, std::uint32_t mode) {
    auto* pool = reinterpret_cast<volatile std::uint32_t*>(this);
    auto* initial = reinterpret_cast<std::uint8_t*>(pool[0]);
    auto* result = reinterpret_cast<std::uint8_t* volatile*>(output);
    if (initial != nullptr) {
        *result = initial;
        auto* fresh = reinterpret_cast<std::uint8_t*>(pool[0]);
        pool[0] = *reinterpret_cast<volatile std::uint32_t*>(fresh + 0xA8);
        const auto count = pool[1];
        auto* chosen = *result;
        pool[1] = count + 1u;
        *reinterpret_cast<volatile std::uint32_t*>(chosen + 0xA8) = pool[2];
        *reinterpret_cast<volatile std::uint32_t*>(chosen + 0xAC) = 0;
        auto* head = reinterpret_cast<std::uint8_t*>(pool[2]);
        if (head != nullptr) {
            *reinterpret_cast<std::uint8_t* volatile*>(head + 0xAC) = chosen;
        } else {
            pool[3] = reinterpret_cast<std::uintptr_t>(chosen);
        }
        pool[2] = reinterpret_cast<std::uintptr_t>(chosen);
        return 1;
    }
    if (*reinterpret_cast<const volatile std::uint8_t*>(&mode) == 0) return 0;
    auto* cursor = reinterpret_cast<std::uint8_t*>(pool[2]);
    __asm fld dword ptr [PARTICLE_LIMIT]
    *result = nullptr;
    if (cursor == nullptr) {
        __asm fstp st(0)
        return 0;
    }
    do {
        std::uint16_t status;
        __asm {
            mov ecx, cursor
            fcom dword ptr [ecx]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100) == 0) {
            __asm {
                fstp st(0)
                mov ecx, cursor
                fld dword ptr [ecx]
            }
            *result = cursor;
        }
        cursor = *reinterpret_cast<std::uint8_t* volatile*>(cursor + 0xA8);
    } while (cursor != nullptr);
    auto* chosen = *result;
    __asm fstp st(0)
    if (chosen == nullptr) return 0;
    const auto kind = *reinterpret_cast<volatile std::int32_t*>(chosen + 0x28);
    if (kind > 0 && (kind <= 2 || kind == 16)) PARTICLE_MERGE(chosen);
    return 1;
}

namespace particle_merge_detail {
struct Scratch {
    std::uint32_t mass;
    std::uint32_t contribution;
    std::uint32_t neighbor_cursor;
    std::uint32_t reciprocal;
    std::uint32_t position;
    std::uint32_t delta[3];
    std::uint32_t coefficient[3];
};
static_assert(sizeof(Scratch) == 0x2C && offsetof(Scratch, delta) == 0x14);
static_assert(offsetof(Scratch, coefficient) == 0x20);
}

// Main 00582450..00582682 / Server 00581F60..00582192.
// Keep the target pointer after the argument word becomes scratch.
__declspec(noinline) void __cdecl PARTICLE_MERGE(void*) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    auto* target = reinterpret_cast<std::uint8_t*>(incoming[0]);
    auto* neighbors = reinterpret_cast<std::uint8_t* volatile*>(target + 0xB0);
    particle_merge_detail::Scratch scratch;
    __asm fld dword ptr [PARTICLE_ZERO]
    for (int index = 0; index != 3; ++index) {
        auto* neighbor = neighbors[index];
        if (neighbor == nullptr || *reinterpret_cast<volatile std::int32_t*>(neighbor + 0x28) < 0) continue;
        __asm {
            mov ecx, neighbor
            mov edi, target
            fld dword ptr [ecx + 2Ch]
            fsub dword ptr [edi + 2Ch]
            fstp dword ptr scratch.delta
            fld dword ptr [ecx + 30h]
            fsub dword ptr [edi + 30h]
            fstp dword ptr scratch.delta[4]
            fld dword ptr [ecx + 34h]
            fsub dword ptr [edi + 34h]
            fst dword ptr scratch.delta[8]
            fmul dword ptr scratch.delta[8]
            fld dword ptr scratch.delta[4]
            fmul dword ptr scratch.delta[4]
            faddp st(1), st(0)
            fld dword ptr scratch.delta
            fmul dword ptr scratch.delta
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [PARTICLE_DISTANCE]
            fnstsw ax
            test ah, 5
            jp distance_ready
            fstp st(0)
            fld dword ptr [PARTICLE_DISTANCE]
        distance_ready:
            fld dword ptr [edi + 14h]
            fadd dword ptr [ecx + 14h]
            fdivrp st(1), st(0)
            mov edx, index
            fst dword ptr scratch.coefficient[edx * 4]
            fcomp dword ptr [PARTICLE_THRESHOLD]
            fnstsw ax
            and eax, 4100h
            jnz coefficient_zero
            fld dword ptr [ecx + 14h]
            fdiv dword ptr [edi + 14h]
            fstp dword ptr scratch.coefficient[edx * 4]
            jmp coefficient_ready
        coefficient_zero:
            mov dword ptr scratch.coefficient[edx * 4], 0
        coefficient_ready:
            fadd dword ptr scratch.coefficient[edx * 4]
        }
    }
    std::uint16_t status;
    __asm {
        fcom dword ptr [PARTICLE_MINIMUM]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) != 0) {
        __asm fstp st(0)
        return;
    }
    __asm {
        fld dword ptr [PARTICLE_ONE]
        fdiv st(0), st(1)
        fstp dword ptr scratch.reciprocal
        fstp st(0)
    }
    for (int index = 0; index != 3; ++index) {
        auto* neighbor = neighbors[index];
        if (neighbor == nullptr || *reinterpret_cast<volatile std::int32_t*>(neighbor + 0x28) < 0) continue;
        __asm {
            mov esi, neighbor
            mov edi, target
            fld dword ptr [esi + 14h]
            fdiv dword ptr [edi + 14h]
            fcom dword ptr [PARTICLE_ONE]
            fnstsw ax
            and eax, 4100h
            jnz cube_ratio
            fstp st(0)
            fld dword ptr [PARTICLE_ONE]
            jmp ratio_ready
        cube_ratio:
            fld st(0)
            fmul st(0), st(1)
            fmulp st(1), st(0)
        ratio_ready:
            mov ebx, index
            fld dword ptr scratch.coefficient[ebx * 4]
            fmul dword ptr [edi + 8]
            fmul st(0), st(1)
            fmul dword ptr scratch.reciprocal
            fstp dword ptr scratch.contribution
            fstp st(0)
            fld dword ptr scratch.contribution
            fadd dword ptr [esi + 8]
            mov edx, incoming
            fst dword ptr [edx]
            fstp dword ptr [esi + 8]
            fld dword ptr [edx]
            fld qword ptr [PARTICLE_EXPONENT]
            call PARTICLE_POWER
            mov esi, neighbor
            fstp dword ptr [esi + 0Ch]
            fld qword ptr [PARTICLE_BASE]
            mov eax, [esi + 14h]
            mov edx, incoming
            fld dword ptr [edx]
            fmul dword ptr [esi + 20h]
            mov scratch.mass, eax
            fld dword ptr scratch.mass
            fmul dword ptr scratch.mass
            fdivp st(1), st(0)
            fchs
            call PARTICLE_POWER
            mov esi, neighbor
            fsubr dword ptr [PARTICLE_ONE]
            lea eax, [esi + 2Ch]
            lea ecx, scratch.delta
            mov edx, incoming
            mov [edx], ecx
            mov scratch.position, eax
            fmul dword ptr [PARTICLE_SCALE]
            fst dword ptr [esi + 10h]
            fsub dword ptr [PARTICLE_OFFSET]
            fmul dword ptr [PARTICLE_HALF]
            fstp dword ptr [esi]
            mov edi, target
            fld dword ptr [edi + 2Ch]
            fsub dword ptr [eax]
            fstp dword ptr scratch.delta
            fld dword ptr [edi + 30h]
            fsub dword ptr [eax + 4]
            fstp dword ptr scratch.delta[4]
            fld dword ptr [edi + 34h]
            fsub dword ptr [eax + 8]
            fstp dword ptr scratch.delta[8]
            fld dword ptr [PARTICLE_HALF]
            fdiv dword ptr [esi + 8]
            fmul dword ptr scratch.contribution
            fld dword ptr scratch.delta
            mov scratch.contribution, eax
            fmul st(0), st(1)
            fstp dword ptr scratch.delta
            fld dword ptr scratch.delta[4]
            fmul st(0), st(1)
            fstp dword ptr scratch.delta[4]
            fld dword ptr scratch.delta[8]
            fmul st(0), st(1)
            fstp dword ptr scratch.delta[8]
            fstp st(0)
            mov eax, scratch.position
            mov ebx, scratch.contribution
            mov edx, incoming
            mov ecx, [edx]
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
    }
}
}
#pragma optimize("", on)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif

// CRT slot 2828: Main 005823F0 -> 00582400 / Server 00581F00 -> 00581F10.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl cpp_initializer_00581f00() {
    auto* storage = server_zero_state_00760000 + (0x00d69648 - 0x00760000);
#else
void __cdecl cpp_initializer_005823f0() {
    auto* storage = main_zero_state_00761000 + (0x00d6a5d8 - 0x00761000);
#endif
    auto* pool = reinterpret_cast<volatile std::uint32_t*>(storage);
    pool[3] = 0;
    pool[2] = 0;
    pool[1] = 0;
    pool[0] = 0;
    auto* node = storage + 0x10;
    for (unsigned index = 0; index != 255; ++index, node += 0xBC) {
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x28) = 0xffffffffu;
        *reinterpret_cast<volatile std::uint32_t*>(node + 0xA8) = pool[0];
        pool[0] = reinterpret_cast<std::uintptr_t>(node);
    }
}
}
