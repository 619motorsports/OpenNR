#include "main_model_render_preparation.h"
#include "core/platform_input.h"
#include "core/game_server_session_engine.h"
#include "core/game_server_track_step.h"
#include "network/discovery_configuration.h"
#include "menus/audio_root.h"
#include "menus/audio_tick.h"
#include "physics/track_fields.h"
#include "physics/track_surface_population.h"
#include "physics/track_material_profile.h"
#include <cstddef>

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl update_model_render_surface_coefficients_00556940(
    void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl write_model_render_edge_0054cf10(
    void*, std::uint32_t, void*, void*, void*, void*, std::uint32_t);
void __cdecl update_model_render_edge_0054d090(
    void*, std::uint32_t, void*, void*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl emit_model_render_particles_005830c0(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);

namespace {
// Keep the Main operand names in the shared body. These are Server image words.
const std::uint32_t track_one_006e97d8 = 0x3f800000;
const std::uint32_t track_zero_006ea454 = 0;
const std::uint32_t track_field_three_006ea62c = 0x40400000;
const std::uint32_t surface_three_quarters_006ed6c8 = 0x3f400000;
const std::uint32_t input_span_threshold_006e9824 = 0x3e4ccccd;
const std::uint32_t controller_step_constant_006ef640 = 0x3e99999a;
const std::uint32_t controller_step_constant_006f47a0 = 0x463b8000;
const std::uint32_t audio_percent_scale_006ea4a4 = 0x3c23d70a;
const std::uint32_t discovery_minimum_interval_006e9804 = 0x40800000;
const std::uint32_t preparation_literal_006ea510 = 0x3c656042;
const std::uint32_t preparation_literal_006efe80 = 0x3fe66666;
const std::uint32_t preparation_literal_006f0e78 = 0x447a0000;
const std::uint32_t preparation_literal_006f590c = 0x3f99999a;
const std::uint32_t preparation_literal_006f5d1c = 0x42b40000;
const std::uint32_t preparation_literal_006f5e40 = 0x46a41000;
const std::uint32_t preparation_literal_006f5e44 = 0x37810e36;
const std::uint32_t preparation_literal_006f5e48 = 0x37010e36;
const std::uint32_t preparation_literal_006f5e4c = 0x464b2000;
const std::uint32_t preparation_literal_006f5e50 = 0x3b49a634;
const std::uint32_t preparation_literal_006f5e54 = 0x401ead7d;
const std::uint32_t preparation_literal_006f5e58 = 0x40c90fdc;
const std::uint32_t preparation_literal_006f5e5c = 0x3dd0fac6;
const std::uint32_t preparation_literal_006f5e60 = 0x3f251eb8;
const std::uint32_t preparation_literal_006f5e64 = 0x3a83126f;
const std::uint32_t preparation_literal_006f6520[] = {
    0, 1, 1, 4, 1, 2, 2, 2, 3, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0
};
const std::uint32_t material_auxiliary_006f55c0[] = {
    0, 0x3f800000, 0x3f666666, 0x3f666666, 0x3f19999a, 0, 0, 0, 0, 0,
    0x3f333333, 0, 0, 0x3dcccccd, 0, 0, 0, 0x3f000000, 0, 0
};
} // namespace

// 0050FBF0 returns the Float32 load in ST0 without rounding it again.
void __cdecl track_material_auxiliary_0050fbf0(std::uint32_t surface) {
    const auto* const value = surface < 20 ? material_auxiliary_006f55c0 + surface : &track_zero_006ea454;
    __asm {
        mov eax, value
        fld dword ptr [eax]
    }
}

std::uint32_t __cdecl emit_model_render_sparks_00583530(
    void* position, void* velocity, std::uint32_t, std::uint32_t strength) {
    return emit_model_render_particles_005830c0(position, velocity, 0x3e4ccccd, strength, 2);
}

std::uint32_t __cdecl emit_model_render_dust_005830a0(
    void* position, void* velocity, std::uint32_t, std::uint32_t strength) {
    return emit_model_render_particles_005830c0(position, velocity, 0x3e4ccccd, strength, 1);
}

#define PREPARE_FRAME prepare_model_render_frame_00564900
#define PREPARE_WHEEL_POINT model_render_wheel_point_00562f70
#define PREPARE_MATERIAL_AUXILIARY track_material_auxiliary_0050fbf0
#define PREPARE_SURFACE_COEFFICIENTS update_model_render_surface_coefficients_00556940
#define PREPARE_WRITE_EDGE write_model_render_edge_0054cf10
#define PREPARE_UPDATE_EDGE update_model_render_edge_0054d090
#define PREPARE_SPARKS emit_model_render_sparks_00583530
#define PREPARE_DUST emit_model_render_dust_005830a0

#define model_render_constant_006f5d00 model_render_scale_006f4d00
#define preparation_literal_006ee584 model_render_extent_006ed584

// These paired operands use live Server cells, not the Main globals.
#define preparation_state_00c074c4 server_zero_state_00760000 + 4a6534h
#define preparation_state_00c08728 server_zero_state_00760000 + 4a7798h
#define preparation_state_00c08a20 server_zero_state_00760000 + 4a7a90h
#define preparation_state_00c533f8 server_zero_state_00760000 + 4f2468h
#define preparation_state_00c53418 server_zero_state_00760000 + 4f2488h
#define preparation_state_00c53438 server_zero_state_00760000 + 4f24a8h
#define preparation_state_00c53440 server_zero_state_00760000 + 4f24b0h
#define model_render_minimum_00c533a8 server_zero_state_00760000 + 4f2418h
#else
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_field_three_006ea62c;
using nr::physics::surface_three_quarters_006ed6c8;
using core::input_span_threshold_006e9824;
using core::controller_step_constant_006ef640;
using core::controller_step_constant_006f47a0;
using menus::audio_percent_scale_006ea4a4;
#define PREPARE_FRAME prepare_model_render_frame_00564df0
#define PREPARE_WHEEL_POINT model_render_wheel_point_00563460
#define PREPARE_MATERIAL_AUXILIARY nr::physics::track_material_auxiliary_005100e0
#define PREPARE_SURFACE_COEFFICIENTS update_model_render_surface_coefficients_00556e30
#define PREPARE_WRITE_EDGE write_model_render_edge_0054d400
#define PREPARE_UPDATE_EDGE update_model_render_edge_0054d580
#define PREPARE_SPARKS emit_model_render_sparks_00583a20
#define PREPARE_DUST emit_model_render_dust_00583590
#endif
namespace preparation_detail {
struct Scratch { volatile std::uint32_t words[33]; };
static_assert(sizeof(Scratch) == 0x84);
template<class T> volatile T& field(const void* p, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
}
using preparation_detail::field;

// The point call's three words stay pending through the actual matrix call.
static void __cdecl wheel_world_packet(preparation_detail::Scratch* packet, void* model,
    std::uint32_t row, std::uint32_t source_slot, std::uint32_t output_slot) {
    __asm {
        mov ebx, packet
        push row
        lea eax, [ebx + 40h]
        push eax
        push model
        call PREPARE_WHEEL_POINT
        mov edx, [ebx + 58h]
        lea ecx, [ebx + 40h]
        push ecx
        lea eax, [ebx + 24h]
        push edx
        push eax
        call menus::transform_audio_voice_vector_005f6d20
        lea eax, [ebx + 24h]
        add esp, 18h
        mov ecx, source_slot
        mov [ebx + ecx], eax
        mov ecx, output_slot
        mov [ebx + ecx], eax
        mov eax, [ebx + ecx]
        mov edi, [ebx + 30h]
        mov ecx, source_slot
        mov ecx, [ebx + ecx]
        fld dword ptr [edi]
        fadd dword ptr [ecx]
        fld dword ptr [edi + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [edi + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
    }
}

// The outer entry gives the wheel loop its original stack scratch.
static void __cdecl prepare_model_packet(volatile std::uint32_t* incoming, preparation_detail::Scratch* packet) {
    void* volatile model = reinterpret_cast<void*>(incoming[0]);
    auto* frame = field<std::uint8_t*>(model, 0x5AE);
    packet->words[0x30 / 4] = reinterpret_cast<std::uintptr_t>(frame);
    const auto kind = field<std::uint32_t>(frame, 0x4C);
    packet->words[0x60 / 4] = kind;
    reinterpret_cast<volatile std::uint8_t*>(packet)[0x17] = kind == 6 || kind == 7 || kind == 8;
    packet->words[0x58 / 4] = reinterpret_cast<std::uintptr_t>(frame + 0x58);
    packet->words[0x3C / 4] = reinterpret_cast<std::uintptr_t>(frame + 0xC);
    menus::transform_listener_vector_005f6dc0(
        reinterpret_cast<float*>(const_cast<std::uint32_t*>(&packet->words[0x18 / 4])),
        reinterpret_cast<const float*>(frame + 0x58), reinterpret_cast<const float*>(frame + 0xC));
    packet->words[0x08 / 4] = packet->words[0x18 / 4];
    packet->words[0x50 / 4] = packet->words[0x08 / 4] & 0x7FFFFFFFu;
    __asm {
        mov ebx, packet
        fld dword ptr [ebx + 1Ch]
        fld dword ptr [ebx + 50h]
        fpatan
        fstp dword ptr [ebx + 8]
    }
    packet->words[0x10 / 4] = packet->words[0x08 / 4] & 0x7FFFFFFFu;
    std::uint16_t status;
    __asm {
        mov ebx, packet
        fld dword ptr [ebx + 10h]
        fcomp dword ptr [input_span_threshold_006e9824]
    }
    packet->words[0x50 / 4] = packet->words[0x10 / 4];
    __asm {fnstsw ax
        mov status, ax}
    if ((status & 0x4100u) == 0) packet->words[0x50 / 4] = 0x3E4CCCCD;
    __asm {
        mov ebx, packet
        fld dword ptr [ebx + 18h]
        fchs
        fcom dword ptr [track_field_three_006ea62c]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            mov esi, model
            fsub dword ptr [track_field_three_006ea62c]
            fld st(0)
            fmulp st(1), st(0)
            fmul dword ptr [preparation_literal_006f5e64]
            fst dword ptr [esi + 15ACh]
            fcomp dword ptr [track_one_006e97d8]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) field<std::uint32_t>(model, 0x15AC) = 0x3F800000;
    } else {
        __asm fstp st(0)
        field<std::uint32_t>(model, 0x15AC) = 0;
    }
    __asm {
        fld dword ptr [model_render_constant_006f5d00]
        fmul dword ptr [preparation_literal_006ee584]
    }
    packet->words[0x4C / 4] = packet->words[0x18 / 4];
    const auto automatic = field<std::uint8_t>(model, 0x14FB);
    __asm {
        mov ebx, packet
        fdivr dword ptr [ebx + 18h]
        fst dword ptr [ebx]
        fstp dword ptr [ebx + 4]
    }
    if (automatic == 0) {
        const auto old_flags = field<std::uint32_t>(model, 0x14FC);
        const auto limit = field<std::uint32_t>(model, 0x450) + 1u;
        auto gear = old_flags & 7u;
        if (static_cast<std::int32_t>(gear) < 2) gear = 2;
        else if (static_cast<std::int32_t>(gear) > static_cast<std::int32_t>(limit)) gear = limit;
        __asm {
            mov ebx, packet
            mov ecx, gear
            fld dword ptr [ebx]
            fmul dword ptr [preparation_state_00c53438 + ecx * 4]
            fcom dword ptr [preparation_state_00c08728]
            fst dword ptr [ebx + 0Ch]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            while (static_cast<std::int32_t>(gear) < static_cast<std::int32_t>(limit)) {
                __asm {
                    fstp st(0)
                    mov ebx, packet
                    mov ecx, gear
                    fld dword ptr [ebx]
                    fmul dword ptr [preparation_state_00c53438 + ecx * 4 + 4]
                }
                ++gear;
                __asm {fcom dword ptr [preparation_state_00c08728]
                    fnstsw ax
                    mov status, ax}
                if ((status & 0x4100u) != 0) break;
            }
            __asm {mov ebx, packet
                fst dword ptr [ebx + 0Ch]}
        }
        __asm {mov ecx, gear
            fcom dword ptr [preparation_state_00c533f8 + ecx * 4]
            fnstsw ax
            mov status, ax}
        if ((status & 0x0500u) == 0x0100u) {
            while (static_cast<std::int32_t>(gear) > 2) {
                __asm {
                    fstp st(0)
                    mov ebx, packet
                    mov ecx, gear
                    fld dword ptr [ebx]
                    fmul dword ptr [preparation_state_00c53438 + ecx * 4 - 4]
                }
                --gear;
                __asm {mov ecx, gear
                    fcom dword ptr [preparation_state_00c533f8 + ecx * 4]
                    fnstsw ax
                    mov status, ax}
                if ((status & 0x0500u) != 0x0100u) break;
            }
            __asm {mov ebx, packet
                fst dword ptr [ebx + 0Ch]}
        }
        __asm {fcom dword ptr [preparation_literal_006f0e78]
            fnstsw ax
            mov status, ax}
        if ((status & 0x0500u) == 0x0100u) {
            __asm {fstp st(0)
                fld dword ptr [preparation_literal_006f0e78]
                mov ebx, packet
                fst dword ptr [ebx + 0Ch]}
        }
        auto* table = field<void**>(model, 0);
        __asm {mov esi, model
            fstp dword ptr [esi + 1508h]}
        field<std::uint32_t>(model, 0x150C) = 0;
        field<std::uint32_t>(model, 0x14FC) = old_flags ^ ((old_flags ^ gear) & 7u);
        using Getter = std::uint8_t* (__thiscall*)(void*);
        auto* matrix = reinterpret_cast<Getter>(table[7])(model) + 0x58;
        table = field<void**>(model, 0);
        auto* vector = reinterpret_cast<Getter>(table[8])(model);
        __asm {
            mov edi, matrix
            mov eax, vector
            mov esi, model
            mov ebx, packet
            fld dword ptr [edi + 18h]
            fmul dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [edi + 0Ch]
            mov ecx, [esi + 58Ah]
            faddp st(1), st(0)
            fld dword ptr [eax]
            fmul dword ptr [edi]
            mov eax, [esi + 14FCh]
            and eax, 7
            faddp st(1), st(0)
            fld dword ptr [ecx + 0A8h]
            fmul dword ptr [ecx + 0A0h]
            fmul dword ptr [ebx + 18h]
            fmul dword ptr [ebx + 18h]
            fmul dword ptr [preparation_literal_006f5e60]
            fld dword ptr [preparation_literal_006f5d1c]
            fadd dword ptr [ecx + 8]
            fdivp st(1), st(0)
            faddp st(1), st(0)
            fmul dword ptr [preparation_state_00c53418 + eax * 4]
            fmul dword ptr [preparation_state_00c53440]
            fmul dword ptr [preparation_literal_006f5e5c]
            fadd dword ptr [controller_step_constant_006ef640]
            fmul dword ptr [surface_three_quarters_006ed6c8]
            fcom dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) != 0) {
            __asm {fstp st(0)
                fld dword ptr [track_zero_006ea454]}
        }
        __asm {
            mov esi, model
            mov ebx, packet
            fst dword ptr [esi + 1510h]
            fld dword ptr [controller_step_constant_006ef640]
            fdiv dword ptr [preparation_state_00c08728]
            fmul dword ptr [ebx + 0Ch]
            faddp st(1), st(0)
            fcom dword ptr [track_one_006e97d8]
            fst dword ptr [esi + 1510h]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            __asm fstp st(0)
            field<std::uint32_t>(model, 0x1510) = 0x3F800000;
        } else {
            __asm {fcomp dword ptr [preparation_literal_006ea510]
                fnstsw ax
                mov status, ax}
            if ((status & 0x0500u) == 0x0100u) field<std::uint32_t>(model, 0x1510) = 0x3C656042;
        }
        frame = reinterpret_cast<std::uint8_t*>(packet->words[0x30 / 4]);
        field<std::uint32_t>(model, 0x1514) = 0;
    }
    const auto flags = field<std::uint32_t>(model, 0x14FC);
    if ((flags & 0x80u) != 0) {
        __asm {
            mov eax, flags
            and eax, 7
            mov esi, model
            mov ebx, packet
            fld dword ptr [preparation_state_00c53418 + eax * 4]
            fmul dword ptr [esi + 1508h]
            fstp dword ptr [ebx]
            fld dword ptr [model_render_constant_006f5d00]
            fmul dword ptr [preparation_literal_006ee584]
            fmul dword ptr [ebx]
            fstp dword ptr [ebx + 4Ch]
        }
    }
    if ((flags & 0x40u) != 0) {packet->words[0] = 0;packet->words[0x4C / 4] = 0;}
    if ((flags & 0x20u) != 0) packet->words[1] = 0;
    const auto first_rate = packet->words[1];
    const auto second_rate = packet->words[0];
    field<std::uint32_t>(model, 0x1578) = first_rate;
    field<std::uint32_t>(model, 0x157C) = first_rate;
    field<std::uint32_t>(model, 0x1580) = second_rate;
    field<std::uint32_t>(model, 0x1584) = second_rate;
    __asm {
        mov ebx, packet
        fld dword ptr [preparation_state_00c074c4]
        fmul dword ptr [ebx + 4]
    }
    auto* phase = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x1568u);
    packet->words[0x0C / 4] = 0;
    packet->words[0x74 / 4] = 0x46241000;
    packet->words[0x78 / 4] = 0x46241000;
    packet->words[0x7C / 4] = 0x465AC000;
    packet->words[0x80 / 4] = 0x465AC000;
    packet->words[0x34 / 4] = reinterpret_cast<std::uintptr_t>(model) + 0x13B3u;
    __asm {
        mov edx, phase
        mov esi, model
        mov ebx, packet
        fadd dword ptr [edx]
        fstp dword ptr [edx]
        fld dword ptr [preparation_state_00c074c4]
        fmul dword ptr [ebx + 4]
        fadd dword ptr [esi + 156Ch]
        fstp dword ptr [esi + 156Ch]
        fld dword ptr [preparation_state_00c074c4]
        fmul dword ptr [ebx]
        fadd dword ptr [esi + 1570h]
        fstp dword ptr [esi + 1570h]
        fld dword ptr [preparation_state_00c074c4]
        fmul dword ptr [ebx]
        fadd dword ptr [esi + 1574h]
        fstp dword ptr [esi + 1574h]
    }
    std::uint32_t row = 0;
    do {
        bool effects_enabled;
        __asm {
            mov edx, phase
            fld dword ptr [edx]
            fcomp dword ptr [track_zero_006ea454]
            fld dword ptr [edx]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x0500u) == 0x0100u) {
            __asm fadd dword ptr [preparation_literal_006f5e58]
            __asm {mov edx, phase
                fstp dword ptr [edx]}
        } else {
            __asm {fcomp dword ptr [preparation_literal_006f5e58]
                fnstsw ax
                mov status, ax}
            if ((status & 0x4100u) == 0) {
                __asm {mov edx, phase
                    fld dword ptr [edx]
                    fsub dword ptr [preparation_literal_006f5e58]
                    fstp dword ptr [edx]}
            }
        }
        __asm {
            mov esi, model
            fld dword ptr [esi + 5AAh]
            fcomp dword ptr [preparation_literal_006f590c]
            fnstsw ax
            mov status, ax
        }
        bool active = (status & 0x4100u) == 0;
        if (!active && static_cast<std::int32_t>(row) >= 2) active = (field<std::uint8_t>(model, 0x14FC) & 0x80u) != 0;
        if (active) {
            const auto wheel_flags = field<std::uint8_t>(model, 0x14FC);
            if (static_cast<std::int32_t>(row) >= 2 && (wheel_flags & 0xC0u) != 0) {
                __asm {
                    mov ebx, packet
                    fld dword ptr [ebx + 4Ch]
                    fsub dword ptr [ebx + 18h]
                }
                packet->words[0x54 / 4] = 0x3F99999A;
                __asm {mov ebx, packet
                    fstp dword ptr [ebx + 8]}
                packet->words[0x5C / 4] = packet->words[0x08 / 4] & 0x7FFFFFFFu;
                const auto fresh_flags = field<std::uint8_t>(model, 0x14FC);
                __asm {mov ebx, packet
                    fld dword ptr [ebx + 5Ch]}
                if ((fresh_flags & 0x80u) != 0) {
                    __asm {fstp st(0)
                        mov ebx, packet
                        fld dword ptr [ebx + 5Ch]
                        fmul dword ptr [preparation_literal_006efe80]}
                }
            } else if (static_cast<std::int32_t>(row) < 2 && (wheel_flags & 0x20u) != 0) {
                packet->words[0x54 / 4] = 0x3F99999A;
                packet->words[0x64 / 4] = packet->words[0x18 / 4];
                packet->words[0x68 / 4] = packet->words[0x64 / 4] & 0x7FFFFFFFu;
                __asm {mov ebx, packet
                    fld dword ptr [ebx + 68h]}
            } else {
                __asm {
                    mov ebx, packet
                    fld dword ptr [ebx + 50h]
                    fmul dword ptr [preparation_literal_006f5e54]
                    fst dword ptr [ebx + 54h]
                    fcomp dword ptr [preparation_literal_006f590c]
                    fnstsw ax
                    mov status, ax
                }
                if ((status & 0x4100u) == 0) packet->words[0x54 / 4] = 0x3F99999A;
                packet->words[0x6C / 4] = packet->words[0x1C / 4];
                packet->words[0x70 / 4] = packet->words[0x6C / 4] & 0x7FFFFFFFu;
                __asm {mov ebx, packet
                    fld dword ptr [ebx + 70h]}
            }
            std::uint8_t sampled_mode;
            __asm {
                mov ebx, packet
                mov edx, phase
                mov ecx, row
                fld dword ptr [edx - 10h]
                fsub dword ptr [model_render_minimum_00c533a8 + ecx * 4]
                mov eax, [ebx + 60h]
                push eax
                fmul dword ptr [ebx + ecx * 4 + 74h]
                fst dword ptr [ebx + 4]
                fmul dword ptr [ebx + 54h]
                fmulp st(1), st(0)
                fst dword ptr [ebx]
                fstp dword ptr [ebx + 10h]
                call PREPARE_MATERIAL_AUXILIARY
                fmul dword ptr [ebx]
                mov edx, incoming
                mov al, [edx + 4]
                mov sampled_mode, al
                add esp, 4
                fstp dword ptr [ebx]
            }
            if (sampled_mode == 0) {
                __asm {
                    mov esi, model
                    mov eax, [esi + 5B2h]
                    imul eax, eax, 32Ch
                    fld dword ptr [preparation_state_00c08a20 + eax]
                    fmul dword ptr [discovery_minimum_interval_006e9804]
                    fcom dword ptr [track_one_006e97d8]
                    fnstsw ax
                    mov status, ax
                }
                if ((status & 0x4100u) == 0) {
                    __asm {fstp st(0)
                        fld dword ptr [track_one_006e97d8]}
                }
                __asm {
                    mov ebx, packet
                    fld dword ptr [ebx]
                    fmul st(0), st(1)
                    fstp dword ptr [ebx]
                    fmul dword ptr [ebx + 10h]
                    fstp dword ptr [ebx + 10h]
                }
            }
            __asm {
                mov ebx, packet
                fld dword ptr [ebx + 4]
                fmul dword ptr [ebx + 4Ch]
                fmul dword ptr [preparation_literal_006f5e50]
                fstp dword ptr [ebx + 8]
            }
            const auto surface = field<std::uint32_t>(preparation_literal_006f6520, packet->words[0x60 / 4] * 4u);
            PREPARE_SURFACE_COEFFICIENTS(model, row, surface,
                packet->words[0x08 / 4], packet->words[0x10 / 4], packet->words[0x04 / 4]);
            const auto special = reinterpret_cast<volatile std::uint8_t*>(packet)[0x17];
            effects_enabled = reinterpret_cast<volatile std::uint8_t*>(incoming)[4] == 0;
            if (special != 0 && effects_enabled) {
                __asm {
                    mov ebx, packet
                    fld dword ptr [ebx + 8]
                    fmul dword ptr [preparation_literal_006f0e78]
                    fadd dword ptr [ebx]
                    fsub dword ptr [preparation_literal_006f5e4c]
                    fcom dword ptr [track_zero_006ea454]
                    fnstsw ax
                    mov status, ax
                }
                if ((status & 0x4100u) == 0) {
                    __asm {
                        mov ebx, packet
                        fmul dword ptr [preparation_literal_006f5e48]
                        fst dword ptr [ebx + 4]
                        fcomp dword ptr [track_one_006e97d8]
                        fnstsw ax
                        mov status, ax
                    }
                    if ((status & 0x4100u) == 0) packet->words[1] = 0x3F800000;
                    wheel_world_packet(packet, model, row, 0x08, 0x10);
                    const auto strength = packet->words[1];
                    const auto bank = field<std::uint32_t>(frame, 0x3C);
                    auto* velocity = reinterpret_cast<void*>(packet->words[0x3C / 4]);
                    PREPARE_SPARKS(const_cast<std::uint32_t*>(&packet->words[0x24 / 4]), velocity, bank, strength);
                    row = packet->words[0x0C / 4];
                } else {
                    __asm fstp st(0)
                }
            }
        } else {
            packet->words[0] = 0;
            effects_enabled = reinterpret_cast<volatile std::uint8_t*>(incoming)[4] == 0;
        }
        if (effects_enabled) {
            __asm {
                mov ebx, packet
                fld dword ptr [ebx]
                fcomp dword ptr [controller_step_constant_006f47a0]
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x4100u) == 0) {
                auto* table = field<void**>(model, 0);
                using Getter = std::uint8_t* (__thiscall*)(void*);
                auto* properties = reinterpret_cast<Getter>(table[1])(model);
                const auto mask = field<std::uint16_t>(properties, 2) & 0xFFFu;
                if (((mask >> ((row * 2u) & 31u)) & 3u) == 3u) {
                    field<std::uint8_t>(model, 0x1483u + row) = 0;
                } else {
#if defined(NR2003_SERVER_FOREGROUND)
                    // 0056E870 selects a geometry slot using the signed track direction.
                    const auto* geometry = field<std::uint8_t*>(model, 0x58A);
                    const auto direction = field<std::int32_t>(server_zero_state_00760000, 0x47ce50);
                    auto slot = row;
                    if (direction < 0 && slot <= 3u) slot ^= 1u;
                    else if (direction == 0 && (slot == 0 || slot == 2)) ++slot;
                    const auto bank_index = field<std::uint32_t>(geometry, 0x4Cu + slot * 4u);
                    auto* banks = track_initial_banks_00733368.records;
#else
                    auto* geometry = field<core::TrackInitialGeometry*>(model, 0x58A);
                    const auto bank_index = geometry->bank_0056ed60(row);
                    auto* banks = core::track_initial_banks_00734368.records;
#endif
                    auto* bank = field<std::uint8_t*>(banks, bank_index * 4u);
                    __asm {
                        mov eax, bank
                        mov ebx, packet
                        fld dword ptr [eax + 0Ch]
                        fsub dword ptr [audio_percent_scale_006ea4a4]
                        fstp dword ptr [ebx + 8]
                        fld dword ptr [ebx]
                        fsub dword ptr [controller_step_constant_006f47a0]
                        fmul dword ptr [preparation_literal_006f5e44]
                        fst dword ptr [ebx + 4]
                        fcomp dword ptr [track_one_006e97d8]
                        fnstsw ax
                        mov status, ax
                    }
                    if ((status & 0x4100u) == 0) packet->words[1] = 0x3F800000;
                    wheel_world_packet(packet, model, row, 0x10, 0x38);
                    const auto flag_row = packet->words[0x0C / 4];
                    const auto already_active = field<std::uint8_t>(model, 0x1483u + flag_row);
                    if (already_active != 0) {
                        const auto object_index = field<std::uint32_t>(model, 0x5B2);
                        const auto strength = packet->words[1];
                        const auto tag = flag_row + object_index * 4u;
                        auto* velocity = reinterpret_cast<void*>(packet->words[0x3C / 4]);
                        auto* edge = reinterpret_cast<void*>(packet->words[0x34 / 4]);
                        const auto width = packet->words[2];
                        PREPARE_UPDATE_EDGE(frame, width, edge, phase - 0xF5,
                            const_cast<std::uint32_t*>(&packet->words[0x24 / 4]), velocity, strength, tag);
                    } else {
                        auto* velocity = reinterpret_cast<void*>(packet->words[0x3C / 4]);
                        field<std::uint8_t>(model, 0x1483u + flag_row) = 1;
                        auto* edge = reinterpret_cast<void*>(packet->words[0x34 / 4]);
                        const auto width = packet->words[2];
                        PREPARE_WRITE_EDGE(frame, width, edge, phase - 0xF5,
                            const_cast<std::uint32_t*>(&packet->words[0x24 / 4]), velocity, 0);
                    }
                    __asm {
                        mov ebx, packet
                        fld dword ptr [ebx]
                        fcomp dword ptr [preparation_literal_006f5e40]
                        fnstsw ax
                        mov status, ax
                    }
                    if ((status & 0x4100u) == 0) {
                        __asm {
                            mov ebx, packet
                            fld dword ptr [ebx]
                            fsub dword ptr [preparation_literal_006f5e40]
                            fmul dword ptr [preparation_literal_006f5e48]
                            fst dword ptr [ebx + 4]
                            fcomp dword ptr [track_one_006e97d8]
                            fnstsw ax
                            mov status, ax
                        }
                        if ((status & 0x4100u) == 0) packet->words[1] = 0x3F800000;
                        const auto strength = packet->words[1];
                        const auto bank_word = field<std::uint32_t>(frame, 0x3C);
                        auto* velocity = reinterpret_cast<void*>(packet->words[0x3C / 4]);
                        PREPARE_DUST(const_cast<std::uint32_t*>(&packet->words[0x24 / 4]), velocity, bank_word, strength);
                    }
                    row = packet->words[0x0C / 4];
                }
            } else if (field<std::uint8_t>(model, 0x1483u + row) != 0) {
                packet->words[0x38 / 4] = static_cast<std::int32_t>(row) >= 2 ? 1u : 0u;
                __asm {
                    mov ebx, packet
                    fild dword ptr [ebx + 38h]
                    fadd dword ptr [discovery_minimum_interval_006e9804]
                    fmul dword ptr [model_render_constant_006f5d00]
                    fsub dword ptr [audio_percent_scale_006ea4a4]
                    fstp dword ptr [ebx + 8]
                }
                wheel_world_packet(packet, model, row, 0x38, 0x08);
                const auto object_index = field<std::uint32_t>(model, 0x5B2);
                const auto flag_row = packet->words[0x0C / 4];
                auto* velocity = reinterpret_cast<void*>(packet->words[0x3C / 4]);
                const auto tag = flag_row + object_index * 4u;
                auto* edge = reinterpret_cast<void*>(packet->words[0x34 / 4]);
                const auto width = packet->words[2];
                auto* captured_frame = reinterpret_cast<void*>(packet->words[0x30 / 4]);
                PREPARE_UPDATE_EDGE(captured_frame, width, edge, phase - 0xF5,
                    const_cast<std::uint32_t*>(&packet->words[0x24 / 4]), velocity, 0, tag);
                field<std::uint8_t>(model, 0x1483u + flag_row) = 0;
                frame = reinterpret_cast<std::uint8_t*>(packet->words[0x30 / 4]);
                row = packet->words[0x0C / 4];
            }
        }
        const auto edge_cursor = packet->words[0x34 / 4];
        ++row;
        phase += 4;
        packet->words[0x0C / 4] = row;
        packet->words[0x34 / 4] = edge_cursor + 0x30u;
    } while (static_cast<std::int32_t>(row) < 4);

}

// Main 00564DF0 / Server 00564900. Place the exposed packet at entry ESP minus 84h.
__declspec(naked) void __cdecl PREPARE_FRAME(void*, std::uint32_t) {
    __asm {
        sub esp, 84h
        lea eax, [esp + 88h]
        lea edx, [esp]
        push edx
        push eax
        call prepare_model_packet
        add esp, 8
        add esp, 84h
        ret
    }
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
const std::uint32_t model_render_scale_006f4d00 = 0x3cd013a9;
const std::uint32_t model_render_extent_006ed584 = 0x41580000;
}
#endif
#pragma optimize("", on)
