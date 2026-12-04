#include "game_server_track_response.h"
#include "game_server_track_step.h"
#include "crt_curve_math.h"
#include "../network/discovery_configuration.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using network::discovery_minimum_interval_006e9804;
extern const std::uint8_t track_child_forward_scale_006f410c[];
extern const std::uint8_t controller_step_constant_006e9830[];

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline float read_f32(float value) { return value; }

inline double read_f64(const void* ptr) {
    double value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline double read_f64(double value) { return value; }

inline std::uint32_t f32_to_u32(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

inline double call_position_wrap(float position) {
    using WrapFn = double (__cdecl*)(std::uint32_t);
    return reinterpret_cast<WrapFn>(&track_position_wrap_0051700a)(f32_to_u32(position));
}
}

// NR2003.exe 00533830, 1636 bytes. The incoming word and ten contiguous scratch words retain their native aliases.
void __cdecl prepare_track_response_00533830(void* input) {
    auto* model = static_cast<std::uint8_t*>(input);

    const float lookahead = static_cast<float>(
        static_cast<double>(server_packet_field<float>(model, 0x1872)) *
            read_f32(track_child_forward_scale_006f410c) +
        server_packet_field<float>(model, 0x186A));
    const float scaled_row = static_cast<float>(
        static_cast<double>(read_f32(track_response_row_scale_00bdaf68)) * call_position_wrap(lookahead));
    const std::int32_t row = static_cast<std::int32_t>(std::lrint(scaled_row));

    using BoundsFn = void (__thiscall*)(void*, void*, std::int32_t, float*, float*);
    using ScaleFn = double (__thiscall*)(void*, void*, std::int32_t);
    using QueryObjFn = std::uint8_t* (__thiscall*)(void*, void*);
    using SpeedTripletFn = void (__thiscall*)(void*, void*, std::uint32_t, float*, float*, float*);
    using BlendFn = double (__thiscall*)(void*, void*);
    using TargetLatFn = double (__thiscall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    using LatRateFn = double (__thiscall*)(void*, void*, std::int32_t);

    float first_bound;
    float second_bound;
    auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    auto* vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    server_packet_field<BoundsFn>(vtable, 0x48)(receiver, model, row, &first_bound, &second_bound);

    receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    const float width_scale = static_cast<float>(
        server_packet_field<ScaleFn>(vtable, 0x40)(receiver, model, row));

    *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64) = -80;
    *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214) = 79;

    receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    auto* track_obj = server_packet_field<QueryObjFn>(vtable, 0x4C)(receiver, model);
    auto* rows = server_packet_field<std::uint8_t*>(track_obj, 0x0C);
    const auto cur_row = server_packet_field<std::uint32_t>(model, 0x186E);
    const float center_offset = static_cast<float>(
        static_cast<double>(server_packet_field<float>(model, 0x1886)) -
        server_packet_field<float>(rows, cur_row * 28u + 0x14u));

    const std::int32_t center = track_response_index_005337e0(f32_to_u32(center_offset));
    std::int32_t lower = track_response_index_005337e0(
        f32_to_u32(static_cast<float>(static_cast<double>(width_scale) * second_bound)));
    *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64) = (lower >= center) ? center : lower;

    std::int32_t upper = track_response_index_005337e0(
        f32_to_u32(static_cast<float>(static_cast<double>(width_scale) * first_bound)));
    *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214) = (upper <= center) ? center : upper;

    const double raw_dist =
        static_cast<double>(read_f32(track_response_time_006f525c)) * server_packet_field<float>(model, 0x1872);
    float dist = static_cast<float>(raw_dist);
    const float min_dist = read_f32(track_response_minimum_006f5244);
    if (raw_dist < min_dist) dist = min_dist;

    const float wrapped_pos = static_cast<float>(call_position_wrap(
        static_cast<float>(static_cast<double>(dist) + server_packet_field<float>(model, 0x186A))));

    float speed_first;
    float speed_second;
    float speed_third;
    receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    server_packet_field<SpeedTripletFn>(vtable, 0x14)(
        receiver, model, f32_to_u32(wrapped_pos), &speed_first, &speed_second, &speed_third);

    const float one = read_f32(track_one_006e97d8);
    const float zero = read_f32(track_zero_006ea454);
    const double inv_time = static_cast<double>(one) / read_f32(track_response_time_006f525c);
    const float model_speed = server_packet_field<float>(model, 0x1872);
    const float min_interval = read_f32(discovery_minimum_interval_006e9804);

    float pos_step = static_cast<float>(
        (static_cast<double>(dist) / speed_first - model_speed) * inv_time * min_interval);
    const float mid_sample = static_cast<float>(
        (static_cast<double>(dist) / speed_second - model_speed) * inv_time * min_interval);
    const double neg_step_ext =
        (static_cast<double>(dist) / speed_third - model_speed) * inv_time * min_interval;
    float neg_step = static_cast<float>(neg_step_ext);

    const float speed_limit = static_cast<float>(
        static_cast<double>(mid_sample) - read_f32(track_curve_limit_bias_006f5198));
    *reinterpret_cast<volatile float*>(track_response_speed_limit_00bdb224) = speed_limit;
    if (pos_step > speed_limit) pos_step = speed_limit;
    if (neg_step_ext > speed_limit) neg_step = speed_limit;

    receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    const double blend_raw = server_packet_field<BlendFn>(vtable, 0x34)(receiver, model);
    const double blend_ext = blend_raw + blend_raw;
    float blend = static_cast<float>(blend_ext);
    if (blend_ext > one) {
        blend = 1.0f;
    } else if (blend < zero) {
        blend = 0.0f;
    }

    receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    track_obj = server_packet_field<QueryObjFn>(vtable, 0x4C)(receiver, model);
    const float pos_scaled = static_cast<float>(
        static_cast<double>(server_packet_field<float>(model, 0x186A)) *
        read_f32(track_response_row_scale_00bdaf68));
    const std::int32_t pos_row = static_cast<std::int32_t>(std::lrint(pos_scaled));
    auto* table18 = server_packet_field<std::uint8_t*>(track_obj, 0x18);
    const double draft_term =
        static_cast<double>(read_f32(
            reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + ai_drafting_distance_offset)) *
        read_f32(track_pair_three_006ea448) * (static_cast<double>(one) - blend);
    server_packet_field<float>(model, 0x1BE6) = static_cast<float>(
        static_cast<double>(server_packet_field<float>(table18, (static_cast<std::uint32_t>(pos_row) << 6) + 0x2Cu)) *
            blend +
        draft_term);

    std::int32_t lower_bound = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
    const float neg_delta = static_cast<float>((static_cast<double>(neg_step) - mid_sample) / (-lower_bound));
    const float pos_delta = static_cast<float>(
        (static_cast<double>(pos_step) - mid_sample) /
        *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214));

    const float limit_a = server_packet_field<float>(model, 0x1962);
    const float limit_b = server_packet_field<float>(model, 0x1B79);
    const double sample_cap = (limit_b < limit_a) ? limit_b : limit_a;

    double cur_val = mid_sample;
    std::int32_t cursor = 0;
    if (lower_bound <= 0) {
        do {
            auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
            samples[cursor] = static_cast<float>((cur_val < sample_cap) ? cur_val : sample_cap);
            --cursor;
            lower_bound = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
            cur_val += neg_delta;
        } while (cursor >= lower_bound);
    }

    upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
    cursor = 1;
    cur_val = static_cast<double>(mid_sample) + pos_delta;
    if (upper >= 1) {
        do {
            auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
            samples[cursor] = static_cast<float>((cur_val < sample_cap) ? cur_val : sample_cap);
            ++cursor;
            upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
            cur_val += pos_delta;
        } while (cursor <= upper);
    }

    std::int32_t response_offset = 0;
    if (!track_model_alternate_00535410(model)) {
        receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
        vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        const float target_lat = static_cast<float>(server_packet_field<TargetLatFn>(vtable, 0x18)(
            receiver, model,
            server_packet_field<std::uint32_t>(model, 0x186E),
            server_packet_field<std::uint32_t>(model, 0x1B95),
            server_packet_field<std::uint32_t>(model, 0x1B99)));

        receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
        vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        track_obj = server_packet_field<QueryObjFn>(vtable, 0x4C)(receiver, model);
        rows = server_packet_field<std::uint8_t*>(track_obj, 0x0C);
        const auto lat_row = server_packet_field<std::uint32_t>(model, 0x186E);
        const double base_lat = server_packet_field<float>(rows, lat_row * 28u + 0x14u);
        const double mid_lat = (static_cast<double>(target_lat) + base_lat) * read_f32(track_half_006ea44c);
        const float offset_f = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(model, 0x1886)) - mid_lat) *
                read_f32(controller_step_constant_006efb28) +
            mid_lat - base_lat);
        response_offset = track_response_index_005337e0(f32_to_u32(offset_f));
    }

    const float inv_width = static_cast<float>(
        static_cast<double>(read_f32(model_prepare_numerator_006e9818)) /
        ((static_cast<double>(server_packet_field<float>(model, 0x1972)) +
            read_f32(track_response_power_bias_006f52d8)) *
            read_f32(track_response_index_scale_006f5258)));

    receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    track_obj = server_packet_field<QueryObjFn>(vtable, 0x4C)(receiver, model);
    rows = server_packet_field<std::uint8_t*>(track_obj, 0x0C);
    const float speed = server_packet_field<float>(model, 0x1872);
    const float centrip = static_cast<float>(
        static_cast<double>(server_packet_field<float>(rows, static_cast<std::uint32_t>(row) * 28u + 0x10u)) *
        speed * speed);

    receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    track_obj = server_packet_field<QueryObjFn>(vtable, 0x4C)(receiver, model);
    auto* track_vtable = server_packet_field<std::uint8_t*>(track_obj, 0);
    const float lat_rate = static_cast<float>(
        static_cast<double>(server_packet_field<float>(model, 0x188A)) -
        server_packet_field<LatRateFn>(track_vtable, 0x1C)(track_obj, model, row));

    const double pow_base = read_f64(controller_step_constant_006e9830);
    const double exp_first = static_cast<double>(lat_rate) * read_f32(track_response_power_first_006f52d4);
    const double exp_second = static_cast<double>(lat_rate) * read_f32(track_response_power_second_006f52d0);
    const float pow_scale = read_f32(track_response_power_scale_006ea620);

    double slope_term;
    if (centrip > zero) {
        *reinterpret_cast<volatile float*>(track_response_positive_00bdb208) =
            static_cast<float>(crt_pow_double(pow_base, exp_first) * inv_width * pow_scale);
        *reinterpret_cast<volatile float*>(track_response_negative_00bdb20c) = static_cast<float>(
            (crt_pow_double(pow_base, exp_second) * inv_width * pow_scale) /
            (static_cast<double>(centrip) * read_f32(track_response_limit_scale_006f49ac) + one));
        slope_term = static_cast<double>(centrip) * read_f32(track_response_positive_scale_006f52cc);
    } else {
        *reinterpret_cast<volatile float*>(track_response_positive_00bdb208) = static_cast<float>(
            (crt_pow_double(pow_base, exp_first) * inv_width * pow_scale) /
            (static_cast<double>(one) - static_cast<double>(centrip) * read_f32(track_response_limit_scale_006f49ac)));
        *reinterpret_cast<volatile float*>(track_response_negative_00bdb20c) =
            static_cast<float>(crt_pow_double(pow_base, exp_second) * inv_width * pow_scale);
        slope_term = static_cast<double>(centrip) * read_f32(track_response_negative_scale_006f52c8);
    }

    const float step_slope = static_cast<float>(
        (slope_term - read_f32(track_response_step_bias_006f52c4)) * inv_width);
    double acc = step_slope;

    if (response_offset < 0) {
        cursor = response_offset - 1;
        lower = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
        if (cursor >= lower) {
            do {
                auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                samples[cursor] = static_cast<float>(acc + samples[cursor]);
                --cursor;
                lower = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
                acc += step_slope;
            } while (cursor >= lower);
        }
        cursor = response_offset + 1;
        acc = step_slope;
        if (cursor <= 0) {
            do {
                auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                samples[cursor] = static_cast<float>(acc + samples[cursor]);
                ++cursor;
                acc += step_slope;
            } while (cursor <= 0);
        }
        if (cursor <= *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214)) {
            do {
                auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                samples[cursor] = static_cast<float>(acc + samples[cursor]);
                ++cursor;
                upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
                acc += step_slope;
            } while (cursor <= upper);
        }
    } else {
        cursor = response_offset + 1;
        upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
        if (cursor <= upper) {
            do {
                auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                samples[cursor] = static_cast<float>(acc + samples[cursor]);
                ++cursor;
                upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
                acc += step_slope;
            } while (cursor <= upper);
        }
        cursor = response_offset - 1;
        acc = step_slope;
        if (cursor >= 0) {
            do {
                auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                samples[cursor] = static_cast<float>(acc + samples[cursor]);
                --cursor;
                acc += step_slope;
            } while (cursor >= 0);
        }
        if (cursor >= *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64)) {
            do {
                auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                samples[cursor] = static_cast<float>(acc + samples[cursor]);
                --cursor;
                lower = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
                acc += step_slope;
            } while (cursor >= lower);
        }
    }

    cursor = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
    upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
    const float cell_limit = read_f32(track_response_cell_limit_006f5254);
    if (cursor <= upper) {
        do {
            auto* marks = *reinterpret_cast<std::uint8_t** volatile*>(track_response_marks_0074bf50);
            marks[cursor] = nullptr;
            auto* limits = *reinterpret_cast<float* volatile*>(track_response_limits_0074bf54);
            limits[cursor] = cell_limit;
            ++cursor;
        } while (cursor <= *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214));
    }
}
}
