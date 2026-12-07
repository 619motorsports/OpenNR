#include "../platform/msvc_alias.h"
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
#include <cmath>
#include <cstddef>
#include <cstring>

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
inline float p_f32(const void* p) {
    float v = 0.0f;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
inline double p_f64(const void* p) {
    double v = 0.0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
inline std::uint32_t f32_bits(float v) {
    std::uint32_t b = 0;
    std::memcpy(&b, &v, sizeof(b));
    return b;
}
inline volatile float& p_field_f32(void* base, std::size_t offset) {
    return *reinterpret_cast<volatile float*>(static_cast<std::uint8_t*>(base) + offset);
}
}

// Main 005835B0..005837F3 / Server 005830C0..00583303.
std::uint32_t __cdecl EMITTER(
    void* start_pos_ptr, void* vel_ptr, std::uint32_t factor_bits,
    std::uint32_t strength_bits, std::uint32_t kind) {
    using namespace particle_emission_detail;
    const double one_val = static_cast<double>(p_f32(&ONE));
    const double half_val = static_cast<double>(p_f32(&HALF));
    const float time_step = static_cast<float>(one_val / static_cast<double>(TASK_RATE()));
    if ((FLAGS() & 1u) == 0) return 1;

    const auto* const origin = reinterpret_cast<const volatile float*>(frame_origin);
    const auto* const in_vel = static_cast<const volatile float*>(vel_ptr);
    const double factor = static_cast<double>(p_f32(&factor_bits));
    float velocity[3];
    velocity[0] = static_cast<float>(factor * static_cast<double>(in_vel[0]));
    velocity[1] = static_cast<float>(factor * static_cast<double>(in_vel[1]));
    velocity[2] = static_cast<float>(factor * static_cast<double>(in_vel[2]));

    const double dvx = static_cast<double>(in_vel[0]) - static_cast<double>(velocity[0]);
    const double dvy = static_cast<double>(in_vel[1]) - static_cast<double>(velocity[1]);
    const float dvz_f = static_cast<float>(static_cast<double>(in_vel[2]) - static_cast<double>(velocity[2]));

    const double ox = static_cast<double>(origin[0]) * half_val;
    const float oy = static_cast<float>(static_cast<double>(origin[1]) * half_val);
    const float oz = static_cast<float>(static_cast<double>(origin[2]) * half_val);

    const float rx = static_cast<float>(dvx - ox);
    const double ry = dvy - static_cast<double>(oy);
    const double rz = static_cast<double>(dvz_f) - static_cast<double>(oz);

    const double neg_dt = -static_cast<double>(time_step);
    float step[3];
    step[0] = static_cast<float>(static_cast<double>(rx) * neg_dt);
    step[1] = static_cast<float>(ry * neg_dt);
    const double step_z = rz * neg_dt;

    const double dist = std::sqrt(
        step_z * step_z +
        static_cast<double>(step[1]) * static_cast<double>(step[1]) +
        static_cast<double>(step[0]) * static_cast<double>(step[0]));
    std::uint32_t count = static_cast<std::uint32_t>(
        static_cast<std::int64_t>(dist * static_cast<double>(p_f32(&SPACING))));

    const auto* const start_pos = static_cast<const volatile float*>(start_pos_ptr);
    float current[3] = { start_pos[0], start_pos[1], start_pos[2] };
    const double inv_n = one_val / static_cast<double>(static_cast<std::int32_t>(count + 1u));
    step[0] = static_cast<float>(static_cast<double>(step[0]) * inv_n);
    step[1] = static_cast<float>(static_cast<double>(step[1]) * inv_n);
    step[2] = static_cast<float>(step_z * inv_n);

    const auto draw_uniform = []() -> double {
        return reinterpret_cast<double (__cdecl *)(std::uint32_t)>(UNIFORM)(0);
    };
    const double strength_scale = static_cast<double>(p_f32(&STRENGTH_SCALE));
    const double strength_bias = static_cast<double>(p_f32(&STRENGTH_BIAS));
    const double strength_in = static_cast<double>(p_f32(&strength_bits));
    const float first_strength = static_cast<float>(
        (draw_uniform() * strength_scale + strength_bias) * strength_in);
    SPAWN(current, velocity, f32_bits(first_strength), kind);
    if (static_cast<std::int32_t>(count) <= 0) return 1;

    const double jitter_scale = static_cast<double>(p_f32(&JITTER));
    const double jitter_bias = static_cast<double>(p_f32(&JITTER_BIAS));
    do {
        current[0] += step[0];
        current[1] += step[1];
        current[2] += step[2];
        float jitter[3];
        for (unsigned axis = 0; axis != 3; ++axis) {
            jitter[axis] = static_cast<float>(
                draw_uniform() * jitter_scale + static_cast<double>(current[axis]) - jitter_bias);
        }
        const float next_strength = static_cast<float>(
            (draw_uniform() * strength_scale + strength_bias) * strength_in);
        SPAWN(jitter, velocity, f32_bits(next_strength), kind);
        --count;
    } while (count != 0);
    return 1;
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
NR_ASSERT_LAYOUT_32((offsetof(PrimaryParticle, track_flags) == 0xa4), "");
NR_ASSERT_LAYOUT_32((offsetof(PrimaryParticle, next) == 0xa8), "");
NR_ASSERT_LAYOUT_32((offsetof(PrimaryParticle, neighbors) == 0xb0), "");
NR_ASSERT_LAYOUT_32((sizeof(PrimaryParticle) == 0xbc), "");

struct PrimaryPool {
    PrimaryParticle* volatile free;
    volatile Word count;
    PrimaryParticle* volatile head;
    PrimaryParticle* volatile tail;
};
NR_ASSERT_LAYOUT_32((sizeof(PrimaryPool) == 0x10), "");

#pragma pack(push, 1)
struct ParticleGeometry {
    Word position[3];
    Word velocity[3];
};
#pragma pack(pop)
}

// Main 00583B30 / Server 00583640.
void __cdecl PRIMARY_UPDATE() {
    using namespace particle_emission_detail;
    auto& pool = *reinterpret_cast<PrimaryPool*>(primary_pool_storage);
    auto* node = pool.head;
    const auto rate = TASK_RATE();
    const auto* const origin = reinterpret_cast<const volatile float*>(frame_origin);
    const double one_val = static_cast<double>(p_f32(&ONE));
    const double half_val = static_cast<double>(p_f32(&HALF));
    const double zero_val = static_cast<double>(p_f32(&PARTICLE_ZERO));
    const double drift_val = static_cast<double>(p_f32(&PARTICLE_DRIFT));
    const double bias_val = static_cast<double>(p_f32(&STRENGTH_BIAS));
    const double growth_scale = static_cast<double>(p_f32(&PARTICLE_GROWTH_SCALE));
    const double power_base = p_f64(&PARTICLE_POWER_BASE);
    const double coverage_scale = static_cast<double>(p_f32(&PARTICLE_COVERAGE_SCALE));
    const double coverage_offset = static_cast<double>(p_f32(&PARTICLE_COVERAGE_OFFSET));
    const double age_scale = static_cast<double>(p_f32(&PARTICLE_AGE_SCALE));
    const double vel_drop = static_cast<double>(p_f32(&PARTICLE_VELOCITY_DROP));
    const double vel_decay = static_cast<double>(p_f32(&PARTICLE_VELOCITY_DECAY));

    const float origin_x = origin[0];
    const float origin_y = origin[1];
    const float origin_z = origin[2];
    const float step_f = static_cast<float>(one_val / static_cast<double>(rate));
    const Word step = f32_bits(step_f);

    while (node != nullptr) {
        const auto kind = node->kind;
        switch (kind) {
        case 1:
        case 2:
        case 16: {
            const Word current_tick = node->ticks + 1u;
            node->ticks = current_tick;
            double drift = (static_cast<double>(p_field_f32(node, 0x58)) -
                static_cast<double>(p_field_f32(node, 0x70))) +
                static_cast<double>(p_field_f32(node, 0x14)) * half_val;
            if (drift < zero_val) drift = zero_val;
            const double wind_factor = one_val - bias_val / (drift * drift_val + one_val);
            const bool refresh_track = static_cast<std::int32_t>(current_tick + 1u) % 6 == 0;

            const float delta_x = static_cast<float>(
                static_cast<double>(p_field_f32(node, 0x44)) - static_cast<double>(origin_x) * wind_factor);
            const float delta_y = static_cast<float>(
                static_cast<double>(p_field_f32(node, 0x48)) - static_cast<double>(origin_y) * wind_factor);
            const float delta_z = static_cast<float>(
                static_cast<double>(p_field_f32(node, 0x4C)) - static_cast<double>(origin_z) * wind_factor);

            const double vx = static_cast<double>(p_field_f32(node, 0x44)) -
                static_cast<double>(delta_x) * static_cast<double>(step_f) * half_val;
            const double vy = static_cast<double>(p_field_f32(node, 0x48)) -
                static_cast<double>(delta_y) * static_cast<double>(step_f) * half_val;
            const double vz = static_cast<double>(p_field_f32(node, 0x4C)) -
                static_cast<double>(delta_z) * static_cast<double>(step_f) * half_val;
            p_field_f32(node, 0x44) = static_cast<float>(vx);
            p_field_f32(node, 0x48) = static_cast<float>(vy);
            p_field_f32(node, 0x4C) = static_cast<float>(vz);
            p_field_f32(node, 0x2C) = static_cast<float>(
                vx * static_cast<double>(step_f) + static_cast<double>(p_field_f32(node, 0x2C)));
            p_field_f32(node, 0x30) = static_cast<float>(
                vy * static_cast<double>(step_f) + static_cast<double>(p_field_f32(node, 0x30)));

            if (refresh_track) {
                auto* bytes = reinterpret_cast<std::uint8_t*>(node);
                WRITE_TRACK_POSITION(bytes + 0x50, bytes + 0x2c);
                if ((node->track_flags & 0x8000u) != 0) {
                    const float ground = p_field_f32(node, 0x70);
                    const float altitude = p_field_f32(node, 0x58);
                    if (ground > altitude) {
                        p_field_f32(node, 0x34) = static_cast<float>(
                            (static_cast<double>(ground) - static_cast<double>(altitude)) +
                            static_cast<double>(p_field_f32(node, 0x34)));
                    }
                }
            }

            const auto age = node->ticks;
            const bool search_neighbors = static_cast<std::int32_t>(age) < 8
                ? ((age + 1u) & 3u) == 0 : ((age - 3u) & 7u) == 0;
            if (search_neighbors) FIND_NEIGHBORS(node);
            if ((*reinterpret_cast<const volatile std::uint8_t*>(&node->ticks) & 1u) != 0)
                PRIMARY_MERGE(node, step);

            const double delta_sq =
                static_cast<double>(delta_z) * static_cast<double>(delta_z) +
                static_cast<double>(delta_y) * static_cast<double>(delta_y) +
                static_cast<double>(delta_x) * static_cast<double>(delta_x);
            const double cur_radius = static_cast<double>(p_field_f32(node, 0x14));
            const float radius = static_cast<float>(
                ((delta_sq * growth_scale + one_val) / cur_radius) *
                static_cast<double>(p_field_f32(node, 0x24)) *
                static_cast<double>(p_field_f32(node, 0x0C)) *
                static_cast<double>(step_f) + cur_radius);
            p_field_f32(node, 0x14) = radius;
            const double decay_exp = -(static_cast<double>(p_field_f32(node, 0x20)) *
                static_cast<double>(p_field_f32(node, 0x08))) /
                (static_cast<double>(radius) * static_cast<double>(radius));
            const double alpha = (one_val - std::pow(power_base, decay_exp)) * coverage_scale;
            p_field_f32(node, 0x10) = static_cast<float>(alpha);
            p_field_f32(node, 0x00) = static_cast<float>((alpha - coverage_offset) * half_val);
            break;
        }
        case 8:
        case 32:
            node->ticks = node->ticks + 1u;
            p_field_f32(node, 0x2C) = p_field_f32(node, 0x44) + p_field_f32(node, 0x2C);
            p_field_f32(node, 0x30) = p_field_f32(node, 0x48) + p_field_f32(node, 0x30);
            p_field_f32(node, 0x34) = p_field_f32(node, 0x4C) + p_field_f32(node, 0x34);
            if (kind == 8) {
                const auto frame = node->animation_step;
                const auto tick_byte = *reinterpret_cast<const volatile std::uint8_t*>(&node->ticks);
                if ((tick_byte & (frame < 8 ? 3u : 1u)) == 0)
                    node->animation_step = frame + 1u;
                const std::uint64_t remaining = 16u - node->animation_step;
                p_field_f32(node, 0x00) = static_cast<float>(static_cast<double>(remaining) * age_scale);
            } else {
                p_field_f32(node, 0x4C) = static_cast<float>(static_cast<double>(p_field_f32(node, 0x4C)) - vel_drop);
                p_field_f32(node, 0x38) = static_cast<float>(static_cast<double>(p_field_f32(node, 0x38)) * vel_decay);
                p_field_f32(node, 0x3C) = static_cast<float>(static_cast<double>(p_field_f32(node, 0x3C)) * vel_decay);
                p_field_f32(node, 0x40) = static_cast<float>(static_cast<double>(p_field_f32(node, 0x40)) * vel_decay);
                p_field_f32(node, 0x00) = static_cast<float>(static_cast<std::int32_t>(16u - node->ticks));
            }
            break;
        }

        const float life = p_field_f32(node, 0x00);
        PrimaryParticle* const next = node->next;
        const bool keep = !(life <= static_cast<float>(zero_val));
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

// Main 00583F80 / Server 00583A90.
void __cdecl PRIMARY_MERGE(void* particle, Word step_bits) {
    using namespace particle_emission_detail;
    auto* const node = static_cast<PrimaryParticle*>(particle);
    const double step_val = static_cast<double>(p_f32(&step_bits));
    const double merge_range = static_cast<double>(p_f32(&PARTICLE_MERGE_RANGE));
    const double min_dist = static_cast<double>(p_f32(&JITTER));
    const double merge_ratio = static_cast<double>(p_f32(&PARTICLE_MERGE_RATIO));
    const double one_val = static_cast<double>(p_f32(&ONE));
    const double half_val = static_cast<double>(p_f32(&HALF));
    const double transfer_scale = static_cast<double>(p_f32(&PARTICLE_TRANSFER_SCALE));
    const double cube_root = p_f64(&PARTICLE_CUBE_ROOT);
    const double power_base = p_f64(&PARTICLE_POWER_BASE);
    const double coverage_scale = static_cast<double>(p_f32(&PARTICLE_COVERAGE_SCALE));
    const double coverage_offset = static_cast<double>(p_f32(&PARTICLE_COVERAGE_OFFSET));
    const double mass_floor = static_cast<double>(p_f32(&PARTICLE_MASS_FLOOR));

    bool changed = false;
    for (unsigned slot = 0; slot != 3; ++slot) {
        auto* const neighbor = node->neighbors[slot];
        if (neighbor == nullptr) continue;
        if (neighbor->kind != node->kind) {
            node->neighbors[slot] = nullptr;
            continue;
        }
        const double dx = static_cast<double>(p_field_f32(neighbor, 0x2C)) - static_cast<double>(p_field_f32(node, 0x2C));
        const double dy = static_cast<double>(p_field_f32(neighbor, 0x30)) - static_cast<double>(p_field_f32(node, 0x30));
        const double dz = static_cast<double>(p_field_f32(neighbor, 0x34)) - static_cast<double>(p_field_f32(node, 0x34));
        double dist = std::sqrt(dz * dz + dy * dy + dx * dx);
        if (dist > merge_range) {
            node->neighbors[slot] = nullptr;
            continue;
        }
        if (dist < min_dist) dist = min_dist;
        const double overlap = (static_cast<double>(p_field_f32(node, 0x14)) +
            static_cast<double>(p_field_f32(neighbor, 0x14))) / dist;
        if (!(overlap > merge_ratio)) {
            continue;
        }

        const double r_ratio = static_cast<double>(p_field_f32(neighbor, 0x14)) /
            static_cast<double>(p_field_f32(node, 0x14));
        const double scaled = (r_ratio < one_val)
            ? (overlap * (r_ratio * r_ratio * r_ratio))
            : (overlap / r_ratio);
        const float amount = static_cast<float>(scaled * step_val * transfer_scale);
        const float neighbor_mass = static_cast<float>(
            static_cast<double>(amount) + static_cast<double>(p_field_f32(neighbor, 0x08)));
        p_field_f32(neighbor, 0x08) = neighbor_mass;
        p_field_f32(neighbor, 0x0C) = static_cast<float>(std::pow(static_cast<double>(neighbor_mass), cube_root));
        const float n_radius = p_field_f32(neighbor, 0x14);
        const double decay_exp = -(static_cast<double>(neighbor_mass) *
            static_cast<double>(p_field_f32(neighbor, 0x20))) /
            (static_cast<double>(n_radius) * static_cast<double>(n_radius));
        const double alpha = (one_val - std::pow(power_base, decay_exp)) * coverage_scale;
        p_field_f32(neighbor, 0x10) = static_cast<float>(alpha);
        p_field_f32(neighbor, 0x00) = static_cast<float>((alpha - coverage_offset) * half_val);

        const float shift = static_cast<float>((half_val / static_cast<double>(neighbor_mass)) * static_cast<double>(amount));
        const float pdx = static_cast<float>((static_cast<double>(p_field_f32(node, 0x2C)) -
            static_cast<double>(p_field_f32(neighbor, 0x2C))) * static_cast<double>(shift));
        const float pdy = static_cast<float>((static_cast<double>(p_field_f32(node, 0x30)) -
            static_cast<double>(p_field_f32(neighbor, 0x30))) * static_cast<double>(shift));
        const float pdz = static_cast<float>((static_cast<double>(p_field_f32(node, 0x34)) -
            static_cast<double>(p_field_f32(neighbor, 0x34))) * static_cast<double>(shift));
        p_field_f32(neighbor, 0x2C) = p_field_f32(neighbor, 0x2C) + pdx;
        p_field_f32(neighbor, 0x30) = p_field_f32(neighbor, 0x30) + pdy;
        p_field_f32(neighbor, 0x34) = p_field_f32(neighbor, 0x34) + pdz;

        const double remaining_mass = static_cast<double>(p_field_f32(node, 0x08)) - static_cast<double>(amount);
        p_field_f32(node, 0x08) = static_cast<float>(remaining_mass);
        if (remaining_mass < mass_floor) p_field_f32(node, 0x08) = 0.0f;
        changed = true;
    }

    if (changed) {
        const float mass = p_field_f32(node, 0x08);
        p_field_f32(node, 0x0C) = static_cast<float>(std::pow(static_cast<double>(mass), cube_root));
        const float radius = p_field_f32(node, 0x14);
        const double decay_exp = -(static_cast<double>(p_field_f32(node, 0x20)) * static_cast<double>(mass)) /
            (static_cast<double>(radius) * static_cast<double>(radius));
        const double alpha = (one_val - std::pow(power_base, decay_exp)) * coverage_scale;
        p_field_f32(node, 0x10) = static_cast<float>(alpha);
        p_field_f32(node, 0x00) = static_cast<float>((alpha - coverage_offset) * half_val);
    }
}

// Main 00584730 / Server 00584240.
void __cdecl MODEL_CONTRIBUTION(void* model) {
    using namespace particle_emission_detail;
    auto& pool = *reinterpret_cast<PrimaryPool*>(primary_pool_storage);
    auto* node = pool.head;
    const auto* geometry = *reinterpret_cast<const volatile ParticleGeometry* const volatile*>(
        static_cast<const std::uint8_t*>(model) + 0x5AE);
    if (geometry == nullptr) return;

    const float pos_x = p_f32(const_cast<const Word*>(&geometry->position[0]));
    const float pos_y = p_f32(const_cast<const Word*>(&geometry->position[1]));
    const float pos_z = p_f32(const_cast<const Word*>(&geometry->position[2]));
    const float vel_x = p_f32(const_cast<const Word*>(&geometry->velocity[0]));
    const float vel_y = p_f32(const_cast<const Word*>(&geometry->velocity[1]));
    const float vel_z = p_f32(const_cast<const Word*>(&geometry->velocity[2]));

    const auto rate = TASK_RATE();
    const double one_val = static_cast<double>(p_f32(&ONE));
    const double half_val = static_cast<double>(p_f32(&HALF));
    const double cap_val = p_f64(&PARTICLE_MODEL_CAP);
    const float step = static_cast<float>(one_val / static_cast<double>(rate));

    const double speed_sq =
        static_cast<double>(vel_z) * static_cast<double>(vel_z) +
        static_cast<double>(vel_y) * static_cast<double>(vel_y) +
        static_cast<double>(vel_x) * static_cast<double>(vel_x);
    double speed_factor = speed_sq * static_cast<double>(p_f32(&PARTICLE_MODEL_SPEED_SCALE));
    if (speed_factor > cap_val) speed_factor = one_val;

    const float buildup = static_cast<float>(
        static_cast<double>(*reinterpret_cast<const volatile float*>(track_buildup_rate)) *
        static_cast<double>(step) * static_cast<double>(p_f32(&PARTICLE_MODEL_TRACK_SCALE)));
    float contribution = buildup;
    double draft_field = static_cast<double>(p_field_f32(model, 0x5A2));
    if (draft_field < one_val) {
        const double floor_val = static_cast<double>(p_f32(&PARTICLE_MODEL_FLOOR));
        if (draft_field < floor_val) draft_field = floor_val;
        const double norm = (draft_field - floor_val) * static_cast<double>(p_f32(&PARTICLE_MODEL_FIELD_SCALE));
        contribution = static_cast<float>(
            ((one_val - norm * norm) * static_cast<double>(p_f32(&PARTICLE_MODEL_RESPONSE)) + one_val) *
            static_cast<double>(buildup));
    }

    const double range_sq = static_cast<double>(p_f32(&PARTICLE_MODEL_RANGE_SQUARED));
    const double min_radius = static_cast<double>(p_f32(&PARTICLE_MODEL_MIN_RADIUS));
    const double first_rate = static_cast<double>(p_f32(&PARTICLE_MODEL_FIRST_RATE));
    const double second_rate = static_cast<double>(p_f32(&PARTICLE_MODEL_SECOND_RATE));
    const double jitter_rate = static_cast<double>(p_f32(&JITTER));
    double particle_factor = static_cast<double>(p_f32(&PARTICLE_ZERO));

    for (; node != nullptr; node = node->next) {
        const float radius = p_field_f32(node, 0x14);
        const double dx = static_cast<double>(pos_x) - static_cast<double>(p_field_f32(node, 0x2C));
        const double dy = static_cast<double>(pos_y) - static_cast<double>(p_field_f32(node, 0x30));
        const double dz = static_cast<double>(pos_z) - static_cast<double>(p_field_f32(node, 0x34));
        float distance = static_cast<float>(dz * dz + dy * dy + dx * dx);
        if (!(static_cast<double>(distance) < range_sq)) continue;
        if (!(static_cast<double>(radius) * static_cast<double>(radius) > static_cast<double>(distance))) continue;

        distance = static_cast<float>(std::sqrt(static_cast<double>(distance)));
        if (static_cast<double>(distance) < min_radius) distance = 0.01f;

        const auto kind = node->kind;
        if (kind == 1 || kind == 2 || kind == 8 || kind == 16) {
            particle_factor = one_val;
        }
        const double gap = static_cast<double>(radius) - static_cast<double>(distance);
        const double half_radius = static_cast<double>(radius) * half_val;
        if (gap < half_radius) {
            particle_factor *= (gap / half_radius);
        }
        if (!(particle_factor >= min_radius)) continue;
        switch (kind) {
        case 1:
            particle_factor *= static_cast<double>(step) * first_rate;
            break;
        case 2:
        case 8:
            particle_factor *= static_cast<double>(buildup) * second_rate;
            break;
        case 16:
            particle_factor *= static_cast<double>(step) * jitter_rate;
            break;
        }
        contribution = static_cast<float>(static_cast<double>(contribution) + particle_factor);
    }

    const double total = speed_factor * static_cast<double>(contribution) +
        static_cast<double>(p_field_f32(model, 0x15B4));
    p_field_f32(model, 0x15B4) = static_cast<float>(total);
    if (total > cap_val) {
        p_field_f32(model, 0x15B4) = 1.0f;
    }
}

}
#pragma optimize("", on)

#if !defined(NR2003_SERVER_FOREGROUND)
#include "particle_system_runtime.inc"
#endif
