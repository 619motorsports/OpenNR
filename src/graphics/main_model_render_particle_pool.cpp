#include "main_model_render_particles.h"
#include "core/game_server_track_initialize.h"
#include "menus/audio_buffer_layout.h"
#include "menus/sound_curves.h"
#include "physics/track_links.h"
#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using core::track_initial_power_006ef688;
using core::track_child_power_base_006e9830;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using menus::audio_fade_step_006ea4cc;
using menus::bezier_curve_slope_scale_006f3814;

alignas(4) const std::uint8_t particle_pool_limit_006efe54[]{0x00, 0xc0, 0x79, 0x44};
alignas(4) const std::uint8_t particle_merge_threshold_006f6868[]{0x66, 0x66, 0xa6, 0x3f};
alignas(4) const std::uint8_t particle_merge_minimum_006f412c[]{0x5f, 0x70, 0x89, 0x30};
alignas(4) const std::uint8_t particle_merge_offset_006efe7c[]{0x00, 0x00, 0x00, 0x42};


// NR2003.exe 00582320..005823E2. Publishing the output can change the pool itself.
std::uint32_t __thiscall ModelRenderParticlePool::allocate_00582320(
    void** output, std::uint32_t mode) {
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
    if ((mode & 0xFFu) == 0) return 0;
    auto* cursor = reinterpret_cast<std::uint8_t*>(pool[2]);
    __asm fld dword ptr [particle_pool_limit_006efe54]
    *result = nullptr;
    while (cursor != nullptr) {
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
    }
    auto* chosen = *result;
    __asm fstp st(0)
    if (chosen == nullptr) return 0;
    const auto kind = *reinterpret_cast<volatile std::int32_t*>(chosen + 0x28);
    if (kind > 0 && (kind <= 2 || kind == 16)) merge_model_render_particle_00582450(chosen);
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

// NR2003.exe 00582450..00582682. Keep the captured target when its public word becomes scratch.
__declspec(noinline) void __cdecl merge_model_render_particle_00582450(void*) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    auto* target = reinterpret_cast<std::uint8_t*>(incoming[0]);
    auto* neighbors = reinterpret_cast<std::uint8_t* volatile*>(target + 0xB0);
    particle_merge_detail::Scratch scratch;
    __asm fld dword ptr [track_zero_006ea454]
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
            fcom dword ptr [audio_fade_step_006ea4cc]
            fnstsw ax
            test ah, 5
            jp distance_ready
            fstp st(0)
            fld dword ptr [audio_fade_step_006ea4cc]
        distance_ready:
            fld dword ptr [edi + 14h]
            fadd dword ptr [ecx + 14h]
            fdivrp st(1), st(0)
            mov edx, index
            fst dword ptr scratch.coefficient[edx * 4]
            fcomp dword ptr [particle_merge_threshold_006f6868]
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
        fcom dword ptr [particle_merge_minimum_006f412c]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) != 0) {
        __asm fstp st(0)
        return;
    }
    __asm {
        fld dword ptr [track_one_006e97d8]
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
            fcom dword ptr [track_one_006e97d8]
            fnstsw ax
            and eax, 4100h
            jnz cube_ratio
            fstp st(0)
            fld dword ptr [track_one_006e97d8]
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
            fld qword ptr [track_initial_power_006ef688]
            call core::crt_x87_pow_006c5c40
            mov esi, neighbor
            fstp dword ptr [esi + 0Ch]
            fld qword ptr [track_child_power_base_006e9830]
            mov eax, [esi + 14h]
            mov edx, incoming
            fld dword ptr [edx]
            fmul dword ptr [esi + 20h]
            mov scratch.mass, eax
            fld dword ptr scratch.mass
            fmul dword ptr scratch.mass
            fdivp st(1), st(0)
            fchs
            call core::crt_x87_pow_006c5c40
            mov esi, neighbor
            fsubr dword ptr [track_one_006e97d8]
            lea eax, [esi + 2Ch]
            lea ecx, scratch.delta
            mov edx, incoming
            mov [edx], ecx
            mov scratch.position, eax
            fmul dword ptr [bezier_curve_slope_scale_006f3814]
            fst dword ptr [esi + 10h]
            fsub dword ptr [particle_merge_offset_006efe7c]
            fmul dword ptr [track_half_006ea44c]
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
            fld dword ptr [track_half_006ea44c]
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
