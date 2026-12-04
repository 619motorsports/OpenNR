#include "game_server_track_notify_gates.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_half_006ea44c;
using nr::physics::surface_three_quarters_006ed6c8;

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

inline std::uint32_t f32_to_u32(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

inline double call_notify_limit(TrackNotifyModel* model) {
    using LimitFn = double (TrackNotifyModel::*)();
    return (model->*reinterpret_cast<LimitFn>(&TrackNotifyModel::limit_00401a00))();
}

inline double call_default_limit(void* model, std::uint32_t row) {
    using LimitFn = double (TrackPairDefault::*)(void*, std::uint32_t);
    auto* def = reinterpret_cast<TrackPairDefault*>(track_pair_default_00bd7954);
    return (def->*reinterpret_cast<LimitFn>(&TrackPairDefault::limit_00527560))(model, row);
}

inline double call_default_scale(void* model) {
    using ScaleFn = double (TrackPairDefault::*)(void*);
    auto* def = reinterpret_cast<TrackPairDefault*>(track_pair_default_00bd7954);
    return (def->*reinterpret_cast<ScaleFn>(&TrackPairDefault::scale_00527970))(model);
}

inline double call_position_wrap(float position) {
    using WrapFn = double (__cdecl*)(std::uint32_t);
    return reinterpret_cast<WrapFn>(&track_position_wrap_0051700a)(f32_to_u32(position));
}

inline double call_forward_wrap(std::uint32_t first_pos, std::uint32_t second_pos) {
    using WrapFn = double (__cdecl*)(std::uint32_t, std::uint32_t);
    return reinterpret_cast<WrapFn>(&track_pair_forward_wrap_00516daa)(first_pos, second_pos);
}
}

// NR2003.exe 00401A00, 73 bytes. The model remains captured across both mode queries.
__declspec(noinline) void __thiscall TrackNotifyModel::limit_00401a00() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    double result;
    if (nr::physics::race_mode_005099b0() == 7 && track_session_rules_00415210()->mode_00417fc0() != 7) {
        result = static_cast<double>(read_f32(
            reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + pace_speed_limit_offset)) *
            read_f32(track_pair_scale_006e9810);
    } else {
        const auto row_index = server_packet_field<std::uint32_t>(model, 0x186E);
        auto* rows_holder = *reinterpret_cast<std::uint8_t* volatile*>(track_notify_rows_00749378);
        auto* rows = server_packet_field<std::uint8_t*>(rows_holder, 0);
        result = server_packet_field<float>(rows, row_index * 28u + 0x18u);
    }
    // ABI: void-declared helper returns live floating-point value in x87 ST(0).
    __asm fld qword ptr [result]
}

// NR2003.exe 0052AB30, 87 bytes. The actual incoming word becomes the raw lateral value.
__declspec(noinline) std::uint32_t __cdecl track_model_notify_default_0052ab30(void* input) {
    auto* model = static_cast<std::uint8_t*>(input);
    const float abs_lat = std::fabs(server_packet_field<float>(model, 0x18A6));
    if (abs_lat > read_f32(track_neighbor_lateral_006f5184)) return 1;
    const double limit = call_notify_limit(reinterpret_cast<TrackNotifyModel*>(model));
    return (static_cast<double>(server_packet_field<float>(model, 0x1872)) / limit) <
        read_f32(surface_three_quarters_006ed6c8);
}

// NR2003.exe 0052AB90, 36 bytes.
std::uint8_t __cdecl track_model_notify_enabled_0052ab90(void* input) {
    auto* model = static_cast<std::uint8_t*>(input);
    if (server_packet_field<std::uint8_t>(model, 0x59B) != 0) {
        auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13A7);
        auto* vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        using Query = std::uint8_t (__thiscall*)(void*, void*);
        return server_packet_field<Query>(vtable, 0x28)(receiver, model);
    }
    return static_cast<std::uint8_t>(track_model_notify_default_0052ab30(model));
}

// NR2003.exe 0052A860, 207 bytes. The second actual incoming word becomes the rounded limit.
__declspec(noinline) std::uint8_t __cdecl track_pair_notify_gate_0052a860(void* input_first, void* input_second) {
    auto* first = static_cast<std::uint8_t*>(input_first);
    auto* second = static_cast<std::uint8_t*>(input_second);
    if (track_pair_notify_0052abc0(first, second)) return 1;

    float limit;
    double scale;
    if (server_packet_field<std::uint8_t>(first, 0x59B)) {
        using LimitQuery = double (__thiscall*)(void*, void*, std::uint32_t);
        using ScaleQuery = double (__thiscall*)(void*, void*);
        auto* receiver = server_packet_field<std::uint8_t*>(first, 0x13B3);
        auto* vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        limit = static_cast<float>(server_packet_field<LimitQuery>(vtable, 0x20)(
            receiver, first, server_packet_field<std::uint32_t>(second, 0x186E)));
        receiver = server_packet_field<std::uint8_t*>(first, 0x13B3);
        vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        scale = server_packet_field<ScaleQuery>(vtable, 0x34)(receiver, first);
    } else {
        limit = static_cast<float>(call_default_limit(first, server_packet_field<std::uint32_t>(second, 0x186E)));
        scale = call_default_scale(first);
    }

    const double scaled_limit = scale * limit;
    double margin = read_f32(track_notify_speed_limit_006f49d8);
    if (limit > scaled_limit) {
        margin = static_cast<double>(read_f32(track_notify_speed_limit_006f49d8)) -
            (static_cast<double>(limit) - scaled_limit) * read_f32(track_half_006ea44c);
        const float floor_val = read_f32(track_pair_two_006ea450);
        if (margin < floor_val) {
            margin = floor_val;
        }
    }
    const double threshold = margin + server_packet_field<float>(second, 0x1872);
    return scaled_limit > threshold;
}

// NR2003.exe 0052A6E0, 377 bytes. Both actual incoming words retain their native scratch aliases.
__declspec(noinline) std::uint8_t __cdecl track_pair_lateral_gate_0052a6e0(void* input_first, void* input_second) {
    auto* first = static_cast<std::uint8_t*>(input_first);
    auto* second = static_cast<std::uint8_t*>(input_second);

    const float pos1 = static_cast<float>(
        static_cast<double>(server_packet_field<float>(first, 0x1872)) *
            server_packet_field<float>(first, 0x1B8D) +
        server_packet_field<float>(second, 0x186A));
    const float sample1 = static_cast<float>(
        static_cast<double>(read_f32(track_cache_wrap_00bd79d0)) * call_position_wrap(pos1));
    const auto row1 = static_cast<std::int32_t>(std::lrint(sample1));

    const float pos2 = static_cast<float>(
        (static_cast<double>(server_packet_field<float>(first, 0x1B8D)) +
            read_f32(track_child_forward_scale_006f410c)) *
            server_packet_field<float>(first, 0x1872) +
        server_packet_field<float>(second, 0x186A));
    const float sample2 = static_cast<float>(
        static_cast<double>(read_f32(track_cache_wrap_00bd79d0)) * call_position_wrap(pos2));
    const auto row2 = static_cast<std::int32_t>(std::lrint(sample2));

    float first_limit;
    double second_limit;
    if (server_packet_field<std::uint8_t>(first, 0x59B)) {
        using LimitQuery = double (__thiscall*)(void*, void*, std::uint32_t);
        using ScaleQuery = double (__thiscall*)(void*, void*);
        auto* receiver = server_packet_field<std::uint8_t*>(first, 0x13B3);
        auto* vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        const float scale = static_cast<float>(server_packet_field<ScaleQuery>(vtable, 0x34)(receiver, first));
        receiver = server_packet_field<std::uint8_t*>(first, 0x13B3);
        vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        first_limit = static_cast<float>(
            server_packet_field<LimitQuery>(vtable, 0x20)(receiver, first, static_cast<std::uint32_t>(row1)) * scale);
        receiver = server_packet_field<std::uint8_t*>(first, 0x13B3);
        vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        second_limit = server_packet_field<LimitQuery>(vtable, 0x20)(
            receiver, first, static_cast<std::uint32_t>(row2)) * scale;
    } else {
        const float scale = static_cast<float>(call_default_scale(first));
        first_limit = static_cast<float>(call_default_limit(first, static_cast<std::uint32_t>(row1)) * scale);
        second_limit = call_default_limit(first, static_cast<std::uint32_t>(row2)) * scale;
    }

    const float min_limit = (first_limit < second_limit) ? first_limit : static_cast<float>(second_limit);
    const float second_speed = server_packet_field<float>(second, 0x1872);
    if (!(second_speed < min_limit)) return 0;

    const double forward = call_forward_wrap(
        server_packet_field<std::uint32_t>(first, 0x186A),
        server_packet_field<std::uint32_t>(second, 0x186A));
    const double time_to_close = forward / (static_cast<double>(min_limit) - second_speed);
    if (!(time_to_close < read_f32(track_notify_time_006f5174))) return 0;

    return (static_cast<double>(second_speed) + read_f32(track_notify_speed_bias_006f49e4)) < min_limit;
}
}
