#include "main_model_render_particles.h"
#include "core/game_server_track_initialize.h"
#include "menus/audio_buffer_layout.h"
#include "menus/sound_curves.h"
#include "physics/track_links.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "physics/track_coordinates.h"
#endif

#include <cmath>
#include <cstddef>
#include <cstring>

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
    float best = 0.0f;
    std::memcpy(&best, &PARTICLE_LIMIT, sizeof(best));
    *result = nullptr;
    if (cursor == nullptr) {
        return 0;
    }
    do {
        const float score = *reinterpret_cast<const volatile float*>(cursor);
        if (best > score) {
            best = score;
            *result = cursor;
        }
        cursor = *reinterpret_cast<std::uint8_t* volatile*>(cursor + 0xA8);
    } while (cursor != nullptr);
    auto* chosen = *result;
    if (chosen == nullptr) return 0;
    const auto kind = *reinterpret_cast<volatile std::int32_t*>(chosen + 0x28);
    if (kind > 0 && (kind <= 2 || kind == 16)) PARTICLE_MERGE(chosen);
    return 1;
}

namespace particle_merge_detail {
inline float load_f32(const void* p) {
    float v = 0.0f;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
inline double load_f64(const void* p) {
    double v = 0.0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
}

// Main 00582450..00582682 / Server 00581F60..00582192.
__declspec(noinline) void __cdecl PARTICLE_MERGE(void* target_ptr) {
    using particle_merge_detail::load_f32;
    using particle_merge_detail::load_f64;
    auto* target = static_cast<std::uint8_t*>(target_ptr);
    auto* neighbors = reinterpret_cast<std::uint8_t* volatile*>(target + 0xB0);
    const double zero_val = static_cast<double>(load_f32(&PARTICLE_ZERO));
    const double min_dist = static_cast<double>(load_f32(&PARTICLE_DISTANCE));
    const double threshold = static_cast<double>(load_f32(&PARTICLE_THRESHOLD));
    const double minimum = static_cast<double>(load_f32(&PARTICLE_MINIMUM));
    const double one_val = static_cast<double>(load_f32(&PARTICLE_ONE));
    const double exponent = load_f64(&PARTICLE_EXPONENT);
    const double base_val = load_f64(&PARTICLE_BASE);
    const double scale_val = static_cast<double>(load_f32(&PARTICLE_SCALE));
    const double offset_val = static_cast<double>(load_f32(&PARTICLE_OFFSET));
    const double half_val = static_cast<double>(load_f32(&PARTICLE_HALF));

    float coefficient[3] = {0.0f, 0.0f, 0.0f};
    double total = zero_val;
    for (int index = 0; index != 3; ++index) {
        auto* neighbor = neighbors[index];
        if (neighbor == nullptr || *reinterpret_cast<volatile std::int32_t*>(neighbor + 0x28) < 0) continue;
        const float dx = *reinterpret_cast<const volatile float*>(neighbor + 0x2C) -
            *reinterpret_cast<const volatile float*>(target + 0x2C);
        const float dy = *reinterpret_cast<const volatile float*>(neighbor + 0x30) -
            *reinterpret_cast<const volatile float*>(target + 0x30);
        const float dz = *reinterpret_cast<const volatile float*>(neighbor + 0x34) -
            *reinterpret_cast<const volatile float*>(target + 0x34);
        double dist = std::sqrt(
            static_cast<double>(dz) * static_cast<double>(dz) +
            static_cast<double>(dy) * static_cast<double>(dy) +
            static_cast<double>(dx) * static_cast<double>(dx));
        if (dist < min_dist) dist = min_dist;
        const double ratio = (static_cast<double>(*reinterpret_cast<const volatile float*>(target + 0x14)) +
            static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 0x14))) / dist;
        if (ratio > threshold) {
            coefficient[index] = static_cast<float>(
                static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 0x14)) /
                static_cast<double>(*reinterpret_cast<const volatile float*>(target + 0x14)));
        } else {
            coefficient[index] = 0.0f;
        }
        total += static_cast<double>(coefficient[index]);
    }
    if (!(total > minimum)) {
        return;
    }
    const float reciprocal = static_cast<float>(one_val / total);
    for (int index = 0; index != 3; ++index) {
        auto* neighbor = neighbors[index];
        if (neighbor == nullptr || *reinterpret_cast<volatile std::int32_t*>(neighbor + 0x28) < 0) continue;
        double ratio = static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 0x14)) /
            static_cast<double>(*reinterpret_cast<const volatile float*>(target + 0x14));
        if (ratio > one_val) {
            ratio = one_val;
        } else {
            ratio = ratio * ratio * ratio;
        }
        const float contribution = static_cast<float>(
            static_cast<double>(coefficient[index]) *
            static_cast<double>(*reinterpret_cast<const volatile float*>(target + 8)) *
            ratio * static_cast<double>(reciprocal));
        const float next_mass = static_cast<float>(
            static_cast<double>(contribution) +
            static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 8)));
        *reinterpret_cast<volatile float*>(neighbor + 8) = next_mass;
        *reinterpret_cast<volatile float*>(neighbor + 0x0C) = static_cast<float>(
            std::pow(static_cast<double>(next_mass), exponent));
        const float radius = *reinterpret_cast<const volatile float*>(neighbor + 0x14);
        const double decay_exp = -(static_cast<double>(next_mass) *
            static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 0x20))) /
            (static_cast<double>(radius) * static_cast<double>(radius));
        const double alpha = (one_val - std::pow(base_val, decay_exp)) * scale_val;
        *reinterpret_cast<volatile float*>(neighbor + 0x10) = static_cast<float>(alpha);
        *reinterpret_cast<volatile float*>(neighbor) = static_cast<float>((alpha - offset_val) * half_val);
        const float dx = *reinterpret_cast<const volatile float*>(target + 0x2C) -
            *reinterpret_cast<const volatile float*>(neighbor + 0x2C);
        const float dy = *reinterpret_cast<const volatile float*>(target + 0x30) -
            *reinterpret_cast<const volatile float*>(neighbor + 0x30);
        const float dz = *reinterpret_cast<const volatile float*>(target + 0x34) -
            *reinterpret_cast<const volatile float*>(neighbor + 0x34);
        const double shift = (half_val / static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 8))) *
            static_cast<double>(contribution);
        *reinterpret_cast<volatile float*>(neighbor + 0x2C) = static_cast<float>(
            static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 0x2C)) +
            static_cast<double>(dx) * shift);
        *reinterpret_cast<volatile float*>(neighbor + 0x30) = static_cast<float>(
            static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 0x30)) +
            static_cast<double>(dy) * shift);
        *reinterpret_cast<volatile float*>(neighbor + 0x34) = static_cast<float>(
            static_cast<double>(*reinterpret_cast<const volatile float*>(neighbor + 0x34)) +
            static_cast<double>(dz) * shift);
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
