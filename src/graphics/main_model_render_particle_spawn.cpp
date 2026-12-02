#include "main_model_render_particles.h"
#include "core/random.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_model_damage_adjust.h"
#include "menus/sound_curves.h"
#include "physics/track_links.h"
#include <cmath>
#include <cstring>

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

namespace {
inline float spawn_f32(const void* p) {
    float v = 0.0f;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
inline double spawn_f64(const void* p) {
    double v = 0.0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
inline double call_uniform(std::uint32_t seed) {
    return reinterpret_cast<double (__cdecl *)(std::uint32_t)>(SPAWN_UNIFORM)(seed);
}
}

// Both images copy the packet in the same order after allocation.
static void __cdecl initialize_particle_packet(
    void* position_ptr, void* velocity_ptr, std::uint32_t mass_bits, std::uint32_t kind,
    std::uint8_t* node) {
    auto* position = static_cast<volatile std::uint32_t*>(position_ptr);
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x2C) = position[0];
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x30) = position[1];
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x34) = position[2];
    if (kind == 2) {
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x20) = 0x3FC00000;
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x24) = 0x40200000;
    } else if (kind == 16) {
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x20) = 0x40200000;
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x24) = 0x40400000;
        if (call_uniform(0) < spawn_f64(&particle_type_chance)) kind = 1;
    } else {
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x20) = 0x40400000;
        *reinterpret_cast<volatile std::uint32_t*>(node + 0x24) = 0x40800000;
    }
    auto* velocity = static_cast<volatile std::uint32_t*>(velocity_ptr);
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x28) = kind;
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x44) = velocity[0];
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x48) = velocity[1];
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x4C) = velocity[2];
    *reinterpret_cast<volatile std::uint32_t*>(node + 8) = mass_bits;

    const float mass = spawn_f32(&mass_bits);
    *reinterpret_cast<volatile float*>(node + 0x0C) = static_cast<float>(
        std::pow(static_cast<double>(mass), spawn_f64(&particle_power_exponent)));
    const float radius = static_cast<float>(
        call_uniform(0) * static_cast<double>(spawn_f32(&particle_random_scale)) +
        static_cast<double>(spawn_f32(&particle_half)));
    *reinterpret_cast<volatile float*>(node + 0x14) = radius;

    const double decay_exp = -(static_cast<double>(*reinterpret_cast<const volatile float*>(node + 0x20)) *
        static_cast<double>(mass)) / (static_cast<double>(radius) * static_cast<double>(radius));
    const double alpha = (static_cast<double>(spawn_f32(&particle_one)) -
        std::pow(spawn_f64(&particle_power_base), decay_exp)) *
        static_cast<double>(spawn_f32(&particle_result_scale));
    *reinterpret_cast<volatile float*>(node + 0x10) = static_cast<float>(alpha);
    *reinterpret_cast<volatile std::uint32_t*>(node + 0x1C) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(node) = 0x447A0000u;
    SPAWN_NEIGHBORS(node);
}

// NR2003.exe 00583800..0058392A and server.exe 00583310..0058343A.
std::uint32_t __cdecl SPAWN_PARTICLE(
    void* position, void* velocity, std::uint32_t mass_bits, std::uint32_t kind) {
    void* node = nullptr;
#if defined(NR2003_SERVER_FOREGROUND)
    auto* pool = reinterpret_cast<ModelRenderParticlePool*>(server_zero_state_00760000 + 0x609648);
    if (pool->allocate_00581e30(&node, 1) == 0) return 0;
#else
    auto* pool = reinterpret_cast<ModelRenderParticlePool*>(track_object_free_00d6a5d8);
    if (pool->allocate_00582320(&node, 1) == 0) return 0;
#endif
    initialize_particle_packet(position, velocity, mass_bits, kind, static_cast<std::uint8_t*>(node));
    return 1;
}

// NR2003.exe 00583930..005839FE and server.exe 00583440..0058350E.
void __cdecl SPAWN_NEIGHBORS(void* particle) {
    auto* target = static_cast<std::uint8_t*>(particle);
    float distance_bounds[3] = { 625.0f, 625.0f, 625.0f };
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB0) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB4) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(target + 0xB8) = 0;
    auto* cursor = *reinterpret_cast<std::uint8_t* volatile*>(particle_head);
    for (; cursor != nullptr; cursor = *reinterpret_cast<std::uint8_t* volatile*>(cursor + 0xA8)) {
        if (cursor == target) continue;
        const auto candidate_kind = *reinterpret_cast<volatile std::uint32_t*>(cursor + 0x28);
        const auto target_kind = *reinterpret_cast<volatile std::uint32_t*>(target + 0x28);
        if (candidate_kind != target_kind) continue;

        const double dx = static_cast<double>(*reinterpret_cast<const volatile float*>(cursor + 0x2C)) -
            static_cast<double>(*reinterpret_cast<const volatile float*>(target + 0x2C));
        const double dy = static_cast<double>(*reinterpret_cast<const volatile float*>(cursor + 0x30)) -
            static_cast<double>(*reinterpret_cast<const volatile float*>(target + 0x30));
        const double dz = static_cast<double>(*reinterpret_cast<const volatile float*>(cursor + 0x34)) -
            static_cast<double>(*reinterpret_cast<const volatile float*>(target + 0x34));
        const double dist_sq = dz * dz + dx * dx + dy * dy;
        int index = 0;
        for (; index != 3; ++index) {
            if (dist_sq < static_cast<double>(distance_bounds[index])) break;
        }
        if (index != 3) {
            for (int slot = 2; slot > index; --slot) {
                *reinterpret_cast<volatile std::uint32_t*>(target + 0xB0 + 4 * slot) =
                    *reinterpret_cast<volatile std::uint32_t*>(target + 0xAC + 4 * slot);
                distance_bounds[slot] = distance_bounds[slot - 1];
            }
            distance_bounds[index] = static_cast<float>(dist_sq);
            *reinterpret_cast<std::uint8_t* volatile*>(target + 0xB0 + 4 * index) = cursor;
        }
    }
}
}
#pragma optimize("", on)
