#include "game_server_session_advance_internal.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using namespace session_advance_detail;
using nr::physics::track_edge_constant_006ea668;
using nr::physics::normalize_track_vector_005f6a70;

// Main binary64 constants shared with the level and lap timing code.
const double session_advance_time_scale_006ee698 = 0x1.23456789abcdfp-12;
const double session_advance_sine_scale_006ee718 = 0x1.921fb53c8d4f1p+0;
static const float session_advance_time_stride_006ee578 = 3600.0f;

namespace {
float read_direction_protected_f32(void* object, U base_offset) {
    auto* lock_address = reinterpret_cast<std::uint8_t*>(object) + base_offset + 0xc;
    network::lock_protected_005f5890(lock_address);
    auto* key = word<U*>(object, base_offset + 8);
    auto* encoded = word<U*>(object, base_offset);
    const U bits = word(encoded) ^ word(key);
    network::unlock_protected_005f58a0(lock_address);
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
} // namespace

// Main 005A4690, 1,148 bytes.
void __fastcall update_session_direction_005a4690(void* object, void*, U session, U time_low, U time_high) {
    const std::uint64_t time_bits = (static_cast<std::uint64_t>(time_high) << 32) | time_low;
    double time_val = 0.0;
    std::memcpy(&time_val, &time_bits, sizeof(time_val));

    const double session_d = static_cast<double>(static_cast<std::int32_t>(session));
    const float cur_hours = static_cast<float>(session_d + time_val * session_advance_time_scale_006ee698);
    const float total_seconds = static_cast<float>(session_d * session_advance_time_stride_006ee578 + time_val);

    const float limit = read_direction_protected_f32(object, 0x208);
    float heading = 0.0f;
    if (cur_hours > limit) {
        heading = read_direction_protected_f32(object, 0x1dc);
    } else {
        const float limit2 = read_direction_protected_f32(object, 0x208);
        const float interp = static_cast<float>(
            std::sin((static_cast<double>(cur_hours) / limit2) * session_advance_sine_scale_006ee718));
        const float start_1 = read_direction_protected_f32(object, 0x1b0);
        const float target = read_direction_protected_f32(object, 0x1dc);
        const float start_2 = read_direction_protected_f32(object, 0x1b0);
        heading = static_cast<float>((static_cast<double>(target) - start_2) * interp + start_1);
    }

    const float amp1 = read_direction_protected_f32(object, 0x28c);
    const float base_x = static_cast<float>(-std::cos(static_cast<double>(heading)) * amp1);
    const float amp2 = read_direction_protected_f32(object, 0x28c);
    const float base_y = static_cast<float>(-std::sin(static_cast<double>(heading)) * amp2);

    const float span_threshold = *reinterpret_cast<const float*>(&input_span_threshold_006e9824);
    const float phase_scale = *reinterpret_cast<const float*>(session_advance_phase_scale_006f6f90);
    const double p1_raw = static_cast<double>(total_seconds) * span_threshold;
    const auto first_phase = static_cast<std::int32_t>(p1_raw);
    const double p2_raw = static_cast<double>(total_seconds) * phase_scale;
    const auto second_phase = static_cast<std::int32_t>(p2_raw);

    const float blend_1 = static_cast<float>(
        std::sin((p1_raw - static_cast<double>(first_phase)) * session_advance_sine_scale_006ee718));
    const float blend_2 = static_cast<float>(
        std::sin((p2_raw - static_cast<double>(second_phase)) * session_advance_sine_scale_006ee718));

    const float noise_amp = read_direction_protected_f32(object, 0x234);

    const auto random_uniform =
        reinterpret_cast<double(__cdecl*)(std::uint32_t)>(&random_uniform_005f56b0);
    const double edge_half = *reinterpret_cast<const double*>(track_edge_constant_006ea668);
    const double scale_2pi = *reinterpret_cast<const double*>(session_engine_scale_006ee728);

    seed_random_005f5650(
        static_cast<std::int32_t>(word(object, 0x154) + static_cast<U>(first_phase)),
        word(object, 0x2b8));
    const float mag1_a = static_cast<float>(
        ((random_uniform(word(object, 0x2b8)) - edge_half) * noise_amp) * 2.0);
    const float ang1_a = static_cast<float>(random_uniform(word(object, 0x2b8)) * scale_2pi);

    seed_random_005f5650(
        static_cast<std::int32_t>(word(object, 0x154) + static_cast<U>(first_phase + 1)),
        word(object, 0x2b8));
    const float mag1_b = static_cast<float>(
        ((random_uniform(word(object, 0x2b8)) - edge_half) * noise_amp) * 2.0);
    const float ang1_b = static_cast<float>(random_uniform(word(object, 0x2b8)) * scale_2pi);

    seed_random_005f5650(
        static_cast<std::int32_t>(word(object, 0x154) + static_cast<U>(second_phase)),
        word(object, 0x2b8));
    const float mag2_a = static_cast<float>(
        ((random_uniform(word(object, 0x2b8)) - edge_half) * noise_amp) * 2.0);
    const float ang2_a = static_cast<float>(random_uniform(word(object, 0x2b8)) * scale_2pi);

    seed_random_005f5650(
        static_cast<std::int32_t>(word(object, 0x154) + static_cast<U>(second_phase + 1)),
        word(object, 0x2b8));
    const double mag2_b = ((random_uniform(word(object, 0x2b8)) - edge_half) * noise_amp) * 2.0;

    const float mag1 = static_cast<float>((static_cast<double>(mag1_b) - mag1_a) * blend_1 + mag1_a);
    const float mag2 = static_cast<float>((mag2_b - mag2_a) * blend_2 + mag2_a);
    const float ang1 = static_cast<float>((static_cast<double>(ang1_b) - ang1_a) * blend_1 + ang1_a);

    const double ang2_b = random_uniform(word(object, 0x2b8)) * scale_2pi;
    const double ang2 = (ang2_b - ang2_a) * blend_2 + ang2_a;

    word(object, 0x120) = 0;
    const double g1_x = -std::cos(static_cast<double>(ang1)) * mag1;
    const float g1_y = static_cast<float>(-std::sin(static_cast<double>(ang1)) * mag1);
    const double g2_x = -std::cos(ang2) * mag2;
    const float g2_y = static_cast<float>(-std::sin(ang2) * mag2);

    auto* const vec = reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(object) + 0x118);
    vec[0] = static_cast<float>(g1_x + g2_x + base_x);
    vec[1] = static_cast<float>(static_cast<double>(g2_y) + g1_y + base_y);

    const double vx = vec[0];
    const double vy = vec[1];
    const double vz = vec[2];
    word<float>(object, 0x114) = static_cast<float>(std::sqrt(vx * vx + vy * vy + vz * vz));
    normalize_track_vector_005f6a70(vec);
    word<float>(object, 0x110) = static_cast<float>(
        std::atan2(static_cast<double>(vec[1]), static_cast<double>(vec[0])));
}
}
