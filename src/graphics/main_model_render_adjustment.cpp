#include "main_model_render_transform.h"
#include "main_model_render_preparation.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_model_damage_adjust.h"
#include "core/platform_input.h"
#include "menus/audio_tick.h"
#include "physics/track_coordinates.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl emit_model_render_particles_005830c0(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);

namespace {
const std::uint32_t one = 0x3f800000;
const std::uint32_t zero = 0;
const std::uint32_t damage_threshold = 0x3ecccccd;
const std::uint32_t span_threshold = 0x3e4ccccd;
const std::uint32_t direction_length = 0x42540000;
constexpr auto* render_guard = server_zero_state_00760000 + 0x4a77d4;
constexpr auto* render_direction = server_zero_state_00760000 + 0x4f24cc;

std::uint8_t* __cdecl render_packet(std::uint8_t* model) {
    return model + 0x1493; // 005928C0
}
}

std::uint32_t __cdecl emit_model_render_adjustment_00583510(void*, void*, std::uint32_t, std::uint32_t);
#define RENDER_DIRECTION_DEST server_zero_state_00760000 + 4f24cch
#define RENDER_STRENGTH model_render_strength_00563040
#define RENDER_DIRECTION model_render_direction_00562fb0
#define RENDER_ADJUST adjust_model_render_frame_00564690
#define RENDER_EMIT emit_model_render_adjustment_00583510
#define RENDER_PARTICLES emit_model_render_particles_005830c0
#define RENDER_PACKET render_packet
#define track_one_006e97d8 one
#define track_zero_006ea454 zero
#define damage_selection_threshold_006ea470 damage_threshold
#define input_span_threshold_006e9824 span_threshold
#define model_render_constant_006f5d00 model_render_scale_006f4d00
#define model_render_constant_006f5e24 direction_length
#else
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using core::damage_selection_threshold_006ea470;
using core::input_span_threshold_006e9824;
constexpr auto* render_guard = model_render_guard_00c08764;
constexpr auto* render_direction = model_render_direction_00c5345c;
#define RENDER_DIRECTION_DEST model_render_direction_00c5345c
#define RENDER_STRENGTH model_render_strength_00563530
#define RENDER_DIRECTION model_render_direction_005634a0
#define RENDER_ADJUST adjust_model_render_frame_00564b80
#define RENDER_EMIT emit_model_render_adjustment_00583a00
#define RENDER_PARTICLES emit_model_render_particles_005835b0
#define RENDER_PACKET core::server_model_packet_00592db0
#endif
namespace render_adjustment_detail {
template<class T> volatile T& field(const void* p, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
}
using render_adjustment_detail::field;

// Main 00563530 / Server 00563040. Preserve the unordered x87 paths.
void __cdecl RENDER_STRENGTH(void* model_home, void* packet_home) {
    void* volatile packet = packet_home;
    void* volatile model = model_home;
    if (!packet) packet = RENDER_PACKET(static_cast<std::uint8_t*>(model));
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

// Main 005634A0 / Server 00562FB0. The first public word becomes the frame pointer.
__declspec(noinline) void __cdecl RENDER_DIRECTION(void*, void*) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    const auto old_guard = field<std::uint8_t>(render_guard);
    if ((old_guard & 1u) == 0) {
        __asm {
            fld dword ptr [model_render_constant_006f5d00]
            fmul dword ptr [model_render_constant_006f5e24]
        }
        field<std::uint32_t>(render_direction, 4) = 0;
        field<std::uint8_t>(render_guard) = old_guard | 1u;
        field<std::uint32_t>(render_direction, 8) = 0;
        __asm fstp dword ptr [RENDER_DIRECTION_DEST]
    }
    auto* model = reinterpret_cast<void*>(incoming[0]);
    auto* output = reinterpret_cast<float*>(incoming[1]);
    auto* frame = field<std::uint8_t*>(model, 0x5AE);
    incoming[0] = reinterpret_cast<std::uintptr_t>(frame);
    menus::transform_audio_voice_vector_005f6d20(output,
        reinterpret_cast<const float*>(frame + 0x58), reinterpret_cast<const float*>(render_direction));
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

// Main 00564B80 / Server 00564690. Store the float into the first public stack word.
// Both dispatchers pass a second full word. This function does not read it.
__declspec(noinline) void __cdecl RENDER_ADJUST(void*, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    void* volatile model = reinterpret_cast<void*>(incoming[0]);
    auto* packet = RENDER_PACKET(static_cast<std::uint8_t*>(model));
    std::uint16_t status;
    __asm {
        push packet
        push model
        call RENDER_STRENGTH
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
    RENDER_DIRECTION(model, vector);
    const auto strength = incoming[0];
    const auto bank = field<std::uint32_t>(frame, 0x3C);
    RENDER_EMIT(vector, frame + 0xC, bank, strength);
}

// Main 00583A00 / Server 00583510. Neither image uses the bank word.
std::uint32_t __cdecl RENDER_EMIT(void* position, void* velocity,
    std::uint32_t, std::uint32_t strength) {
    const auto captured_strength = strength;
    auto* captured_velocity = velocity;
    auto* captured_position = position;
    return RENDER_PARTICLES(captured_position, captured_velocity, 0x3E4CCCCD, captured_strength, 0x10);
}
}
#pragma optimize("", on)
