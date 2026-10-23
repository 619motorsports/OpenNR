#include "main_model_render_particles.h"
#include "core/random.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_model_damage_adjust.h"
#include "menus/sound_curves.h"
#include "physics/track_links.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using core::track_initial_power_006ef688;
using core::track_child_power_base_006e9830;
using core::damage_selection_threshold_006ea470;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using menus::bezier_curve_slope_scale_006f3814;

// Readable body behind the native saved-ECX output word. No separate recovery credit.
static std::uint32_t __cdecl spawn_particle_packet(volatile std::uint32_t* incoming, void** output) {
    auto* pool = reinterpret_cast<ModelRenderParticlePool*>(core::track_object_free_00d6a5d8);
    if (pool->allocate_00582320(output, 1) == 0) return 0;
    auto* node = static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(output));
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
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x24) = 0x40400000;
        std::uint16_t status;
        __asm {
            push 0
            call core::random_uniform_005f56b0
            add esp, 4
            fcomp qword ptr [particle_kind_threshold_006ef720]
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
        fld qword ptr [track_initial_power_006ef688]
        mov [esi + 44h], eax
        mov eax, [edx + 4]
        mov [esi + 48h], eax
        mov edx, [edx + 8]
        mov eax, [ecx + 8]
        mov [esi + 4Ch], edx
        mov [esi + 8], eax
        call core::crt_x87_pow_006c5c40
        mov esi, node
        fstp dword ptr [esi + 0Ch]
        push 0
        call core::random_uniform_005f56b0
        fmul dword ptr [damage_selection_threshold_006ea470]
        fadd dword ptr [track_half_006ea44c]
        mov ecx, incoming
        mov esi, node
        fst dword ptr [ecx + 8]
        fstp dword ptr [esi + 14h]
        fld qword ptr [track_child_power_base_006e9830]
        fld dword ptr [esi + 20h]
        fmul dword ptr [esi + 8]
        fld dword ptr [ecx + 8]
        fmul dword ptr [ecx + 8]
        fdivp st(1), st(0)
        fchs
        call core::crt_x87_pow_006c5c40
        mov esi, node
        fsubr dword ptr [track_one_006e97d8]
        fmul dword ptr [bezier_curve_slope_scale_006f3814]
        fstp dword ptr [esi + 10h]
    }
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x1C) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(node) = 0x447A0000;
    find_model_render_particle_neighbors_00583930(node);
    __asm add esp, 4
    return 1;
}

// NR2003.exe 00583800..0058392A. The allocator receives the original entry ESP minus four.
__declspec(naked) std::uint32_t __cdecl spawn_model_render_particle_00583800(
    void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push ecx
        lea eax, [esp + 8]
        lea edx, [esp]
        push edx
        push eax
        call spawn_particle_packet
        add esp, 8
        pop ecx
        ret
    }
}

// NR2003.exe 00583930..005839FE. Only inserted distances are rounded to float.
void __cdecl find_model_render_particle_neighbors_00583930(void* particle) {
    auto* target = static_cast<std::uint8_t*>(particle);
    volatile std::uint32_t distance_bounds[3];
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB0) = 0;
    distance_bounds[0] = 0x441C4000;
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB4) = 0;
    distance_bounds[1] = 0x441C4000;
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB8) = 0;
    auto* cursor = *reinterpret_cast<std::uint8_t* volatile*>(core::track_object_head_00d6a5e0);
    distance_bounds[2] = 0x441C4000;
    while (cursor != nullptr) {
        if (cursor != target) {
            const auto candidate_kind = *reinterpret_cast<volatile std::uint32_t*>(cursor + 0x28);
            const auto target_kind = *reinterpret_cast<volatile std::uint32_t*>(target + 0x28);
            if (candidate_kind == target_kind) {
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
                    *reinterpret_cast<volatile std::uint32_t*>(&distance_bounds[slot]) =
                        *reinterpret_cast<volatile std::uint32_t*>(&distance_bounds[slot - 1]);
                }
                __asm {mov ecx, index
                    fstp dword ptr distance_bounds[ecx * 4]}
                *reinterpret_cast<std::uint8_t* volatile*>(target + 0xB0 + 4 * index) = cursor;
            } else {
                __asm fstp st(0)
            }
            }
        }
        cursor = *reinterpret_cast<std::uint8_t* volatile*>(cursor + 0xA8);
    }
}
}
#pragma optimize("", on)
