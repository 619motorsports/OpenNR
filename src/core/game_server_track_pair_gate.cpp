#include "game_server_track_reactions.h"
#include "game_server_model_damage_adjust.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
extern const std::uint8_t track_finish_limit_006ef678[];

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline float read_f32(float value) { return value; }

inline double call_pair_wrap(std::uint32_t first_pos, std::uint32_t second_pos) {
    using WrapFn = double (__cdecl*)(std::uint32_t, std::uint32_t);
    return reinterpret_cast<WrapFn>(&track_pair_wrap_00516d3a)(first_pos, second_pos);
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
}

// NR2003.exe 0052A960, 457 bytes. The two real provider paths leave their product extended.
std::uint8_t __cdecl track_pair_gate_0052a960(void* input_model, void* input_other) {
    auto* model = static_cast<std::uint8_t*>(input_model);
    auto* other = static_cast<std::uint8_t*>(input_other);

    const double wrapped = call_pair_wrap(
        server_packet_field<std::uint32_t>(model, 0x186A),
        server_packet_field<std::uint32_t>(other, 0x186A));
    const auto enabled = server_packet_field<std::uint8_t>(model, 0x59B);
    const auto row = server_packet_field<std::uint32_t>(other, 0x186E);
    const double width_sum = static_cast<double>(server_packet_field<float>(model, 0x1AC2)) +
        server_packet_field<float>(other, 0x1AC2);
    float gap = static_cast<float>(
        (wrapped * width_sum) * read_f32(track_half_006ea44c) - read_f32(track_pair_three_006ea448));

    double limit_product;
    if (enabled) {
        auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
        auto* vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        using LimitQuery = double (__thiscall*)(void*, void*, std::uint32_t);
        using ScaleQuery = double (__thiscall*)(void*, void*);
        const float first_limit = static_cast<float>(
            server_packet_field<LimitQuery>(vtable, 0x20)(receiver, model, row));
        vtable = server_packet_field<std::uint8_t*>(receiver, 0);
        const double scale = server_packet_field<ScaleQuery>(vtable, 0x34)(receiver, model);
        limit_product = scale * static_cast<double>(first_limit);
    } else {
        const float first_limit = static_cast<float>(call_default_limit(model, row));
        const double scale = call_default_scale(model);
        limit_product = scale * static_cast<double>(first_limit);
    }

    const double three = read_f32(track_pair_three_006ea448);
    const double one = read_f32(track_one_006e97d8);
    double blend;
    if (gap < three) {
        blend = read_f32(track_zero_006ea454);
    } else {
        const double excess = static_cast<double>(gap) - three;
        const float model_speed = server_packet_field<float>(model, 0x1872);
        if (model_speed < read_f32(track_pair_gate_speed_006f516c)) {
            blend = excess * read_f32(track_pair_gate_scale_006f5168);
        } else {
            blend = excess * (static_cast<double>(read_f32(damage_selection_threshold_006ea470)) / model_speed);
        }
        if (blend > one) {
            blend = one;
        }
    }

    double rel_speed =
        (one - blend) * server_packet_field<float>(model, 0x1872) +
        blend * limit_product -
        server_packet_field<float>(other, 0x1872);

    if (rel_speed < read_f32(track_zero_006ea454)) {
        const float neg_cap = read_f32(track_pair_gate_negative_006f5180);
        if (rel_speed > neg_cap) {
            rel_speed = neg_cap;
        }
    } else {
        const float pos_floor = read_f32(track_pair_gate_positive_006f517c);
        if (rel_speed < pos_floor) {
            rel_speed = pos_floor;
        }
    }

    gap = static_cast<float>((static_cast<double>(read_f32(track_pair_gate_time_006f5178)) / rel_speed) * gap);
    if (!(gap > read_f32(track_zero_006ea454))) return 0;
    if (!(gap < read_f32(track_one_006e97d8))) return 0;

    const float difference = server_packet_field<float>(model, 0x1886) - server_packet_field<float>(other, 0x1886);
    const float absolute = std::fabs(difference);
    return (one - gap) * read_f32(track_finish_limit_006ef678) > absolute;
}
}
