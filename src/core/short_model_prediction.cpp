#include "../platform/msvc_alias.h"
#include "short_model_decode.h"
#include <cstring>

namespace {
template <class To, class From>
inline To bit_cast_u32(From src) {
    NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
    To dst;
    std::memcpy(&dst, &src, sizeof(To));
    return dst;
}
}
#include <cmath>

namespace nr2003::core {
using nr::physics::track_half_006ea44c;
using nr::physics::track_one_006e97d8;
using nr::physics::surface_three_quarters_006ed6c8;

// NR2003.exe 0059FAD0, 1374 bytes.
std::uint32_t __thiscall ShortModelPrediction::predict_0059fad0(
    std::int32_t tick_count, void* frame, std::uint32_t rate_bits, std::uint32_t mode) {
    auto* model = reinterpret_cast<void*>(this);
    const float half = *reinterpret_cast<const float*>(&track_half_006ea44c);
    const float one = *reinterpret_cast<const float*>(&track_one_006e97d8);
    const float three_quarters = *reinterpret_cast<const float*>(&surface_three_quarters_006ed6c8);

    const float ticks = static_cast<float>(tick_count);
    const float inv_dt = bit_cast_u32<float>(rate_bits) / ticks;

    float velocity[3] = {
        (track_reset_field<float>(frame, 0) - track_reset_field<float>(model, 4)) * inv_dt,
        (track_reset_field<float>(frame, 4) - track_reset_field<float>(model, 8)) * inv_dt,
        (track_reset_field<float>(frame, 8) - track_reset_field<float>(model, 12)) * inv_dt,
    };

    if (static_cast<std::uint8_t>(mode) != 0) {
        float direction[3]{};
        if (track_reset_field<std::uint8_t>(model, 0x324) & 4u) {
            const float speed = std::sqrt(
                velocity[2] * velocity[2] + velocity[1] * velocity[1] + velocity[0] * velocity[0]);
            const float scale_num = speed * *reinterpret_cast<const float*>(short_model_literal_006f6ea4);
            const float scale_den =
                *reinterpret_cast<const float*>(model_prepare_scalar_00b8f258) *
                *reinterpret_cast<const float*>(short_model_literal_006f6ea0);
            const float factor = scale_num / scale_den;
            direction[0] = factor * track_reset_field<float>(model, 0xb4) + velocity[0];
            direction[1] = factor * track_reset_field<float>(model, 0xb8) + velocity[1];
        } else {
            direction[0] = velocity[0];
            direction[1] = velocity[1];
        }
        std::uint32_t yaw = 0;
        std::uint32_t pitch = 0;
        std::uint32_t roll = 0;
        track_direction_angles_005f5d60(
            &yaw, &pitch, &roll, direction, reinterpret_cast<const std::uint8_t*>(frame) + 0x24);
        write_track_angles_005f5a90(frame, yaw, pitch, roll);
    }

    if (track_reset_field<std::uint8_t>(model, 0x324) & 2u) {
        const float qx = track_reset_field<float>(frame, 0x7c);
        const float qy = track_reset_field<float>(frame, 0x80);
        const float qz = track_reset_field<float>(frame, 0x84);
        const float qw = track_reset_field<float>(frame, 0x88);

        float diff[3] = {
            qx - track_reset_field<float>(model, 0x80),
            qy - track_reset_field<float>(model, 0x84),
            qz - track_reset_field<float>(model, 0x88),
        };
        float dw = qw - track_reset_field<float>(model, 0x8c);
        const float dist_sq = diff[2] * diff[2] + diff[1] * diff[1] + diff[0] * diff[0] + dw * dw;
        if (!(dist_sq < one)) {
            diff[0] = qx + track_reset_field<float>(model, 0x80);
            diff[1] = qy + track_reset_field<float>(model, 0x84);
            diff[2] = qz + track_reset_field<float>(model, 0x88);
            dw = track_reset_field<float>(model, 0x8c) + qw;
        }

        const float two_inv_dt = inv_dt + inv_dt;
        float angular[3] = {
            ((diff[0] * qw - dw * qx) - (diff[2] * qy - diff[1] * qz)) * two_inv_dt,
            ((diff[1] * qw - dw * qy) - (diff[0] * qz - diff[2] * qx)) * two_inv_dt,
            ((diff[2] * qw - dw * qz) - (diff[1] * qx - diff[0] * qy)) * two_inv_dt,
        };

        velocity[0] = velocity[0] * half + track_reset_field<float>(model, 0x9c) * half;
        velocity[1] = velocity[1] * half + track_reset_field<float>(model, 0xa0) * half;
        velocity[2] = velocity[2] * half + track_reset_field<float>(model, 0xa4) * half;

        const auto flags = track_reset_field<std::uint8_t>(model, 0x324);
        track_reset_field<float>(model, 0xc4) =
            ticks * three_quarters + track_reset_field<float>(model, 0xc4) * half;

        float acceleration[3] = {
            (velocity[0] - track_reset_field<float>(model, 0x9c)) * inv_dt,
            (velocity[1] - track_reset_field<float>(model, 0xa0)) * inv_dt,
            (velocity[2] - track_reset_field<float>(model, 0xa4)) * inv_dt,
        };

        if (flags & 4u) {
            acceleration[0] = acceleration[0] * half + track_reset_field<float>(model, 0xb4) * half;
            acceleration[1] = acceleration[1] * half + track_reset_field<float>(model, 0xb8) * half;
            acceleration[2] = acceleration[2] * half + track_reset_field<float>(model, 0xbc) * half;

            angular[0] = angular[0] * half + track_reset_field<float>(model, 0xa8) * half;
            angular[1] = angular[1] * half + track_reset_field<float>(model, 0xac) * half;
            angular[2] = angular[2] * half + track_reset_field<float>(model, 0xb0) * half;
        }

        track_reset_field<float>(model, 0xb4) = acceleration[0];
        track_reset_field<float>(model, 0xb8) = acceleration[1];
        track_reset_field<float>(model, 0xbc) = acceleration[2];
        track_reset_field<float>(model, 0xa8) = angular[0];
        track_reset_field<float>(model, 0xac) = angular[1];
        track_reset_field<float>(model, 0xb0) = angular[2];
        track_reset_field<std::uint32_t>(model, 0x324) |= 4u;
    } else {
        track_reset_field<std::uint32_t>(model, 0xa8) = 0;
        track_reset_field<std::uint32_t>(model, 0xac) = 0;
        track_reset_field<std::uint32_t>(model, 0xb0) = 0;
        track_reset_field<float>(model, 0xc4) = ticks * half;
    }

    track_reset_field<float>(model, 0x9c) = velocity[0];
    track_reset_field<float>(model, 0xa0) = velocity[1];
    track_reset_field<float>(model, 0xa4) = velocity[2];
    const auto result = track_reset_field<std::uint32_t>(model, 0x324) | 2u;
    track_reset_field<std::uint32_t>(model, 0x324) = result;
    return result;
}
}
