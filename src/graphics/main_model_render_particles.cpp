#include "main_model_render_particles.h"
#include "main_model_render_quad_queue.h"
#include "main_model_render_selection.h"
#include "core/game_server_model_damage_adjust.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_track_response.h"
#include "core/recorded_model_activation.h"
#include "core/session_model_geometry.h"
#include "core/random.h"
#include "core/game_server_session_engine.h"
#include "core/game_server_track_step.h"
#include "core/game_server_track_reset_providers.h"
#include "core/task_clock_math.h"
#include "network/socket_service.h"
#include "menus/audio_buffer_layout.h"
#include "menus/sound_curves.h"
#include "network/discovery_configuration.h"
#include "physics/track_initialization.h"
#include "physics/track_coordinates.h"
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
std::uint8_t __cdecl model_frame_enabled_00551390();
void __cdecl write_track_position_005f53e0(void*, const void*);
extern std::uint8_t server_zero_state_00760000[0x84f000];

std::uint32_t particle_flags_0074f198 = 0xffffffffu;

namespace {
constexpr auto* frame_origin = server_zero_state_00760000 + (0x00e0a8b0 - 0x00760000);
constexpr auto* primary_pool_storage = server_zero_state_00760000 + (0x00d69648 - 0x00760000);
constexpr auto* track_buildup_rate = server_zero_state_00760000 + (0x00bdad74 - 0x00760000);
// Exact Server .rdata words, addressed as Float32 by x87.
const std::uint32_t track_one_006e87d8 = 0x3f800000;
const std::uint32_t track_half_006e944c = 0x3f000000;
const std::uint32_t particle_jitter_006e94cc = 0x3dcccccd;
const std::uint32_t particle_jitter_bias_006e9508 = 0x3d4ccccd;
const std::uint32_t particle_strength_scale_006ee640 = 0x3e99999a;
const std::uint32_t particle_strength_bias_006f39dc = 0x3f59999a;
const std::uint32_t particle_spacing_006f5878 = 0x3faaaaab;
const std::uint32_t particle_drift_006e9470 = 0x3ecccccd;
const std::uint32_t particle_age_scale_006e9494 = 0x3fc00000;
const std::uint32_t particle_model_response_006e9620 = 0x41100000;
const std::uint32_t particle_velocity_decay_006ec020 = 0x3f666666;
const std::uint32_t particle_model_floor_006ec6c8 = 0x3f400000;
const std::uint32_t particle_merge_range_006ed5b0 = 0x41c80000;
const std::uint64_t particle_cube_root_006ee688 = 0x3fd5555555555555;
const std::uint32_t particle_velocity_drop_006ee7b8 = 0x3b03126f;
const std::uint32_t particle_coverage_offset_006eee7c = 0x42000000;
const std::uint32_t particle_model_first_kind_rate_006f11d4 = 0x3c888889;
const std::uint32_t particle_coverage_scale_006f2814 = 0x43800000;
const std::uint32_t particle_mass_floor_006f2fe8 = 0x38d1b717;
const std::uint32_t particle_model_range_squared_006f3a38 = 0x43c80000;
const std::uint32_t particle_merge_ratio_006f5868 = 0x3fa66666;
const std::uint32_t particle_growth_scale_006f587c = 0x3c75c28f;
const std::uint32_t particle_transfer_scale_006f5880 = 0x3ec4ec4f;
const std::uint32_t particle_model_second_kind_rate_006f5884 = 0x41e80000;
const std::uint32_t particle_model_track_scale_006f5888 = 0x38690453;
const std::uint32_t particle_model_speed_scale_006f588c = 0x39d1b717;
const std::uint64_t particle_power_base_006e8830 = 0x4000000000000000;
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
#define PRIMARY_UPDATE update_primary_particles_00583640
#define PRIMARY_MERGE merge_primary_particle_neighbors_00583a90
#define MODEL_CONTRIBUTION contribute_primary_particles_to_model_00584240
#define RECORD_PRIMARY record_primary_particle_event_00583ce0
#define FIND_NEIGHBORS find_model_render_particle_neighbors_00583440
#define FINISH_PARTICLE merge_model_render_particle_00581f60
#define WRITE_TRACK_POSITION write_track_position_005f53e0
#define MODEL_FRAME_ENABLED model_frame_enabled_00551390
#define SELECTED_MODEL selected_model_index_0055a610
#define MODEL_RECORD model_render_record_00562a80
#define PARTICLE_POWER crt_x87_pow_006c5750
#define PARTICLE_ZERO session_zero_006e9454
#define PARTICLE_DRIFT particle_drift_006e9470
#define PARTICLE_AGE_SCALE particle_age_scale_006e9494
#define PARTICLE_MODEL_RESPONSE particle_model_response_006e9620
#define PARTICLE_VELOCITY_DECAY particle_velocity_decay_006ec020
#define PARTICLE_MODEL_FLOOR particle_model_floor_006ec6c8
#define PARTICLE_MERGE_RANGE particle_merge_range_006ed5b0
#define PARTICLE_CUBE_ROOT particle_cube_root_006ee688
#define PARTICLE_VELOCITY_DROP particle_velocity_drop_006ee7b8
#define PARTICLE_COVERAGE_OFFSET particle_coverage_offset_006eee7c
#define PARTICLE_MODEL_FIRST_RATE particle_model_first_kind_rate_006f11d4
#define PARTICLE_COVERAGE_SCALE particle_coverage_scale_006f2814
#define PARTICLE_MASS_FLOOR particle_mass_floor_006f2fe8
#define PARTICLE_MODEL_RANGE_SQUARED particle_model_range_squared_006f3a38
#define PARTICLE_MERGE_RATIO particle_merge_ratio_006f5868
#define PARTICLE_GROWTH_SCALE particle_growth_scale_006f587c
#define PARTICLE_TRANSFER_SCALE particle_transfer_scale_006f5880
#define PARTICLE_MODEL_SECOND_RATE particle_model_second_kind_rate_006f5884
#define PARTICLE_MODEL_TRACK_SCALE particle_model_track_scale_006f5888
#define PARTICLE_MODEL_SPEED_SCALE particle_model_speed_scale_006f588c
#define PARTICLE_POWER_BASE particle_power_base_006e8830
#define PARTICLE_MODEL_CAP track_constant_006e8808
#define PARTICLE_MODEL_FIELD_SCALE session_four_006e8804
#define PARTICLE_MODEL_MIN_RADIUS session_percent_006e94a4
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
namespace nr::physics {
extern const std::uint8_t track_path_constant_006ee5b0[];
}
namespace nr2003::network {
using core::controller_step_constant_006e9830;
using core::controller_step_constant_006f21d4;
using core::damage_selection_threshold_006ea470;
using core::server_phase_margin_006f3fe8;
using core::track_finish_floor_006ed020;
using core::track_initial_power_006ef688;
using core::track_response_power_scale_006ea620;
using menus::audio_percent_scale_006ea4a4;
using menus::bezier_curve_slope_scale_006f3814;
using nr::physics::surface_three_quarters_006ed6c8;
using nr::physics::track_constant_006e9808;
using nr::physics::track_path_constant_006ee5b0;
using nr::physics::track_three_halves_006ea494;
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using nr::physics::track_link_constant_006ea508;
using core::track_frame_origin_00e0b840;
using core::controller_step_constant_006ef640;
using core::track_reset_literal_006f49dc;
using menus::audio_fade_step_006ea4cc;

// The x87 multiply reads these bits as a 32-bit float.
const std::uint32_t particle_spacing_006f6878 = 0x3faaaaabu;

constexpr auto* frame_origin = track_frame_origin_00e0b840;
constexpr auto* primary_pool_storage = core::track_object_free_00d6a5d8;
constexpr auto* track_buildup_rate = core::main_zero_state_00761000 + (0x00bdbd04 - 0x00761000);
namespace {
const std::uint32_t particle_velocity_drop_006ef7b8 = 0x3b03126f;
const std::uint32_t particle_model_range_squared_006f4a38 = 0x43c80000;
const std::uint32_t particle_transfer_scale_006f6880 = 0x3ec4ec4f;
const std::uint32_t particle_model_second_kind_rate_006f6884 = 0x41e80000;
const std::uint32_t particle_model_track_scale_006f6888 = 0x38690453;
const std::uint32_t particle_model_speed_scale_006f688c = 0x39d1b717;
}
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
#define PRIMARY_UPDATE update_primary_particles_00583b30
#define PRIMARY_MERGE merge_primary_particle_neighbors_00583f80
#define MODEL_CONTRIBUTION contribute_primary_particles_to_model_00584730
#define RECORD_PRIMARY record_primary_particle_event_005841d0
#define FIND_NEIGHBORS find_model_render_particle_neighbors_00583930
#define FINISH_PARTICLE merge_model_render_particle_00582450
#define WRITE_TRACK_POSITION core::write_track_position_005f58d0
#define MODEL_FRAME_ENABLED model_frame_enabled_00551880
#define SELECTED_MODEL core::selected_server_model_0055ab00
#define MODEL_RECORD core::server_model_interface_00562f70
#define PARTICLE_POWER core::crt_x87_pow_006c5c40
#define PARTICLE_ZERO track_zero_006ea454
#define PARTICLE_DRIFT damage_selection_threshold_006ea470
#define PARTICLE_AGE_SCALE track_three_halves_006ea494
#define PARTICLE_MODEL_RESPONSE track_response_power_scale_006ea620
#define PARTICLE_VELOCITY_DECAY track_finish_floor_006ed020
#define PARTICLE_MODEL_FLOOR surface_three_quarters_006ed6c8
#define PARTICLE_MERGE_RANGE track_path_constant_006ee5b0
#define PARTICLE_CUBE_ROOT track_initial_power_006ef688
#define PARTICLE_VELOCITY_DROP particle_velocity_drop_006ef7b8
#define PARTICLE_COVERAGE_OFFSET particle_merge_offset_006efe7c
#define PARTICLE_MODEL_FIRST_RATE controller_step_constant_006f21d4
#define PARTICLE_COVERAGE_SCALE bezier_curve_slope_scale_006f3814
#define PARTICLE_MASS_FLOOR server_phase_margin_006f3fe8
#define PARTICLE_MODEL_RANGE_SQUARED particle_model_range_squared_006f4a38
#define PARTICLE_MERGE_RATIO particle_merge_threshold_006f6868
#define PARTICLE_GROWTH_SCALE quad_height_bias_006f687c
#define PARTICLE_TRANSFER_SCALE particle_transfer_scale_006f6880
#define PARTICLE_MODEL_SECOND_RATE particle_model_second_kind_rate_006f6884
#define PARTICLE_MODEL_TRACK_SCALE particle_model_track_scale_006f6888
#define PARTICLE_MODEL_SPEED_SCALE particle_model_speed_scale_006f688c
#define PARTICLE_POWER_BASE controller_step_constant_006e9830
#define PARTICLE_MODEL_CAP track_constant_006e9808
#define PARTICLE_MODEL_FIELD_SCALE discovery_minimum_interval_006e9804
#define PARTICLE_MODEL_MIN_RADIUS audio_percent_scale_006ea4a4

// Main 00750130 holds the active particle flags; Server 0074F198 has its own storage.
std::uint32_t particle_flags_00750130 = 0xffffffffu;

// NR2003.exe 00583150..00583167. The caller's pending time-step word is unused.
std::uint32_t __cdecl particle_emission_flags_00583150() {
    auto* configuration = core::background_configuration_0055a680();
    const auto options = *reinterpret_cast<volatile std::uint32_t*>(configuration + 0x4C);
    const auto flags = static_cast<const volatile std::uint32_t&>(particle_flags_00750130);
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

namespace {
using Word = std::uint32_t;

struct PrimaryParticle {
    std::uint8_t fields_00[0x18];
    volatile Word animation_step;
    volatile Word ticks;
    std::uint8_t fields_20[8];
    volatile Word kind;
    std::uint8_t fields_2c[0x78];
    volatile Word track_flags;
    PrimaryParticle* volatile next;
    PrimaryParticle* volatile previous;
    PrimaryParticle* volatile neighbors[3];
};
static_assert(offsetof(PrimaryParticle, track_flags) == 0xa4);
static_assert(offsetof(PrimaryParticle, next) == 0xa8);
static_assert(offsetof(PrimaryParticle, neighbors) == 0xb0);
static_assert(sizeof(PrimaryParticle) == 0xbc);

struct PrimaryPool {
    PrimaryParticle* volatile free;
    volatile Word count;
    PrimaryParticle* volatile head;
    PrimaryParticle* volatile tail;
};
static_assert(sizeof(PrimaryPool) == 0x10);

#pragma pack(push, 1)
struct ParticleGeometry {
    Word position[3];
    Word velocity[3];
};
#pragma pack(pop)
}

// Main 00583B30 / Server 00583640. Cache the next link before finishing a
// particle; re-read links to unlink it after the native finish call.
void __cdecl PRIMARY_UPDATE() {
    auto& pool = *reinterpret_cast<PrimaryPool*>(primary_pool_storage);
    auto* node = pool.head;
    const auto rate = TASK_RATE();
    const auto* const origin = frame_origin;
    Word step, origin_x, origin_y, origin_z;
    Word step_count;
    __asm {
        mov ecx, origin
        mov eax, [ecx]
        fild dword ptr rate
        mov edx, [ecx + 4]
        mov ecx, [ecx + 8]
        mov origin_x, eax
        fdivr dword ptr [ONE]
        mov origin_y, edx
        mov origin_z, ecx
        fstp dword ptr step
    }

    while (node != nullptr) {
        const auto kind = node->kind;
        switch (kind) {
        case 1:
        case 2:
        case 16: {
            Word current_tick, delta_x, delta_y, delta_z, radius;
            __asm {
                mov esi, node
                fld dword ptr [esi + 58h]
                fsub dword ptr [esi + 70h]
                fld dword ptr [esi + 14h]
                fmul dword ptr [HALF]
                mov eax, [esi + 1Ch]
                faddp st(1), st(0)
                inc eax
                mov [esi + 1Ch], eax
                mov current_tick, eax
                fcom dword ptr [PARTICLE_ZERO]
                fnstsw ax
                test ah, 5
                jp update_nonnegative_drift
                fstp st(0)
                fld dword ptr [PARTICLE_ZERO]
            update_nonnegative_drift:
                fmul dword ptr [PARTICLE_DRIFT]
                fadd dword ptr [ONE]
            }
            const bool refresh_track = static_cast<std::int32_t>(current_tick + 1u) % 6 == 0;
            __asm {
                mov esi, node
                fdivr dword ptr [STRENGTH_BIAS]
                fsubr dword ptr [ONE]
                fld dword ptr origin_x
                fmul st(0), st(1)
                fld dword ptr origin_y
                fmul st(0), st(2)
                fstp dword ptr delta_y
                fld dword ptr origin_z
                fmul st(0), st(2)
                fstp dword ptr delta_z
                fld dword ptr [esi + 44h]
                fsub st(0), st(1)
                fstp dword ptr delta_x
                fstp st(0)
                fstp st(0)
                fld dword ptr [esi + 48h]
                fsub dword ptr delta_y
                fstp dword ptr delta_y
                fld dword ptr [esi + 4Ch]
                fsub dword ptr delta_z
                fstp dword ptr delta_z
                fld dword ptr delta_x
                fmul dword ptr step
                fmul dword ptr [HALF]
                fsubr dword ptr [esi + 44h]
                fst dword ptr [esi + 44h]
                fld dword ptr delta_y
                fmul dword ptr step
                fmul dword ptr [HALF]
                fsubr dword ptr [esi + 48h]
                fst dword ptr [esi + 48h]
                fld dword ptr delta_z
                fmul dword ptr step
                fmul dword ptr [HALF]
                fsubr dword ptr [esi + 4Ch]
                fstp dword ptr [esi + 4Ch]
                fxch st(1)
                fmul dword ptr step
                fadd dword ptr [esi + 2Ch]
                fstp dword ptr [esi + 2Ch]
                fmul dword ptr step
                fadd dword ptr [esi + 30h]
                fstp dword ptr [esi + 30h]
            }
            if (refresh_track) {
                auto* bytes = reinterpret_cast<std::uint8_t*>(node);
                WRITE_TRACK_POSITION(bytes + 0x50, bytes + 0x2c);
                if ((node->track_flags & 0x8000u) != 0) {
                    __asm {
                        mov esi, node
                        fld dword ptr [esi + 70h]
                        fcomp dword ptr [esi + 58h]
                        fnstsw ax
                        test ah, 41h
                        jnz update_no_height_lift
                        fld dword ptr [esi + 70h]
                        fsub dword ptr [esi + 58h]
                        fadd dword ptr [esi + 34h]
                        fstp dword ptr [esi + 34h]
                    update_no_height_lift:
                    }
                }
            }

            // The signed remainder is used only to test for zero.
            const auto age = node->ticks;
            const bool search_neighbors = static_cast<std::int32_t>(age) < 8
                ? ((age + 1u) & 3u) == 0 : ((age - 3u) & 7u) == 0;
            if (search_neighbors) FIND_NEIGHBORS(node);
            if ((*reinterpret_cast<const volatile std::uint8_t*>(&node->ticks) & 1u) != 0)
                PRIMARY_MERGE(node, step);

            __asm {
                mov esi, node
                fld dword ptr delta_z
                fmul dword ptr delta_z
                fld dword ptr delta_y
                fmul dword ptr delta_y
                faddp st(1), st(0)
                fld dword ptr delta_x
                fmul dword ptr delta_x
                faddp st(1), st(0)
                fmul dword ptr [PARTICLE_GROWTH_SCALE]
                fadd dword ptr [ONE]
                fdiv dword ptr [esi + 14h]
                fmul dword ptr [esi + 24h]
                fmul dword ptr [esi + 0Ch]
                fmul dword ptr step
                fadd dword ptr [esi + 14h]
                fst dword ptr radius
                fstp dword ptr [esi + 14h]
                fld qword ptr [PARTICLE_POWER_BASE]
                fld dword ptr [esi + 20h]
                fmul dword ptr [esi + 8]
                fld dword ptr radius
                fmul dword ptr radius
                fdivp st(1), st(0)
                fchs
                call PARTICLE_POWER
                fsubr dword ptr [ONE]
                fmul dword ptr [PARTICLE_COVERAGE_SCALE]
                fst dword ptr [esi + 10h]
                fsub dword ptr [PARTICLE_COVERAGE_OFFSET]
                fmul dword ptr [HALF]
                fstp dword ptr [esi]
            }
            break;
        }
        case 8:
        case 32:
            node->ticks = node->ticks + 1u;
            __asm {
                mov esi, node
                fld dword ptr [esi + 44h]
                fadd dword ptr [esi + 2Ch]
                fld dword ptr [esi + 48h]
                fadd dword ptr [esi + 30h]
                fld dword ptr [esi + 4Ch]
                fadd dword ptr [esi + 34h]
                fxch st(2)
                fstp dword ptr [esi + 2Ch]
                fstp dword ptr [esi + 30h]
                fstp dword ptr [esi + 34h]
            }
            if (kind == 8) {
                const auto frame = node->animation_step;
                const auto tick_byte = *reinterpret_cast<const volatile std::uint8_t*>(&node->ticks);
                if ((tick_byte & (frame < 8 ? 3u : 1u)) == 0)
                    node->animation_step = frame + 1u;
                // The native qword has a zero high dword, even on wrap.
                const std::uint64_t remaining = 16u - node->animation_step;
                __asm {
                    mov esi, node
                    fild qword ptr remaining
                    fmul dword ptr [PARTICLE_AGE_SCALE]
                    fstp dword ptr [esi]
                }
            } else {
                __asm {
                    mov esi, node
                    fld dword ptr [esi + 4Ch]
                    fsub dword ptr [PARTICLE_VELOCITY_DROP]
                    fstp dword ptr [esi + 4Ch]
                    fld dword ptr [esi + 38h]
                    fmul dword ptr [PARTICLE_VELOCITY_DECAY]
                    fstp dword ptr [esi + 38h]
                    fld dword ptr [esi + 3Ch]
                    fmul dword ptr [PARTICLE_VELOCITY_DECAY]
                    fstp dword ptr [esi + 3Ch]
                    fld dword ptr [esi + 40h]
                    fmul dword ptr [PARTICLE_VELOCITY_DECAY]
                    fstp dword ptr [esi + 40h]
                    mov eax, 10h
                    sub eax, [esi + 1Ch]
                    mov step_count, eax
                    fild dword ptr step_count
                    fstp dword ptr [esi]
                }
            }
            break;
        }

        PrimaryParticle* next;
        bool keep;
        __asm {
            mov esi, node
            fld dword ptr [esi]
            fcomp dword ptr [PARTICLE_ZERO]
            mov eax, [esi + 0A8h]
            mov next, eax
            fnstsw ax
            test ah, 41h
            setp keep
        }
        if (!keep) {
            const auto expired_kind = node->kind;
            if (expired_kind == 1 || expired_kind == 2 || expired_kind == 16)
                FINISH_PARTICLE(node);
            const auto count = pool.count;
            auto* const head = pool.head;
            pool.count = count - 1u;
            if (node == head) {
                if (node == pool.tail) pool.tail = nullptr;
                auto* const following = node->next;
                pool.head = following;
                if (following != nullptr) following->previous = nullptr;
            } else {
                auto* const following = node->next;
                node->previous->next = following;
                if (following != nullptr) following->previous = node->previous;
                else pool.tail = node->previous;
            }
            node->kind = 0xffffffffu;
            node->next = pool.free;
            pool.free = node;
        }
        node = next;
    }

    RECORD_PRIMARY();
    if (MODEL_FRAME_ENABLED() != 0) {
        const auto selected = SELECTED_MODEL();
        MODEL_CONTRIBUTION(MODEL_RECORD(static_cast<Word>(selected)));
    }
}

// Main 00583F80 / Server 00583A90. This is the update merge, not the
// allocator/retirement merge. Each of the three slots is read live.
void __cdecl PRIMARY_MERGE(void* particle, Word step) {
    auto* const node = static_cast<PrimaryParticle*>(particle);
    bool changed = false;
    for (unsigned slot = 0; slot != 3; ++slot) {
        auto* const neighbor = node->neighbors[slot];
        if (neighbor == nullptr) continue;
        const auto neighbor_kind = neighbor->kind;
        if (neighbor_kind != node->kind) {
            node->neighbors[slot] = nullptr;
            continue;
        }
        Word status;
        __asm {
            mov edi, node
            mov esi, neighbor
            fld dword ptr [esi + 2Ch]
            fsub dword ptr [edi + 2Ch]
            fld dword ptr [esi + 30h]
            fsub dword ptr [edi + 30h]
            fld dword ptr [esi + 34h]
            fsub dword ptr [edi + 34h]
            fld st(0)
            fmul st(0), st(1)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fld st(3)
            fmul st(0), st(4)
            faddp st(1), st(0)
            fsqrt
            fstp st(3)
            fstp st(0)
            fstp st(0)
            fcom dword ptr [PARTICLE_MERGE_RANGE]
            fnstsw ax
            and eax, 4100h
            mov status, eax
        }
        if (status == 0) {
            node->neighbors[slot] = nullptr;
            __asm fstp st(0)
            continue;
        }
        __asm {
            mov edi, node
            mov esi, neighbor
            fcom dword ptr [JITTER]
            fnstsw ax
            test ah, 5
            jp merge_distance_ready
            fstp st(0)
            fld dword ptr [JITTER]
        merge_distance_ready:
            fld dword ptr [edi + 14h]
            fadd dword ptr [esi + 14h]
            fdivrp st(1), st(0)
            fcom dword ptr [PARTICLE_MERGE_RATIO]
            fnstsw ax
            and eax, 4100h
            mov status, eax
        }
        if (status != 0) {
            __asm fstp st(0)
            continue;
        }

        Word amount, neighbor_mass, radius, shift, delta_x, delta_y, delta_z;
        __asm {
            mov edi, node
            mov esi, neighbor
            fld dword ptr [esi + 14h]
            fdiv dword ptr [edi + 14h]
            fcom dword ptr [ONE]
            fnstsw ax
            test ah, 5
            jp merge_divide_ratio
            fld st(0)
            fmul st(0), st(1)
            fmul st(0), st(1)
            fmulp st(2), st(0)
            fstp st(0)
            jmp merge_transfer_amount
        merge_divide_ratio:
            fdivp st(1), st(0)
        merge_transfer_amount:
            fmul dword ptr step
            fmul dword ptr [PARTICLE_TRANSFER_SCALE]
            fst dword ptr amount
            fadd dword ptr [esi + 8]
            fst dword ptr neighbor_mass
            fstp dword ptr [esi + 8]
            fld dword ptr neighbor_mass
            fld qword ptr [PARTICLE_CUBE_ROOT]
            call PARTICLE_POWER
            fstp dword ptr [esi + 0Ch]
            fld qword ptr [PARTICLE_POWER_BASE]
            mov ecx, [esi + 14h]
            fld dword ptr neighbor_mass
            fmul dword ptr [esi + 20h]
            mov radius, ecx
            fld dword ptr radius
            fmul dword ptr radius
            fdivp st(1), st(0)
            fchs
            call PARTICLE_POWER
            fsubr dword ptr [ONE]
            fmul dword ptr [PARTICLE_COVERAGE_SCALE]
            fst dword ptr [esi + 10h]
            fsub dword ptr [PARTICLE_COVERAGE_OFFSET]
            fmul dword ptr [HALF]
            fstp dword ptr [esi]

            fld dword ptr [edi + 2Ch]
            fsub dword ptr [esi + 2Ch]
            fld dword ptr [edi + 30h]
            fsub dword ptr [esi + 30h]
            fld dword ptr [edi + 34h]
            fsub dword ptr [esi + 34h]
            fstp dword ptr delta_z
            fld dword ptr [HALF]
            fdiv dword ptr neighbor_mass
            fmul dword ptr amount
            fst dword ptr shift
            fmul st(0), st(2)
            fstp dword ptr delta_x
            fmul dword ptr shift
            fstp dword ptr delta_y
            fstp st(0)
            fld dword ptr delta_z
            fmul dword ptr shift
            fstp dword ptr delta_z

            fld dword ptr [esi + 2Ch]
            fadd dword ptr delta_x
            fld dword ptr [esi + 30h]
            fadd dword ptr delta_y
            fld dword ptr [esi + 34h]
            fadd dword ptr delta_z
            fxch st(2)
            fstp dword ptr [esi + 2Ch]
            fstp dword ptr [esi + 30h]
            fstp dword ptr [esi + 34h]
            fld dword ptr [edi + 8]
            fsub dword ptr amount
            fst dword ptr [edi + 8]
            fcomp dword ptr [PARTICLE_MASS_FLOOR]
            fnstsw ax
            test ah, 5
            jp merge_mass_ready
            mov dword ptr [edi + 8], 0
        merge_mass_ready:
        }
        changed = true;
    }

    if (changed) {
        Word radius;
        __asm {
            mov edi, node
            fld dword ptr [edi + 8]
            fld qword ptr [PARTICLE_CUBE_ROOT]
            call PARTICLE_POWER
            fstp dword ptr [edi + 0Ch]
            fld qword ptr [PARTICLE_POWER_BASE]
            fld dword ptr [edi + 20h]
            mov eax, [edi + 14h]
            fmul dword ptr [edi + 8]
            mov radius, eax
            fld dword ptr radius
            fmul dword ptr radius
            fdivp st(1), st(0)
            fchs
            call PARTICLE_POWER
            fsubr dword ptr [ONE]
            fmul dword ptr [PARTICLE_COVERAGE_SCALE]
            fst dword ptr [edi + 10h]
            fsub dword ptr [PARTICLE_COVERAGE_OFFSET]
            fmul dword ptr [HALF]
            fstp dword ptr [edi]
        }
    }
}

// Main 00584730 / Server 00584240. The speed factor and the last particle
// factor stay in x87 registers, including across skipped contributions.
void __cdecl MODEL_CONTRIBUTION(void* model) {
    auto& pool = *reinterpret_cast<PrimaryPool*>(primary_pool_storage);
    auto* node = pool.head;
    const volatile ParticleGeometry* geometry;
    __asm {
        mov eax, model
        mov eax, [eax + 5AEh]
        mov geometry, eax
    }
    if (geometry == nullptr) return;

    const auto pos_x = geometry->position[0];
    const auto pos_y = geometry->position[1];
    const auto velocity_x = geometry->velocity[0];
    const auto pos_z = geometry->position[2];
    const auto velocity_y = geometry->velocity[1];
    const auto velocity_z = geometry->velocity[2];
    const auto rate = TASK_RATE();
    const auto* const buildup_cell = track_buildup_rate;
    Word step, buildup, contribution;
    __asm {
        fild dword ptr rate
        fdivr dword ptr [ONE]
        fstp dword ptr step
        fld dword ptr velocity_z
        fmul dword ptr velocity_z
        fld dword ptr velocity_y
        fmul dword ptr velocity_y
        faddp st(1), st(0)
        fld dword ptr velocity_x
        fmul dword ptr velocity_x
        faddp st(1), st(0)
        fsqrt
        fld st(0)
        fmulp st(1), st(0)
        fmul dword ptr [PARTICLE_MODEL_SPEED_SCALE]
        fcom qword ptr [PARTICLE_MODEL_CAP]
        fnstsw ax
        test ah, 41h
        jnz model_speed_ready
        fstp st(0)
        fld dword ptr [ONE]
    model_speed_ready:
        mov eax, buildup_cell
        fld dword ptr [eax]
        fmul dword ptr step
        fmul dword ptr [PARTICLE_MODEL_TRACK_SCALE]
        fstp dword ptr buildup
        fld dword ptr [PARTICLE_ZERO]
        mov edi, model
        fld dword ptr [edi + 5A2h]
        fcom dword ptr [ONE]
        mov eax, buildup
        mov contribution, eax
        fnstsw ax
        test ah, 5
        jp model_buildup_ready
        fcom dword ptr [PARTICLE_MODEL_FLOOR]
        fnstsw ax
        test ah, 5
        jp model_scale_buildup
        fstp st(0)
        fld dword ptr [PARTICLE_MODEL_FLOOR]
    model_scale_buildup:
        fsub dword ptr [PARTICLE_MODEL_FLOOR]
        fmul dword ptr [PARTICLE_MODEL_FIELD_SCALE]
        fld st(0)
        fmul st(0), st(1)
        fsubr dword ptr [ONE]
        fmul dword ptr [PARTICLE_MODEL_RESPONSE]
        fadd dword ptr [ONE]
        fmul dword ptr buildup
        fstp dword ptr contribution
    model_buildup_ready:
        fstp st(0)
    }

    for (; node != nullptr; node = node->next) {
        Word distance, radius;
        bool within;
        __asm {
            mov esi, node
            fld dword ptr pos_x
            fsub dword ptr [esi + 2Ch]
            fld dword ptr pos_y
            fsub dword ptr [esi + 30h]
            fld dword ptr pos_z
            fsub dword ptr [esi + 34h]
            mov ecx, [esi + 14h]
            mov radius, ecx
            fld st(0)
            fmul st(0), st(1)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fld st(3)
            fmul st(0), st(4)
            faddp st(1), st(0)
            fstp dword ptr distance
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr distance
            fcomp dword ptr [PARTICLE_MODEL_RANGE_SQUARED]
            fnstsw ax
            test ah, 5
            setnp within
        }
        if (!within) continue;
        __asm {
            fld dword ptr radius
            fmul dword ptr radius
            fcomp dword ptr distance
            fnstsw ax
            test ah, 41h
            setz within
        }
        if (!within) continue;

        __asm {
            fld dword ptr distance
            fsqrt
            fst dword ptr distance
            fcomp dword ptr [PARTICLE_MODEL_MIN_RADIUS]
            fnstsw ax
            test ah, 5
            jp model_distance_ready
            mov dword ptr distance, 3C23D70Ah
        model_distance_ready:
        }
        const auto kind = node->kind;
        if (kind == 1 || kind == 2 || kind == 8 || kind == 16) {
            __asm {
                fstp st(0)
                fld dword ptr [ONE]
            }
        }
        bool contributes;
        __asm {
            fld dword ptr radius
            fsub dword ptr distance
            fld dword ptr radius
            fmul dword ptr [HALF]
            fld st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 5
            jp model_keep_particle_factor
            fxch st(1)
            fdiv st(0), st(1)
            fmulp st(2), st(0)
            jmp model_drop_gap
        model_keep_particle_factor:
            fstp st(0)
        model_drop_gap:
            fstp st(0)
            fcom dword ptr [PARTICLE_MODEL_MIN_RADIUS]
            fnstsw ax
            test ah, 1
            setz contributes
        }
        if (!contributes) continue;
        switch (kind) {
        case 1:
            __asm {
                fld dword ptr step
                fmul dword ptr [PARTICLE_MODEL_FIRST_RATE]
                fmulp st(1), st(0)
            }
            break;
        case 2:
        case 8:
            __asm {
                fld dword ptr buildup
                fmul dword ptr [PARTICLE_MODEL_SECOND_RATE]
                fmulp st(1), st(0)
            }
            break;
        case 16:
            __asm {
                fld dword ptr step
                fmul dword ptr [JITTER]
                fmulp st(1), st(0)
            }
            break;
        }
        __asm {
            fld dword ptr contribution
            fadd st(0), st(1)
            fstp dword ptr contribution
        }
    }
    __asm {
        mov edi, model
        fstp st(0)
        fmul dword ptr contribution
        fadd dword ptr [edi + 15B4h]
        fst dword ptr [edi + 15B4h]
        fcomp qword ptr [PARTICLE_MODEL_CAP]
        fnstsw ax
        test ah, 41h
        jnz model_accumulator_ready
        mov dword ptr [edi + 15B4h], 3F800000h
    model_accumulator_ready:
    }
}

}
#pragma optimize("", on)
