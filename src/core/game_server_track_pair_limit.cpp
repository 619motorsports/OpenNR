#include "game_server_track_reactions.h"
#include <cstring>

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_three_halves_006ea494;
using menus::audio_direction_power_006f1624;

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline float read_f32(float value) { return value; }

inline float read_f32(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline float u32_to_f32(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline std::uint32_t f32_to_u32(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

inline double call_pair_distance(void* model, void* other) {
    using DistFn = double (__cdecl*)(void*, void*);
    return reinterpret_cast<DistFn>(&track_pair_distance_0052b070)(model, other);
}

inline double call_pair_curve(void* model, void* other, std::uint32_t value, std::uint32_t grip,
    std::uint32_t ceiling, std::uint32_t range, std::uint32_t near_gain, std::uint32_t near_brake,
    std::uint32_t overlap_gain, std::uint32_t overlap_brake, std::uint32_t overlap_speed, std::uint32_t scaled) {
    using CurveFn = double (__cdecl*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
        std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    return reinterpret_cast<CurveFn>(&track_pair_curve_0052acd0)(
        model, other, value, grip, ceiling, range, near_gain, near_brake,
        overlap_gain, overlap_brake, overlap_speed, scaled);
}

inline double call_pair_braking(void* model, void* other, std::uint32_t value) {
    using BrakeFn = double (__cdecl*)(void*, void*, std::uint32_t);
    return reinterpret_cast<BrakeFn>(&track_pair_braking_00401b10)(model, other, value);
}
}

// NR2003.exe 0052B120, 365 bytes. Preserve the rounded scratch value and the final extended maximum.
void __cdecl track_pair_limit_0052b120(void* input_model, void* input_other, std::uint32_t value) {
    auto* model = static_cast<std::uint8_t*>(input_model);
    auto* other = static_cast<std::uint8_t*>(input_other);

    const double dist = call_pair_distance(model, other) - u32_to_f32(value);
    float limit_val = u32_to_f32(value);

    if (dist > read_f32(audio_direction_power_006f1624)) {
        const double dv = static_cast<double>(server_packet_field<float>(model, 0x1872)) -
            server_packet_field<float>(other, 0x1872);
        if (dv < read_f32(track_zero_006ea454)) {
            limit_val = u32_to_f32(0x3B14ACCBu);
        } else {
            limit_val = static_cast<float>(-((dv * dv) / (dist + dist)));
            if (limit_val > read_f32(track_pair_limit_lower_006f51b4)) {
                const float upper = read_f32(track_pair_limit_upper_006f51b0);
                if (limit_val > upper) {
                    limit_val = u32_to_f32(0x3B14ACCBu);
                } else {
                    limit_val = static_cast<float>(
                        (static_cast<double>(limit_val) - upper) * read_f32(track_three_halves_006ea494));
                }
            }
        }
    } else if (dist > read_f32(track_zero_006ea454)) {
        const auto grip = server_packet_field<std::uint32_t>(other, 0x1876);
        limit_val = static_cast<float>(call_pair_curve(model, other, value, grip,
            0xBB14ACCBu, 0x42480000u, 0x3DCCCCCDu, 0x3E800000u,
            0x3E800000u, 0x3ECCCCCDu, 0x3F800000u, 1));
    } else {
        const double pace =
            static_cast<double>(read_f32(
                reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + pace_speed_limit_offset)) *
                read_f32(track_pair_rate_006ea500) +
            read_f32(track_pair_two_006ea450);
        const double raw =
            (static_cast<double>(server_packet_field<float>(model, 0x1872)) - pace) *
            read_f32(track_pair_limit_scale_006f51ac);
        limit_val = static_cast<float>(raw);
        if (raw < read_f32(track_pair_limit_floor_006f51a8)) {
            limit_val = u32_to_f32(0xBAC63BB9u);
        } else if (limit_val > read_f32(track_pair_cap_006ea49c)) {
            limit_val = u32_to_f32(0x3B14ACCBu);
        }
    }

    double result = call_pair_braking(model, other, f32_to_u32(limit_val));
    if (!(result > limit_val)) {
        result = limit_val;
    }

    // ABI: void-declared helper returns live floating-point value in x87 ST(0).
    __asm fld qword ptr [result]
}
}
