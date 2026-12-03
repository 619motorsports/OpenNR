#include "audio_root.h"
#include "audio_buffer_layout.h"
#include "../core/crt_curve_math.h"
#include "../core/platform_input.h"
#include "../physics/track_coordinates.h"

#include <cmath>
#include <cstring>

namespace nr2003::server {
extern unsigned char server_zero_state_00760000[0x84f000];
float __cdecl spatial_direction_gain_004f3185(const volatile float*, float);
}

namespace nr2003::menus {

namespace {

float float_constant(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

double double_constant(std::uint64_t bits) {
    double value = 0.0;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

template<bool Server>
void update_audio_root_spatial_voice(AudioRoot* root, void** input, const float* gains) {
    using nr::physics::track_one_006e97d8;
    using nr::physics::track_zero_006ea454;
    using nr2003::core::input_span_threshold_006e9824;
    auto* voice = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    auto* listener = static_cast<volatile AudioRoot*>(root)->listener;
    auto* base_volume = reinterpret_cast<const volatile float*>(voice + 0x20);
    auto* position = *reinterpret_cast<const float* const volatile*>(voice + 0x14e);
    if (!position && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x152)) {
        position = *reinterpret_cast<const float* const volatile*>(voice + 0x14);
    }
    auto* velocity_pose = *reinterpret_cast<const float* const volatile*>(voice + 0x14e);
    if (!velocity_pose && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x152)) {
        velocity_pose = *reinterpret_cast<const float* const volatile*>(voice + 0x14);
    }
    float maximum_distance = track_zero_006ea454;
    if (auto* source = *reinterpret_cast<std::uint8_t* const volatile*>(voice + 8)) {
        maximum_distance = *reinterpret_cast<const volatile float*>(source + 0x0c);
    }
    const double delta_x = static_cast<double>(position[0]) - static_cast<double>(listener[0]);
    const float delta_y = static_cast<float>(static_cast<double>(position[1]) - static_cast<double>(listener[1]));
    const double delta_z = static_cast<double>(position[2]) - static_cast<double>(listener[2]);
    const double raw_distance = std::sqrt(
        delta_z * delta_z + static_cast<double>(delta_y) * static_cast<double>(delta_y) + delta_x * delta_x);
    const float distance = static_cast<float>(raw_distance);
    float normalized[3];
    if (raw_distance > double_constant(audio_volume_threshold_006f3c68)) {
        const double inv_distance = static_cast<double>(track_one_006e97d8) / static_cast<double>(distance);
        normalized[0] = static_cast<float>(delta_x * inv_distance);
        normalized[1] = static_cast<float>(static_cast<double>(delta_y) * inv_distance);
        normalized[2] = static_cast<float>(delta_z * inv_distance);
    } else {
        normalized[0] = 0.0f;
        normalized[1] = 0.0f;
        normalized[2] = 0.0f;
    }
    float transformed[3];
    transform_listener_vector_005f6dc0(transformed, listener + 22, normalized);
    float direction_gain = 1.0f;
    const float percent_scale = float_constant(audio_percent_scale_006ea4a4);
    if (static_cast<volatile AudioRoot*>(root)->offset > track_zero_006ea454 &&
        distance > percent_scale) {
        std::uint32_t absolute_bits;
        std::memcpy(&absolute_bits, transformed, 4);
        absolute_bits &= 0x7fffffff;
        float absolute;
        std::memcpy(&absolute, &absolute_bits, 4);
        if (absolute > percent_scale) {
            if constexpr (Server) {
                direction_gain = server::spatial_direction_gain_004f3185(
                    reinterpret_cast<const volatile float*>(reinterpret_cast<const std::uint8_t*>(root) + 0x10),
                    absolute);
            } else {
                const double exponent = static_cast<double>(static_cast<volatile AudioRoot*>(root)->offset) *
                    static_cast<double>(float_constant(audio_direction_power_006f1624));
                direction_gain = static_cast<float>(
                    std::pow(static_cast<double>(absolute), exponent) *
                    double_constant(audio_direction_scale_006f3c60) +
                    double_constant(audio_direction_floor_006f3c58));
            }
        } else {
            const std::uint32_t floor = 0x3ba3d70a;
            std::memcpy(&direction_gain, &floor, 4);
        }
    }
    double attenuation = static_cast<double>(track_one_006e97d8);
    if (!(distance < maximum_distance) && distance > track_one_006e97d8) {
        const double ratio = static_cast<double>(maximum_distance) / static_cast<double>(distance);
        attenuation = ratio * ratio;
    }
    voice = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    const float spatial_gain = *reinterpret_cast<volatile std::uint8_t*>(voice + 0x153) != 0
        ? static_cast<float>(static_cast<double>(direction_gain) *
            static_cast<double>(static_cast<volatile AudioRoot*>(root)->gain))
        : track_one_006e97d8;
    *reinterpret_cast<volatile float*>(voice + 0x3c) = spatial_gain;
    const auto channel = *reinterpret_cast<const volatile std::uint32_t*>(voice + 0x24);
    *reinterpret_cast<volatile float*>(voice + 0x2c) = static_cast<float>(
        static_cast<double>(gains[channel]) * static_cast<double>(spatial_gain) *
        attenuation * static_cast<double>(*base_volume));
    const double sound_speed = static_cast<double>(float_constant(audio_sound_speed_006f3c50));
    const double listener_proj =
        static_cast<double>(normalized[2]) * static_cast<double>(listener[5]) +
        static_cast<double>(normalized[1]) * static_cast<double>(listener[4]) +
        static_cast<double>(normalized[0]) * static_cast<double>(listener[3]) + sound_speed;
    const double voice_proj =
        static_cast<double>(normalized[2]) * static_cast<double>(velocity_pose[5]) +
        static_cast<double>(normalized[1]) * static_cast<double>(velocity_pose[4]) +
        static_cast<double>(normalized[0]) * static_cast<double>(velocity_pose[3]) + sound_speed;
    *reinterpret_cast<volatile float*>(voice + 0x40) = static_cast<float>(listener_proj / voice_proj);
    const float span_threshold = float_constant(input_span_threshold_006e9824);
    if (distance > span_threshold) {
        const double pan_angle =
            std::atan2(static_cast<double>(transformed[1]), std::fabs(static_cast<double>(transformed[0]))) *
            double_constant(audio_pan_scale_006f3c48);
        if (!(pan_angle == static_cast<double>(track_zero_006ea454))) {
            *reinterpret_cast<volatile float*>(voice + 0x44) = static_cast<float>(
                (pan_angle / static_cast<double>(distance)) *
                (static_cast<double>(distance) - static_cast<double>(span_threshold)));
            return;
        }
    }
    *reinterpret_cast<volatile std::uint32_t*>(voice + 0x44) = 0;
}
}

#if !defined(NR2003_SERVER_AUDIO)
void __fastcall update_audio_root_spatial_voice_004f3530(AudioRoot* root, void*, void** input) {
    update_audio_root_spatial_voice<false>(root, input, audio_channel_gain_00a57330);
}
#endif

}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

// Server 004F3040..004F32C1 uses private gains and the Server power routine.
void __fastcall update_audio_root_spatial_voice_004f3040(menus::AudioRoot* root, void*, void** input) {
    menus::update_audio_root_spatial_voice<true>(root, input,
        reinterpret_cast<const float*>(server_zero_state_00760000 + (0x00a563a0 - 0x00760000)));
}

}
#endif
