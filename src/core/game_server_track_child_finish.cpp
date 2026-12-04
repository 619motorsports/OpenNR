#include "game_server_track_reactions.h"
#include "game_server_model_prepare.h"
#include "crt_curve_math.h"
#include "../menus/sound_bank_pcm.h"
#include "../network/discovery_configuration.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::track_field_three_006ea62c;
using nr::physics::track_constant_006ea478;
extern const std::uint8_t controller_step_constant_006ea504[];
using network::discovery_minimum_interval_006e9804;
using menus::audio_direction_power_006f1624;
extern const std::uint8_t track_child_wrap_scale_006f5270[];
extern const std::uint8_t track_child_forward_scale_006f410c[];
extern const std::uint8_t track_child_backward_scale_006f4168[];
extern const std::uint8_t track_child_speed_bias_006ea628[];
extern const std::uint8_t controller_step_constant_006e9830[];
extern const std::uint8_t track_child_power_scale_006f5268[];
extern const std::uint8_t track_child_blend_limit_006ea488[];
extern const std::uint8_t track_child_blend_bias_006f5264[];
extern const std::uint8_t track_child_blend_scale_006f5260[];

namespace {
float coeff_float(std::uint32_t offset) {
    return *reinterpret_cast<const float*>(reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + offset);
}

std::uint32_t float_to_bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}
} // namespace

// NR2003.exe 00530110, 2880 bytes.
void __thiscall SessionTrackFinishChild::finish_00530110(void* input_model) {
    auto* child = reinterpret_cast<std::uint8_t*>(this);
    const auto kind = server_packet_field<std::uint32_t>(child, 0x10);
    server_packet_field<std::uint32_t>(child, 0x4D) = 0;
    server_packet_field<std::uint32_t>(child, 0x49) = 0;
    if (kind == 0) return;

    auto* other = server_packet_field<std::uint8_t*>(child, 0x1C);
    if (server_packet_field<std::uint32_t>(other, 4) == 0) {
        const auto flags = server_packet_field<std::uint8_t>(child, 0x48);
        for (std::uint32_t off = 0; off <= 0x24u; off += 4u)
            server_packet_field<std::uint32_t>(child, off) = 0;
        server_packet_field<std::uint8_t>(child, 0x48) = flags & 0xEFu;
        return;
    }

    auto* model = static_cast<std::uint8_t*>(input_model);

    using QueryTableFn = std::uint32_t (__thiscall*)(void*, void*);
    using CapacityFn = double (__thiscall*)(void*, void*, std::uint32_t);
    using RatesFn = void (__thiscall*)(void*, void*, std::uint32_t, float*, float*);
    using PairWrapFn = double (__cdecl*)(float, float);
    using PairResponseFn = double (__cdecl*)(void*, void*, std::uint32_t);
    using AiFlagFn = std::uint32_t (__thiscall*)(void*);
    using PitSpeedFn = double (__thiscall*)(void*);

    auto* const pair_wrap = reinterpret_cast<PairWrapFn>(&track_pair_wrap_00516d3a);
    auto* const pair_forward_wrap = reinterpret_cast<PairWrapFn>(&track_pair_forward_wrap_00516daa);
    auto* const pair_mode_limit = reinterpret_cast<PairResponseFn>(&track_pair_mode_limit_0052b290);
    auto* const pair_response = reinterpret_cast<PairResponseFn>(&track_pair_response_0052ac80);
    auto* const pair_limit = reinterpret_cast<PairResponseFn>(&track_pair_limit_0052b120);
    auto* const pair_scaled_response = reinterpret_cast<PairResponseFn>(&track_pair_scaled_response_0052b3d0);
    PitSpeedFn pit_speed_fn = nullptr;
    {
        auto pmf = &TrackPitSelection::speed_004fff80;
        std::memcpy(&pit_speed_fn, &pmf, sizeof(pit_speed_fn));
    }

    auto query_table_id = [&](std::uint8_t* m) -> std::uint32_t {
        auto* receiver = server_packet_field<std::uint8_t*>(m, 0x13B3);
        auto* vt = server_packet_field<std::uint8_t*>(receiver, 0);
        return server_packet_field<QueryTableFn>(vt, 0x4C)(receiver, m);
    };

    auto store_first = [&](double val) {
        server_packet_field<float>(child, 0x49) = static_cast<float>(val);
        const float cur = server_packet_field<float>(model, 0x1BAD);
        server_packet_field<float>(model, 0x1BAD) = (static_cast<double>(cur) > val) ? cur : static_cast<float>(val);
    };

    auto store_second = [&](double val) {
        server_packet_field<float>(child, 0x4D) = static_cast<float>(val);
        const float cur = server_packet_field<float>(model, 0x1BB1);
        server_packet_field<float>(model, 0x1BB1) = (static_cast<double>(cur) > val) ? cur : static_cast<float>(val);
    };

    auto minimum_both = [&](double val) {
        if (val < static_cast<double>(server_packet_field<float>(model, 0x1B75)))
            server_packet_field<float>(model, 0x1B75) = static_cast<float>(val);
        if (val < static_cast<double>(server_packet_field<float>(model, 0x1B79)))
            server_packet_field<float>(model, 0x1B79) = static_cast<float>(val);
    };

    auto minimum_first = [&](double val) {
        if (val < static_cast<double>(server_packet_field<float>(model, 0x1B75)))
            server_packet_field<float>(model, 0x1B75) = static_cast<float>(val);
    };

    auto reset_child_fields = [&]() {
        const auto flags = server_packet_field<std::uint8_t>(child, 0x48);
        for (std::uint32_t off = 0; off <= 0x24u; off += 4u)
            server_packet_field<std::uint32_t>(child, off) = 0;
        server_packet_field<std::uint8_t>(child, 0x48) = flags & 0xEFu;
    };

    auto mode = server_packet_field<std::uint32_t>(child, 0x14);
    float step = static_cast<float>(
        static_cast<double>(coeff_float(ai_dlat_pad_offset)) *
        static_cast<double>(server_packet_field<float>(model, 0x1BEE)));
    if (kind == 6) {
        if ((server_packet_field<std::uint32_t>(other, 0x139F) & 0x200u) == 0 ||
            (server_packet_field<std::uint32_t>(model, 0x139F) & 0x200u) != 0)
            step = 2.5f; // 0x40200000
        mode = server_packet_field<std::uint32_t>(child, 0x18);
    }

    switch (mode) {
    case 0:
    case 1:
        if (kind != 6 && kind != 4) break;
        if ((server_packet_field<std::uint32_t>(other, 0x139F) & 0x200u) == 0 ||
            (server_packet_field<std::uint32_t>(model, 0x139F) & 0x200u) != 0) break;
        if (reinterpret_cast<TrackPitSelection*>(server_packet_field<void*>(other, 0x21E8))->flag_004fffa0()) {
            double val = static_cast<double>(step) + static_cast<double>(server_packet_field<float>(child, 4));
            if (val < static_cast<double>(track_zero_006ea454))
                val = static_cast<double>(track_zero_006ea454);
            store_second(val);
        } else {
            double val = static_cast<double>(server_packet_field<float>(child, 0)) - static_cast<double>(step);
            if (val > static_cast<double>(track_zero_006ea454))
                val = static_cast<double>(track_zero_006ea454);
            store_first(-val);
        }
        break;
    case 2: {
        if (query_table_id(model) != server_packet_field<std::uint32_t>(other, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(model);
        store_first(static_cast<double>(server_packet_field<float>(other, 0x1BD2)));
        other = server_packet_field<std::uint8_t*>(child, 0x1C);
        if (query_table_id(model) != server_packet_field<std::uint32_t>(other, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(model);
        store_second(static_cast<double>(server_packet_field<float>(other, 0x1BD6)));
        break;
    }
    case 3: {
        const float sample = static_cast<float>(
            static_cast<double>(step) * 2.0 + static_cast<double>(server_packet_field<float>(other, 0x18F2)));
        if (query_table_id(model) != server_packet_field<std::uint32_t>(other, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(model);
        store_first(static_cast<double>(server_packet_field<float>(other, 0x1BD2)) + static_cast<double>(sample));
        break;
    }
    case 4: {
        const float sample = static_cast<float>(
            static_cast<double>(step) * 2.0 + static_cast<double>(server_packet_field<float>(other, 0x18F2)));
        if (query_table_id(model) != server_packet_field<std::uint32_t>(other, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(model);
        store_second(static_cast<double>(server_packet_field<float>(other, 0x1BD6)) + static_cast<double>(sample));
        break;
    }
    case 5:
    case 7:
    case 6:
    case 8: {
        const bool forward = (mode == 5 || mode == 7);
        float sample = static_cast<float>(
            (static_cast<double>(server_packet_field<float>(child, 0x38)) + static_cast<double>(track_one_006e97d8)) *
            static_cast<double>(server_packet_field<float>(other, 0x18F2)) *
            static_cast<double>(track_half_006ea44c));

        auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
        auto* vt = server_packet_field<std::uint8_t*>(receiver, 0);
        const float capacity = static_cast<float>(
            server_packet_field<CapacityFn>(vt, 0x40)(receiver, model, server_packet_field<std::uint32_t>(other, 0x186E)));

        float damp = static_cast<float>(
            static_cast<double>(server_packet_field<float>(model, 0x16F6)) * static_cast<double>(track_half_006ea44c));

        auto* proj_other = server_packet_field<std::uint8_t*>(child, 0x1C);
        const float wrap_scale = *reinterpret_cast<const float*>(track_child_wrap_scale_006f5270);
        const float step_const_min = *reinterpret_cast<const float*>(controller_step_constant_006ea504);
        double wrap_factor =
            pair_wrap(server_packet_field<float>(model, 0x186A), server_packet_field<float>(proj_other, 0x186A)) *
                static_cast<double>(wrap_scale) +
            static_cast<double>(track_half_006ea44c);
        if (wrap_factor > static_cast<double>(track_one_006e97d8))
            wrap_factor = static_cast<double>(track_one_006e97d8);
        else if (wrap_factor < static_cast<double>(step_const_min))
            wrap_factor = static_cast<double>(step_const_min);

        const float history_scale = *reinterpret_cast<const float*>(model_prepare_history_scale_006ed070);
        proj_other = server_packet_field<std::uint8_t*>(child, 0x1C);
        sample = static_cast<float>(
            (static_cast<double>(history_scale) - static_cast<double>(damp) * static_cast<double>(track_half_006ea44c)) *
                wrap_factor * static_cast<double>(step) * static_cast<double>(history_scale) +
            static_cast<double>(sample));

        const float model_lat_vel = server_packet_field<float>(model, 0x188A);
        const float other_lat_vel = server_packet_field<float>(proj_other, 0x188A);
        if (forward ? (model_lat_vel > other_lat_vel) : (model_lat_vel < other_lat_vel)) {
            const double lat_diff = forward
                ? (static_cast<double>(server_packet_field<float>(proj_other, 0x1886)) -
                   static_cast<double>(server_packet_field<float>(model, 0x1886)))
                : (static_cast<double>(server_packet_field<float>(model, 0x1886)) -
                   static_cast<double>(server_packet_field<float>(proj_other, 0x1886)));
            double gap = lat_diff -
                         (static_cast<double>(server_packet_field<float>(proj_other, 0x18F2)) +
                          static_cast<double>(server_packet_field<float>(model, 0x18F2))) *
                             static_cast<double>(track_half_006ea44c);
            if (gap < static_cast<double>(track_one_006e97d8))
                gap = static_cast<double>(track_one_006e97d8);

            const float min_interval = discovery_minimum_interval_006e9804;
            const float speed_bias = *reinterpret_cast<const float*>(track_child_speed_bias_006ea628);
            const float dir_scale = *reinterpret_cast<const float*>(
                forward ? track_child_forward_scale_006f410c : track_child_backward_scale_006f4168);

            double closing = (static_cast<double>(track_one_006e97d8) / std::sqrt(gap)) *
                             (static_cast<double>(speed_bias) - static_cast<double>(damp) * static_cast<double>(min_interval)) *
                             (static_cast<double>(model_lat_vel) - static_cast<double>(other_lat_vel)) *
                             wrap_factor * static_cast<double>(dir_scale);
            const float max_closing = static_cast<float>(
                static_cast<double>(*reinterpret_cast<const float*>(&track_field_three_006ea62c)) - static_cast<double>(damp));
            if (closing > static_cast<double>(max_closing))
                closing = static_cast<double>(max_closing);
            sample = static_cast<float>(closing + static_cast<double>(sample));
        }

        float first_rate = 0.0f;
        float second_rate = 0.0f;
        receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
        vt = server_packet_field<std::uint8_t*>(receiver, 0);
        server_packet_field<RatesFn>(vt, 0x48)(
            receiver, model, server_packet_field<std::uint32_t>(proj_other, 0x186E), &first_rate, &second_rate);

        const double pow_base = *reinterpret_cast<const double*>(controller_step_constant_006e9830);
        const double pow_scale = *reinterpret_cast<const double*>(track_child_power_scale_006f5268);
        if (forward) {
            const double exp_arg = -static_cast<double>(first_rate) * static_cast<double>(capacity) *
                                   static_cast<double>(sample) * pow_scale;
            const double denom = std::pow(pow_base, exp_arg) * static_cast<double>(first_rate) -
                                 static_cast<double>(second_rate);
            sample = static_cast<float>(static_cast<double>(sample) / denom);
        } else {
            const double exp_arg = static_cast<double>(second_rate) * static_cast<double>(capacity) *
                                   static_cast<double>(sample) * pow_scale;
            const double denom = static_cast<double>(first_rate) -
                                 std::pow(pow_base, exp_arg) * static_cast<double>(second_rate);
            sample = static_cast<float>(static_cast<double>(sample) / denom);
        }

        other = server_packet_field<std::uint8_t*>(child, 0x1C);
        if (query_table_id(model) != server_packet_field<std::uint32_t>(other, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(other)->refresh_primary_0052bf80(model);

        if (forward) {
            server_packet_field<float>(child, 0x49) =
                server_packet_field<float>(other, 0x1BD2) + sample;
        } else {
            server_packet_field<float>(child, 0x4D) =
                server_packet_field<float>(other, 0x1BD6) + sample;
        }

        other = server_packet_field<std::uint8_t*>(child, 0x1C);
        if (query_table_id(model) != server_packet_field<std::uint32_t>(other, 0x1BDA))
            reinterpret_cast<SessionTrackModel*>(other)->refresh_secondary_0052c010(model);

        const double alt = forward
            ? (static_cast<double>(capacity) - static_cast<double>(server_packet_field<float>(other, 0x1BE2)) + static_cast<double>(sample))
            : (static_cast<double>(capacity) - static_cast<double>(server_packet_field<float>(other, 0x1BDE)) + static_cast<double>(sample));
        const float cur_child_val = forward
            ? server_packet_field<float>(child, 0x49)
            : server_packet_field<float>(child, 0x4D);
        double chosen = (static_cast<double>(cur_child_val) < alt) ? static_cast<double>(cur_child_val) : alt;
        if (forward)
            server_packet_field<float>(child, 0x49) = static_cast<float>(chosen);
        else
            server_packet_field<float>(child, 0x4D) = static_cast<float>(chosen);
        if (!(chosen > static_cast<double>(track_zero_006ea454)))
            chosen = static_cast<double>(track_zero_006ea454);

        if (forward) store_first(chosen);
        else store_second(chosen);
        break;
    }
    case 9: {
        float sample = server_packet_field<float>(child, 0) - step;
        if (sample > track_zero_006ea454) {
            sample = 0.0f;
        } else {
            const float blend_limit = *reinterpret_cast<const float*>(track_child_blend_limit_006ea488);
            if (server_packet_field<float>(child, 0x20) > blend_limit) {
                const float blend_bias = *reinterpret_cast<const float*>(track_child_blend_bias_006f5264);
                const float blend_scale = *reinterpret_cast<const float*>(track_child_blend_scale_006f5260);
                sample = static_cast<float>(
                    (static_cast<double>(blend_bias) - static_cast<double>(server_packet_field<float>(child, 0x20))) *
                    static_cast<double>(sample) * static_cast<double>(blend_scale));
                if (sample > track_zero_006ea454) sample = 0.0f;
            }
            float first_rate = 0.0f;
            float second_rate = 0.0f;
            auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
            auto* vt = server_packet_field<std::uint8_t*>(receiver, 0);
            server_packet_field<RatesFn>(vt, 0x48)(
                receiver, model, server_packet_field<std::uint32_t>(child, 0x28), &first_rate, &second_rate);
            sample = static_cast<float>(static_cast<double>(sample) / static_cast<double>(second_rate));

            auto* cur_other = server_packet_field<std::uint8_t*>(child, 0x1C);
            receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
            vt = server_packet_field<std::uint8_t*>(receiver, 0);
            const double cap = server_packet_field<CapacityFn>(vt, 0x40)(
                receiver, model, server_packet_field<std::uint32_t>(cur_other, 0x186E));
            if (static_cast<double>(sample) > cap)
                sample = static_cast<float>(cap);
        }
        server_packet_field<float>(child, 0x49) = sample;
        const float cur = server_packet_field<float>(model, 0x1BAD);
        server_packet_field<float>(model, 0x1BAD) = (cur > sample) ? cur : sample;
        break;
    }
    case 10: {
        float sample = step + server_packet_field<float>(child, 4);
        if (sample < track_zero_006ea454) {
            sample = 0.0f;
        } else {
            const float blend_limit = *reinterpret_cast<const float*>(track_child_blend_limit_006ea488);
            if (server_packet_field<float>(child, 0x20) > blend_limit) {
                const float blend_bias = *reinterpret_cast<const float*>(track_child_blend_bias_006f5264);
                const float blend_scale = *reinterpret_cast<const float*>(track_child_blend_scale_006f5260);
                sample = static_cast<float>(
                    (static_cast<double>(blend_bias) - static_cast<double>(server_packet_field<float>(child, 0x20))) *
                    static_cast<double>(sample) * static_cast<double>(blend_scale));
                if (sample < track_zero_006ea454) sample = 0.0f;
            }
            float first_rate = 0.0f;
            float second_rate = 0.0f;
            auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
            auto* vt = server_packet_field<std::uint8_t*>(receiver, 0);
            server_packet_field<RatesFn>(vt, 0x48)(
                receiver, model, server_packet_field<std::uint32_t>(child, 0x2C), &first_rate, &second_rate);
            sample = static_cast<float>(static_cast<double>(sample) / static_cast<double>(first_rate));

            auto* cur_other = server_packet_field<std::uint8_t*>(child, 0x1C);
            receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
            vt = server_packet_field<std::uint8_t*>(receiver, 0);
            const double cap = server_packet_field<CapacityFn>(vt, 0x40)(
                receiver, model, server_packet_field<std::uint32_t>(cur_other, 0x186E));
            if (static_cast<double>(sample) > cap)
                sample = static_cast<float>(cap);
        }
        server_packet_field<float>(child, 0x4D) = sample;
        const float cur = server_packet_field<float>(model, 0x1BB1);
        server_packet_field<float>(model, 0x1BB1) = (cur > sample) ? cur : sample;
        break;
    }
    }

    const float pair_three = *reinterpret_cast<const float*>(track_pair_three_006ea448);
    const float pair_scale = *reinterpret_cast<const float*>(track_pair_scale_006e9810);

    switch (server_packet_field<std::uint32_t>(child, 0x10)) {
    case 1:
    case 2: {
        if ((server_packet_field<std::uint8_t>(child, 0x48) & 0x10u) == 0) return;
        const float dist = coeff_float(ai_pacing_distance_offset) * pair_three;
        minimum_first(pair_mode_limit(model, server_packet_field<void*>(child, 0x1C), float_to_bits(dist)));
        return;
    }
    case 3: {
        mode = server_packet_field<std::uint32_t>(child, 0x14);
        if (mode != 0 && mode != 1 && mode != 2) return;
        const float dist = coeff_float(ai_drafting_distance_offset) * pair_three;
        minimum_both(pair_response(model, server_packet_field<void*>(child, 0x1C), float_to_bits(dist)));
        return;
    }
    case 4:
    case 6: {
        if ((server_packet_field<std::uint8_t>(child, 0x48) & 0x10u) == 0) {
            mode = server_packet_field<std::uint32_t>(child, 0x14);
            if (mode != 0 && mode != 1 && mode != 2 &&
                !track_pair_gate_0052a960(model, server_packet_field<void*>(child, 0x1C))) return;
        }
        mode = server_packet_field<std::uint32_t>(child, 0x14);
        float sample = server_packet_field<float>(model, 0x1BE6);
        if (mode == 1) {
            const double inv = static_cast<double>(track_one_006e97d8) - static_cast<double>(server_packet_field<float>(child, 0x51));
            sample = static_cast<float>((static_cast<double>(track_one_006e97d8) - inv * inv) * static_cast<double>(sample));
        }
        minimum_first(pair_mode_limit(model, server_packet_field<void*>(child, 0x1C), float_to_bits(sample)));
        return;
    }
    case 5: {
        bool use_scaled = (server_packet_field<std::uint8_t>(child, 0x48) & 0x10u) != 0;
        if (!use_scaled) {
            auto* ai = server_packet_field<std::uint8_t*>(model, 0x13A7);
            auto* ai_vt = server_packet_field<std::uint8_t*>(ai, 0);
            if (static_cast<std::uint8_t>(server_packet_field<AiFlagFn>(ai_vt, 0x44)(ai)) != 0) {
                const double pit_spd = pit_speed_fn(server_packet_field<void*>(model, 0x21E8));
                if (pit_spd < static_cast<double>(server_packet_field<float>(model, 0x1872)))
                    use_scaled = true;
            }
        }
        if (use_scaled) {
            const float dist = coeff_float(ai_pacing_distance_offset) * pair_three;
            minimum_both(pair_scaled_response(model, server_packet_field<void*>(child, 0x1C), float_to_bits(dist)));
            return;
        }
        if (server_packet_field<std::uint32_t>(child, 0x14) == 0) {
            if (static_cast<double>(coeff_float(pace_speed_limit_offset)) * static_cast<double>(pair_scale) <
                static_cast<double>(server_packet_field<float>(model, 0x1872))) {
                const auto sample = server_packet_field<std::uint32_t>(model, 0x1BE6);
                minimum_both(pair_mode_limit(model, server_packet_field<void*>(child, 0x1C), sample));
                return;
            }
        }
        const float dist = coeff_float(ai_pacing_distance_offset) * pair_three;
        minimum_both(pair_limit(model, server_packet_field<void*>(child, 0x1C), float_to_bits(dist)));
        return;
    }
    case 7: {
        float sample = static_cast<float>(
            pair_limit(model, server_packet_field<void*>(child, 0x1C), server_packet_field<std::uint32_t>(child, 0xC)));
        mode = server_packet_field<std::uint32_t>(child, 0x14);
        if (mode == 0) {
            other = server_packet_field<std::uint8_t*>(child, 0x1C);
            if (other != nr::physics::selected_model_00760b38) {
                const float dir_power = *reinterpret_cast<const float*>(&audio_direction_power_006f1624);
                const double fwd = pair_forward_wrap(
                    server_packet_field<float>(model, 0x186A), server_packet_field<float>(other, 0x186A));
                if (fwd < static_cast<double>(dir_power)) {
                    const double limit_spd =
                        (static_cast<double>(coeff_float(pace_speed_limit_offset)) +
                         static_cast<double>(*reinterpret_cast<const float*>(track_constant_006ea478))) *
                        static_cast<double>(pair_scale);
                    if (limit_spd < static_cast<double>(server_packet_field<float>(model, 0x1872))) {
                        const double alt = pair_response(model, server_packet_field<void*>(child, 0x1C), 0x40B27F1Cu);
                        if (alt < static_cast<double>(sample))
                            sample = static_cast<float>(alt);
                    }
                }
            }
        }
        if (sample < server_packet_field<float>(model, 0x1B75))
            server_packet_field<float>(model, 0x1B75) = sample;
        if (sample < server_packet_field<float>(model, 0x1B79))
            server_packet_field<float>(model, 0x1B79) = sample;
        reset_child_fields();
        return;
    }
    default:
        return;
    }
}
}
