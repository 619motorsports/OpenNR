#include "game_server_track_geometry.h"
#include "crt_curve_math.h"
#include "../menus/audio_buffer_layout.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::track_length_00516e1a;
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using nr::physics::track_constant_006ea478;
using nr::physics::track_edge_constant_006ecfc8;
using nr::physics::track_edge_constant_006e9838;
using menus::audio_fade_step_006ea4cc;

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

inline double read_f64(const void* ptr) {
    double value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline double read_f64(double value) { return value; }

inline float u32_to_f32(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline double call_track_length() {
    using LengthFn = double (__cdecl*)();
    return reinterpret_cast<LengthFn>(&track_length_00516e1a)();
}

inline double call_segment_radius(std::uint32_t segment) {
    using RadiusFn = double (__cdecl*)(std::uint32_t);
    return reinterpret_cast<RadiusFn>(&track_segment_radius_00516f1a)(segment);
}

inline double call_pair_wrap(std::uint32_t first_pos, std::uint32_t second_pos) {
    using WrapFn = double (__cdecl*)(std::uint32_t, std::uint32_t);
    return reinterpret_cast<WrapFn>(&track_pair_wrap_00516d3a)(first_pos, second_pos);
}
}

// NR2003.exe 0052ACD0, 924 bytes. Incoming words retain their native scratch aliases.
void __cdecl track_pair_curve_0052acd0(void* input_model, void* input_other,
    std::uint32_t value, std::uint32_t grip, std::uint32_t ceiling, std::uint32_t range,
    std::uint32_t near_gain, std::uint32_t near_brake, std::uint32_t overlap_gain,
    std::uint32_t overlap_brake, std::uint32_t overlap_speed, std::uint32_t scaled) {
    auto* model = static_cast<std::uint8_t*>(input_model);
    auto* other = static_cast<std::uint8_t*>(input_other);

    const float zero = read_f32(track_zero_006ea454);
    const float one = read_f32(track_one_006e97d8);
    const float half = read_f32(track_half_006ea44c);

    float value_f = u32_to_f32(value);
    if ((server_packet_field<std::uint32_t>(model, 0x139F) & 0x400u) != 0) {
        const float ratio = static_cast<float>(
            static_cast<double>(server_packet_field<float>(model, 0x186A)) / call_track_length());
        if (track_model_special_00535490(model)) {
            value_f = static_cast<float>((static_cast<double>(ratio) * half + one) * value_f);
        }
    }

    float grip_f = u32_to_f32(grip);
    float rel_speed;
    if (static_cast<std::uint8_t>(scaled) != 0) {
        const double radius_ext = call_segment_radius(server_packet_field<std::uint32_t>(other, 0x1866));
        const float radius = static_cast<float>(radius_ext);
        double radius_factor;
        if (radius_ext == zero) {
            radius_factor = one;
        } else {
            const double shifted = static_cast<double>(radius) - server_packet_field<float>(model, 0x1886);
            if ((shifted / radius) > read_f32(audio_fade_step_006ea4cc)) {
                radius_factor = static_cast<double>(radius) / shifted;
            } else {
                radius_factor = read_f32(track_constant_006ea478);
            }
        }
        const double speed_scale = static_cast<double>(server_packet_field<float>(other, 0x1ABE)) / radius_factor;
        grip_f = static_cast<float>(static_cast<double>(grip_f) * speed_scale);
        rel_speed = static_cast<float>(
            static_cast<double>(server_packet_field<float>(model, 0x1872)) -
            speed_scale * server_packet_field<float>(other, 0x1872));
    } else {
        rel_speed = static_cast<float>(
            static_cast<double>(server_packet_field<float>(model, 0x1872)) -
            server_packet_field<float>(other, 0x1872));
    }

    auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    auto* vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    using ResponseQuery = double (__thiscall*)(void*, void*, std::uint32_t);
    const float response = static_cast<float>(server_packet_field<ResponseQuery>(vtable, 0x3C)(
        receiver, model, server_packet_field<std::uint32_t>(other, 0x186A)));

    const double wrapped = call_pair_wrap(
        server_packet_field<std::uint32_t>(model, 0x186A),
        server_packet_field<std::uint32_t>(other, 0x186A));
    const float wrapped_f = static_cast<float>(wrapped);
    const float abs_dist = std::fabs(wrapped_f);

    double blend;
    if (abs_dist < read_f32(track_edge_constant_006ecfc8)) {
        blend = zero;
    } else if (abs_dist < read_f32(track_pair_blend_upper_006f51a4)) {
        blend = (static_cast<double>(abs_dist) - read_f32(track_edge_constant_006ecfc8)) *
            read_f32(track_pair_blend_scale_006f51a0);
    } else {
        blend = one;
    }

    const double width_sum = static_cast<double>(server_packet_field<float>(model, 0x1AC2)) +
        server_packet_field<float>(other, 0x1AC2);
    const double gap_ext =
        width_sum * (one - blend) * wrapped_f * half + blend * response - value_f;
    const float gap = static_cast<float>(gap_ext);

    const float range_f = u32_to_f32(range);
    const float ceiling_f = u32_to_f32(ceiling);
    double result;
    bool do_soften = true;
    bool store_value = true;

    if (gap_ext < zero) {
        double denom = static_cast<double>(read_f32(track_pair_three_006ea448)) - value_f;
        const float braking_base = read_f32(track_pair_braking_base_006e9820);
        if (denom > braking_base) {
            denom = braking_base;
        }
        double t = static_cast<double>(gap) / denom;
        const float other_grip = server_packet_field<float>(other, 0x1876);
        if (t > one) {
            t = one;
            grip_f = other_grip;
        } else {
            grip_f = static_cast<float>((one - t) * grip_f + t * other_grip);
        }
        if (grip_f < zero) {
            t *= (one - static_cast<double>(grip_f) * read_f32(track_curve_overlap_scale_006f49b0));
        }
        const double weight = t * t + one;
        result =
            (static_cast<double>(u32_to_f32(overlap_gain)) * weight *
                read_f32(model_prepare_numerator_006e9818) * gap -
            weight * u32_to_f32(overlap_brake) *
                read_f32(track_curve_brake_scale_006f519c) * rel_speed) +
            static_cast<double>(grip_f) * u32_to_f32(overlap_speed);
    } else if (gap < read_f32(track_constant_006ea478)) {
        result =
            (static_cast<double>(u32_to_f32(near_gain)) *
                read_f32(model_prepare_numerator_006e9818) * gap -
            static_cast<double>(u32_to_f32(near_brake)) *
                read_f32(track_curve_brake_scale_006f519c) * rel_speed) +
            (static_cast<double>(range_f) - gap) * (static_cast<double>(grip_f) / range_f);
    } else if (rel_speed < zero) {
        result = read_f32(track_curve_negative_limit_006ea498);
        do_soften = false;
    } else {
        result = -((static_cast<double>(rel_speed) * rel_speed) / (static_cast<double>(gap) + gap));
        value_f = static_cast<float>(result);
        if (gap < range_f) {
            result += (static_cast<double>(range_f) - gap) * (static_cast<double>(grip_f) / range_f);
            value_f = static_cast<float>(result);
        }
        if (!(result > ceiling_f)) {
            store_value = false;
        } else {
            const double limit_threshold =
                static_cast<double>(ceiling_f) + read_f32(track_curve_limit_bias_006f5198);
            if (result > limit_threshold) {
                result = read_f32(track_curve_negative_limit_006ea498);
                do_soften = false;
            } else {
                result = (result - limit_threshold) * ceiling_f * read_f32(track_curve_limit_scale_006f5194);
            }
        }
    }

    if (do_soften) {
        if (store_value) {
            value_f = static_cast<float>(result);
        }
        if (result < read_f32(track_curve_power_limit_006f5190)) {
            const double base = read_f64(track_curve_power_exponent_006ed078);
            const double exponent =
                static_cast<double>(value_f) * read_f32(track_curve_overlap_scale_006f49b0) +
                read_f64(track_edge_constant_006e9838);
            result = crt_pow_double(base, exponent) * read_f32(track_curve_power_scale_006f518c) -
                read_f32(track_curve_power_bias_006f5188);
        }
    }

    const float model_speed = server_packet_field<float>(model, 0x1872);
    if (result + model_speed < zero) {
        result = -static_cast<double>(model_speed);
    }

    // ABI: void-declared helper returns live floating-point value in x87 ST(0).
    __asm fld qword ptr [result]
}
}
