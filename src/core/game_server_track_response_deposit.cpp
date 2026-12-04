#include "game_server_track_response.h"
#include <cstring>

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
extern const std::uint8_t track_response_deposit_limit_006f52dc[];

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline float read_f32(float value) { return value; }

inline float u32_to_f32(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
}

// NR2003.exe 00533EA0, 430 bytes. The first stack argument remains unused.
__declspec(noinline) void __thiscall SessionTrackFinishChild::deposit_response_00533ea0(
    void*, std::uint32_t response, std::uint32_t damping) {
    auto* child = reinterpret_cast<std::uint8_t*>(this);
    const auto first = static_cast<std::int32_t>(static_cast<std::uint32_t>(
        track_response_index_005337e0(server_packet_field<std::uint32_t>(child, 0))) - 1u);
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(
        track_response_index_005337e0(server_packet_field<std::uint32_t>(child, 4))) + 1u);
    const auto middle = track_response_index_005337e0(server_packet_field<std::uint32_t>(child, 8));

    const auto left_span = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(middle) - static_cast<std::uint32_t>(first));
    const auto right_span = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(last) - static_cast<std::uint32_t>(middle));
    const float one = read_f32(track_one_006e97d8);
    const float left_inverse = static_cast<float>(static_cast<double>(one) / left_span);
    const float right_inverse = static_cast<float>(static_cast<double>(one) / right_span);

    if (first > last) return;

    const float response_val = u32_to_f32(response);
    const float damping_val = u32_to_f32(damping);
    const float zero = read_f32(track_zero_006ea454);
    const float half = read_f32(track_half_006ea44c);
    const float deposit_limit = read_f32(track_response_deposit_limit_006f52dc);
    const float cell_limit = read_f32(track_response_cell_limit_006f5254);

    auto* limits = *reinterpret_cast<float* volatile*>(track_response_limits_0074bf54);
    std::int32_t up = 0;
    std::int32_t down = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(last) - static_cast<std::uint32_t>(first));
    std::int32_t index = first;

    do {
        float additive = 0.0f;
        if (damping_val > zero) {
            const double weight = (index <= middle)
                ? (static_cast<double>(up) * left_inverse)
                : (static_cast<double>(down) * right_inverse);
            additive = static_cast<float>(weight * damping_val);
        }

        double value = response_val;
        if (response_val < deposit_limit) {
            const double weight = (index <= middle)
                ? (static_cast<double>(up) * left_inverse)
                : (static_cast<double>(down) * right_inverse);
            value = (weight + one) * half * response_val;
        }

        const double total = value + additive;
        auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
        if (total < samples[index]) {
            samples[index] = static_cast<float>(total);
            auto* marks = *reinterpret_cast<std::uint8_t** volatile*>(track_response_marks_0074bf50);
            marks[index] = child;
            limits = *reinterpret_cast<float* volatile*>(track_response_limits_0074bf54);
            const float child_limit = server_packet_field<float>(child, 0x20);
            if (child_limit < limits[index]) {
                limits[index] = child_limit;
                limits = *reinterpret_cast<float* volatile*>(track_response_limits_0074bf54);
            }
        } else {
            const float child_limit = server_packet_field<float>(child, 0x20);
            const bool should_update = (child_limit < limits[index]) ||
                (additive > zero && limits[index] == cell_limit);
            if (should_update) {
                limits[index] = child_limit;
                auto* cur_samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                cur_samples[index] = static_cast<float>(static_cast<double>(additive) + cur_samples[index]);
                auto* marks = *reinterpret_cast<std::uint8_t** volatile*>(track_response_marks_0074bf50);
                if (!marks[index]) marks[index] = child;
                limits = *reinterpret_cast<float* volatile*>(track_response_limits_0074bf54);
            }
        }

        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
        ++up;
        --down;
    } while (index <= last);
}
}
