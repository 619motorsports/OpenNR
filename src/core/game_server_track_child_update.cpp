#include "game_server_track_response.h"
#include "game_server_track_notify_gates.h"
#include "../network/discovery_configuration.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::track_edge_constant_006ecfc8;
using menus::audio_percent_scale_006ea4a4;
using network::discovery_minimum_interval_006e9804;
extern const std::uint8_t track_finish_limit_006ef678[];
extern const std::uint8_t track_child_update_front_006f527c[];
extern const std::uint8_t track_child_update_back_006f5274[];
extern const std::uint8_t track_child_update_speed_bias_006efe48[];
extern const std::uint8_t track_child_update_time_scale_006f5278[];
extern const std::uint8_t track_child_update_speed_margin_006f4988[];
extern const std::uint8_t track_child_update_speed_limit_006ea61c[];
extern const std::uint8_t track_child_update_power_scale_006ed740[];

namespace {
float coeff_float(std::uint32_t offset) {
    return *reinterpret_cast<const float*>(reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + offset);
}

std::uint32_t float_to_bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

float bits_to_float(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
} // namespace

// NR2003.exe 00530CA0, 2584 bytes.
__declspec(noinline) void __thiscall SessionTrackFinishChild::update_00530ca0(void* input_model) {
    auto* child = reinterpret_cast<std::uint8_t*>(this);
    if (server_packet_field<std::uint32_t>(child, 0x10) == 0) return;

    auto reset_child_fields = [&]() {
        const auto flags = server_packet_field<std::uint8_t>(child, 0x48);
        for (std::uint32_t off = 0; off <= 0x24u; off += 4u)
            server_packet_field<std::uint32_t>(child, off) = 0;
        server_packet_field<std::uint8_t>(child, 0x48) = flags & 0xEFu;
    };

    auto* neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
    if (server_packet_field<std::uint32_t>(neighbor, 4) == 0) {
        reset_child_fields();
        return;
    }

    auto* model = static_cast<std::uint8_t*>(input_model);
    if (!reinterpret_cast<SessionTrackModel*>(model)->accept_neighbor_0052bee0(neighbor)) {
        reset_child_fields();
        return;
    }

    using QueryTableFn = std::uint8_t* (__thiscall*)(void*, void*);
    using DistanceFn = double (__thiscall*)(void*, void*, std::uint32_t);
    using IntervalFn = double (__thiscall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    using ProjectFn = void (__thiscall*)(void*, void*, float*, float*, std::uint32_t, std::uint32_t);
    using WrapFn = double (__cdecl*)(float);
    using PairWrapFn = double (__cdecl*)(float, float);
    using PairResponseFn = double (__cdecl*)(void*, void*, std::uint32_t);

    auto* const pos_wrap = reinterpret_cast<WrapFn>(&track_position_wrap_0051700a);
    auto* const pair_wrap = reinterpret_cast<PairWrapFn>(&track_pair_wrap_00516d3a);
    auto* const pair_response = reinterpret_cast<PairResponseFn>(&track_pair_response_0052ac80);

    auto query_table = [&](std::uint8_t* m) -> std::uint8_t* {
        auto* receiver = server_packet_field<std::uint8_t*>(m, 0x13B3);
        auto* vt = server_packet_field<std::uint8_t*>(receiver, 0);
        return server_packet_field<QueryTableFn>(vt, 0x4C)(receiver, m);
    };

    neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
    auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    auto* vt = server_packet_field<std::uint8_t*>(receiver, 0);
    const float raw_dist = static_cast<float>(
        server_packet_field<DistanceFn>(vt, 0x3C)(receiver, model, server_packet_field<std::uint32_t>(neighbor, 0x186A)));
    server_packet_field<float>(child, 0x30) = raw_dist;

    neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
    const float wrapped_delta = static_cast<float>(
        pair_wrap(server_packet_field<float>(model, 0x186A), server_packet_field<float>(neighbor, 0x186A)));
    const float abs_delta = std::fabs(wrapped_delta);

    const float edge_const = *reinterpret_cast<const float*>(track_edge_constant_006ecfc8);
    const float blend_upper = *reinterpret_cast<const float*>(track_pair_blend_upper_006f51a4);
    const float blend_scale = *reinterpret_cast<const float*>(track_pair_blend_scale_006f51a0);
    double blend = 0.0;
    if (abs_delta < edge_const) {
        blend = static_cast<double>(track_zero_006ea454);
    } else if (abs_delta < blend_upper) {
        blend = (static_cast<double>(abs_delta) - static_cast<double>(edge_const)) *
                static_cast<double>(blend_scale);
    } else {
        blend = static_cast<double>(track_one_006e97d8);
    }

    neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
    const float width_dist = static_cast<float>(
        (static_cast<double>(server_packet_field<float>(neighbor, 0x1AC2)) +
         static_cast<double>(server_packet_field<float>(model, 0x1AC2))) *
            (static_cast<double>(track_one_006e97d8) - blend) *
            static_cast<double>(wrapped_delta) * static_cast<double>(track_half_006ea44c) +
        blend * static_cast<double>(server_packet_field<float>(child, 0x30)));
    server_packet_field<float>(child, 0x30) = width_dist;

    const float front_limit = *reinterpret_cast<const float*>(track_child_update_front_006f527c);
    const float back_limit = *reinterpret_cast<const float*>(track_child_update_back_006f5274);
    const float speed_bias = *reinterpret_cast<const float*>(track_child_update_speed_bias_006efe48);
    const float cell_limit = *reinterpret_cast<const float*>(track_response_cell_limit_006f5254);
    const float time_scale = *reinterpret_cast<const float*>(track_child_update_time_scale_006f5278);
    const float baseline = *reinterpret_cast<const float*>(track_response_baseline_006ee5e0);
    const float neighbor_speed_scale = *reinterpret_cast<const float*>(track_neighbor_speed_scale_006f5150);
    const float speed_margin = *reinterpret_cast<const float*>(track_child_update_speed_margin_006f4988);

    float position = 0.0f;
    if (width_dist > front_limit) {
        const double rel_spd = static_cast<double>(server_packet_field<float>(model, 0x1872)) -
                               static_cast<double>(server_packet_field<float>(neighbor, 0x1872)) +
                               static_cast<double>(speed_bias);
        if (rel_spd > static_cast<double>(track_zero_006ea454)) {
            const double t_raw = (static_cast<double>(width_dist) - static_cast<double>(front_limit)) / rel_spd;
            float t_val = static_cast<float>(t_raw);
            if (t_raw > static_cast<double>(cell_limit)) t_val = cell_limit;
            server_packet_field<float>(child, 0x20) = t_val;

            const double t_scaled = rel_spd * static_cast<double>(time_scale) + static_cast<double>(baseline);
            const double t_eff = (static_cast<double>(t_val) < t_scaled) ? static_cast<double>(t_val) : t_scaled;
            const float pred_pos = static_cast<float>(
                t_eff * static_cast<double>(server_packet_field<float>(neighbor, 0x1872)) +
                static_cast<double>(server_packet_field<float>(neighbor, 0x186A)));
            server_packet_field<float>(child, 0x24) = static_cast<float>(pos_wrap(pred_pos));

            double t_prev = static_cast<double>(server_packet_field<float>(child, 0x20)) -
                            static_cast<double>(neighbor_speed_scale);
            if (t_prev > static_cast<double>(neighbor_speed_scale))
                t_prev = static_cast<double>(neighbor_speed_scale);
            else if (t_prev < static_cast<double>(track_zero_006ea454))
                t_prev = static_cast<double>(track_zero_006ea454);
            neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
            position = static_cast<float>(pos_wrap(static_cast<float>(
                t_prev * static_cast<double>(server_packet_field<float>(neighbor, 0x1872)) +
                static_cast<double>(server_packet_field<float>(neighbor, 0x186A)))));
        } else {
            server_packet_field<float>(child, 0x20) = cell_limit;
            const float pred_pos = static_cast<float>(
                static_cast<double>(server_packet_field<float>(model, 0x1872)) * static_cast<double>(baseline) +
                static_cast<double>(server_packet_field<float>(model, 0x186A)));
            server_packet_field<float>(child, 0x24) = static_cast<float>(pos_wrap(pred_pos));
            position = static_cast<float>(pos_wrap(server_packet_field<float>(model, 0x186A)));
        }
    } else if (width_dist < back_limit) {
        const double rel_spd = static_cast<double>(server_packet_field<float>(model, 0x1872)) -
                               static_cast<double>(server_packet_field<float>(neighbor, 0x1872)) -
                               static_cast<double>(speed_margin);
        if (rel_spd < static_cast<double>(track_zero_006ea454)) {
            const double t_raw = (static_cast<double>(width_dist) + static_cast<double>(front_limit)) / rel_spd;
            float t_val = static_cast<float>(t_raw);
            if (t_raw > static_cast<double>(cell_limit)) t_val = cell_limit;
            server_packet_field<float>(child, 0x20) = t_val;

            const float pred_pos = static_cast<float>(
                static_cast<double>(t_val) * static_cast<double>(server_packet_field<float>(model, 0x1872)) +
                static_cast<double>(server_packet_field<float>(model, 0x186A)));
            server_packet_field<float>(child, 0x24) = static_cast<float>(pos_wrap(pred_pos));

            double t_prev = static_cast<double>(server_packet_field<float>(child, 0x20)) -
                            static_cast<double>(neighbor_speed_scale);
            if (t_prev < static_cast<double>(track_zero_006ea454))
                t_prev = static_cast<double>(track_zero_006ea454);
            double model_spd = static_cast<double>(server_packet_field<float>(model, 0x1872));
            if (model_spd < static_cast<double>(track_zero_006ea454))
                model_spd = static_cast<double>(track_zero_006ea454);
            position = static_cast<float>(pos_wrap(static_cast<float>(
                model_spd * t_prev + static_cast<double>(server_packet_field<float>(model, 0x186A)))));
        } else {
            server_packet_field<float>(child, 0x20) = cell_limit;
            const float pred_pos = static_cast<float>(
                static_cast<double>(cell_limit) * static_cast<double>(server_packet_field<float>(neighbor, 0x1872)) +
                static_cast<double>(server_packet_field<float>(neighbor, 0x186A)));
            server_packet_field<float>(child, 0x24) = static_cast<float>(pos_wrap(pred_pos));

            const double t_prev = static_cast<double>(server_packet_field<float>(child, 0x20)) -
                                  static_cast<double>(neighbor_speed_scale);
            neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
            double neigh_spd = static_cast<double>(server_packet_field<float>(neighbor, 0x1872));
            if (neigh_spd < static_cast<double>(track_zero_006ea454))
                neigh_spd = static_cast<double>(track_zero_006ea454);
            position = static_cast<float>(pos_wrap(static_cast<float>(
                neigh_spd * t_prev + static_cast<double>(server_packet_field<float>(neighbor, 0x186A)))));
        }
    } else {
        server_packet_field<std::uint32_t>(child, 0x20) = 0;
        const auto cur_pos = server_packet_field<float>(model, 0x186A);
        server_packet_field<float>(child, 0x24) = cur_pos;
        position = cur_pos;
    }

    const float row_scale = *reinterpret_cast<const float*>(track_response_row_scale_00bdaf68);
    const float finish_limit = *reinterpret_cast<const float*>(track_finish_limit_006ef678);

    auto eval_interval = [&](std::uint32_t row_idx) -> double {
        auto* nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        auto* tbl = query_table(model);
        if (tbl != server_packet_field<std::uint8_t*>(nb, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(nb)->refresh_primary_0052bf80(model);
        const auto hi_arg = server_packet_field<std::uint32_t>(nb, 0x1BD6);

        nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        tbl = query_table(model);
        if (tbl != server_packet_field<std::uint8_t*>(nb, 0x1BCE))
            reinterpret_cast<SessionTrackModel*>(nb)->refresh_primary_0052bf80(model);
        const auto lo_arg = server_packet_field<std::uint32_t>(nb, 0x1BD2);

        auto* tbl_a = query_table(model);
        auto* tbl_b = query_table(model);
        auto* rows = server_packet_field<std::uint8_t*>(tbl_b, 0x0C);
        const float center_lat = server_packet_field<float>(rows, row_idx * 28u + 0x14u);
        auto* tbl_vt = server_packet_field<std::uint8_t*>(tbl_a, 0);
        const double raw_lat = server_packet_field<IntervalFn>(tbl_vt, 0x18)(
            tbl_a, server_packet_field<void*>(child, 0x1C), row_idx, lo_arg, hi_arg);
        return raw_lat - static_cast<double>(center_lat);
    };

    const std::uint32_t row_a = static_cast<std::uint32_t>(
        std::lrint(static_cast<float>(server_packet_field<float>(child, 0x24) * row_scale)));
    neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
    const float half_width = static_cast<float>(
        (static_cast<double>(server_packet_field<float>(neighbor, 0x18F2)) + static_cast<double>(finish_limit)) *
        static_cast<double>(track_half_006ea44c));

    const double rel_a = eval_interval(row_a);
    server_packet_field<std::uint32_t>(child, 0x2C) = row_a;
    server_packet_field<std::uint32_t>(child, 0x28) = row_a;
    server_packet_field<float>(child, 4) = static_cast<float>(static_cast<double>(half_width) + rel_a);
    server_packet_field<float>(child, 0) = static_cast<float>(rel_a - static_cast<double>(half_width));
    server_packet_field<float>(child, 8) = static_cast<float>(rel_a);

    if (std::fabs(static_cast<double>(position) - static_cast<double>(server_packet_field<float>(child, 0x24))) >=
        static_cast<double>(track_one_006e97d8)) {
        const std::uint32_t row_b = static_cast<std::uint32_t>(
            std::lrint(static_cast<float>(row_scale * position)));
        const double rel_b = eval_interval(row_b);
        const double hi_b = static_cast<double>(half_width) + rel_b;
        if (hi_b > static_cast<double>(server_packet_field<float>(child, 4))) {
            server_packet_field<float>(child, 4) = static_cast<float>(hi_b);
            server_packet_field<std::uint32_t>(child, 0x2C) = row_b;
        }
        const double lo_b = rel_b - static_cast<double>(half_width);
        if (lo_b < static_cast<double>(server_packet_field<float>(child, 0))) {
            server_packet_field<float>(child, 0) = static_cast<float>(lo_b);
            server_packet_field<std::uint32_t>(child, 0x28) = row_b;
        }
        server_packet_field<float>(child, 8) = static_cast<float>(rel_b);
    }

    auto kind = server_packet_field<std::uint32_t>(child, 0x10);
    auto selector = server_packet_field<std::uint32_t>(child, 0x14);
    if (kind == 6) selector = server_packet_field<std::uint32_t>(child, 0x18);

    auto apply_positive_limit = [&](bool use_neighbor_row) {
        auto* nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        auto* recv = server_packet_field<std::uint8_t*>(model, 0x13B3);
        const float nb_width = server_packet_field<float>(nb, 0x18F2);
        auto* tbl = query_table(model);
        nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        auto* rows = server_packet_field<std::uint8_t*>(tbl, 0x0C);
        const std::uint32_t row_idx = use_neighbor_row
            ? server_packet_field<std::uint32_t>(nb, 0x186E)
            : server_packet_field<std::uint32_t>(model, 0x186E);
        const float center_lat = server_packet_field<float>(rows, row_idx * 28u + 0x14u);
        const std::uint32_t dist_row = server_packet_field<std::uint32_t>(nb, 0x186E);
        auto* recv_vt = server_packet_field<std::uint8_t*>(recv, 0);
        const double base_lat_vel = server_packet_field<DistanceFn>(recv_vt, 0x1C)(recv, model, dist_row);

        nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        const double limit_val =
            (static_cast<double>(server_packet_field<float>(nb, 0x188A)) - base_lat_vel) *
                static_cast<double>(baseline) +
            static_cast<double>(server_packet_field<float>(nb, 0x1886)) -
            static_cast<double>(center_lat) - static_cast<double>(nb_width);
        if (limit_val <= static_cast<double>(server_packet_field<float>(model, 0x1BC1))) {
            server_packet_field<float>(model, 0x1BC1) = static_cast<float>(limit_val);
            server_packet_field<std::uint8_t>(model, 0x1BCD) |= 2u;
        }

        nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        recv = server_packet_field<std::uint8_t*>(model, 0x13B3);
        const float proj_arg = server_packet_field<float>(nb, 0x1886) - nb_width;
        float proj_first = 0.0f;
        float proj_second = 0.0f;
        recv_vt = server_packet_field<std::uint8_t*>(recv, 0);
        server_packet_field<ProjectFn>(recv_vt, 0x0C)(
            recv, model, &proj_first, &proj_second,
            server_packet_field<std::uint32_t>(nb, 0x186E), float_to_bits(proj_arg));

        if (!(server_packet_field<float>(model, 0x1BB9) > proj_first))
            server_packet_field<float>(model, 0x1BB9) = proj_first;
        if (!(server_packet_field<float>(model, 0x1BC9) < proj_second))
            server_packet_field<float>(model, 0x1BC9) = proj_second;
    };

    auto apply_negative_limit = [&](bool use_neighbor_row) {
        auto* nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        auto* recv = server_packet_field<std::uint8_t*>(model, 0x13B3);
        const float nb_width = server_packet_field<float>(nb, 0x18F2);
        auto* tbl = query_table(model);
        nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        auto* rows = server_packet_field<std::uint8_t*>(tbl, 0x0C);
        const std::uint32_t row_idx = use_neighbor_row
            ? server_packet_field<std::uint32_t>(nb, 0x186E)
            : server_packet_field<std::uint32_t>(model, 0x186E);
        const float center_lat = server_packet_field<float>(rows, row_idx * 28u + 0x14u);
        const std::uint32_t dist_row = server_packet_field<std::uint32_t>(nb, 0x186E);
        auto* recv_vt = server_packet_field<std::uint8_t*>(recv, 0);
        const double base_lat_vel = server_packet_field<DistanceFn>(recv_vt, 0x1C)(recv, model, dist_row);

        nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        const double limit_val =
            (static_cast<double>(server_packet_field<float>(nb, 0x188A)) - base_lat_vel) *
                static_cast<double>(baseline) +
            static_cast<double>(server_packet_field<float>(nb, 0x1886)) -
            static_cast<double>(center_lat) + static_cast<double>(nb_width);
        if (limit_val >= static_cast<double>(server_packet_field<float>(model, 0x1BB5))) {
            server_packet_field<float>(model, 0x1BB5) = static_cast<float>(limit_val);
            server_packet_field<std::uint8_t>(model, 0x1BCD) |= 1u;
        }

        nb = server_packet_field<std::uint8_t*>(child, 0x1C);
        recv = server_packet_field<std::uint8_t*>(model, 0x13B3);
        const float proj_arg = nb_width + server_packet_field<float>(nb, 0x1886);
        float proj_first = 0.0f;
        float proj_second = 0.0f;
        recv_vt = server_packet_field<std::uint8_t*>(recv, 0);
        server_packet_field<ProjectFn>(recv_vt, 0x0C)(
            recv, model, &proj_first, &proj_second,
            server_packet_field<std::uint32_t>(nb, 0x186E), float_to_bits(proj_arg));

        if (!(server_packet_field<float>(model, 0x1BBD) > proj_second))
            server_packet_field<float>(model, 0x1BBD) = proj_second;
        if (!(server_packet_field<float>(model, 0x1BC5) < proj_first))
            server_packet_field<float>(model, 0x1BC5) = proj_first;
    };

    switch (selector) {
    case 3:
    case 9:
        if (server_packet_field<float>(child, 0x20) > track_one_006e97d8) break;
        [[fallthrough]];
    case 5:
        apply_positive_limit(false);
        break;
    case 7:
        apply_positive_limit(true);
        break;
    case 4:
    case 10:
        if (server_packet_field<float>(child, 0x20) > track_one_006e97d8) break;
        [[fallthrough]];
    case 6:
        apply_negative_limit(false);
        break;
    case 8:
        apply_negative_limit(true);
        break;
    }

    kind = server_packet_field<std::uint32_t>(child, 0x10);
    if (kind != 4 && kind != 6) return;
    selector = server_packet_field<std::uint32_t>(child, 0x14);
    if (static_cast<std::int32_t>(selector) < 9 && static_cast<std::int32_t>(selector) > 2) return;

    neighbor = server_packet_field<std::uint8_t*>(child, 0x1C);
    std::uint32_t deposit_pos_bits = 0;
    if ((server_packet_field<std::uint32_t>(neighbor, 0x139F) & 0x200u) &&
        !(server_packet_field<std::uint32_t>(model, 0x139F) & 0x200u)) {
        auto* pit = server_packet_field<TrackPitSelection*>(neighbor, 0x21E8);
        deposit_pos_bits = 0xBD9ADEA8u;
        if (pit->flag_004fffa0()) server_packet_field<std::uint32_t>(child, 0) = 0xC61C4000u;
        else server_packet_field<std::uint32_t>(child, 4) = 0x461C4000u;
    } else if (selector != 0 && selector != 1) {
        deposit_pos_bits = (kind == 6) ? 0xBC77CAA7u : 0u;
    } else {
        const float percent_scale = *reinterpret_cast<const float*>(&audio_percent_scale_006ea4a4);
        if (!(server_packet_field<float>(neighbor, 0x1862) > percent_scale)) {
            deposit_pos_bits = 0;
        } else {
            const float speed_limit = *reinterpret_cast<const float*>(track_child_update_speed_limit_006ea61c);
            const float notify_speed_limit = *reinterpret_cast<const float*>(track_notify_speed_limit_006f49d8);
            const float forward_scale = *reinterpret_cast<const float*>(track_child_forward_scale_006f410c);
            const float min_interval = discovery_minimum_interval_006e9804;
            const float power_scale = *reinterpret_cast<const float*>(track_child_update_power_scale_006ed740);

            double diff = static_cast<double>(server_packet_field<float>(neighbor, 0x1862)) -
                          static_cast<double>(server_packet_field<float>(model, 0x1862));
            if (diff > static_cast<double>(speed_limit))
                diff = static_cast<double>(notify_speed_limit) - diff;

            const double r = (static_cast<double>(forward_scale) /
                              static_cast<double>(server_packet_field<float>(model, 0x185E))) *
                             static_cast<double>(server_packet_field<float>(neighbor, 0x1862));
            const double r2 = r * r;
            const double denom = r2 * static_cast<double>(server_packet_field<float>(neighbor, 0x1862)) *
                                 r * static_cast<double>(neighbor_speed_scale);
            const double t1 = static_cast<double>(track_one_006e97d8) -
                              static_cast<double>(server_packet_field<float>(child, 0x30)) / denom;
            const double t2 = r2 * diff * static_cast<double>(min_interval) +
                              static_cast<double>(track_one_006e97d8);
            const double r10 = r2 * r2 * r2 * r2 * r2;
            const double raw_pos = t1 * t2 * static_cast<double>(server_packet_field<float>(model, 0x1AFA)) *
                                   r10 * static_cast<double>(power_scale);
            deposit_pos_bits = (raw_pos < static_cast<double>(track_zero_006ea454))
                ? 0u
                : float_to_bits(static_cast<float>(raw_pos));
        }
    }

    std::uint32_t width_bits = 0;
    if (server_packet_field<std::uint32_t>(child, 0x10) == 4) {
        const float pad = server_packet_field<float>(model, 0x1BEA);
        server_packet_field<float>(child, 4) = pad + server_packet_field<float>(child, 4);
        server_packet_field<float>(child, 0) = server_packet_field<float>(child, 0) - pad;
        width_bits = 0x40A0CEC4u;
    } else {
        const float pair_three = *reinterpret_cast<const float*>(track_pair_three_006ea448);
        width_bits = float_to_bits(coeff_float(ai_drafting_distance_offset) * pair_three);
    }

    const float resp_val = static_cast<float>(
        pair_response(model, server_packet_field<void*>(child, 0x1C), width_bits));
    this->deposit_response_00533ea0(model, float_to_bits(resp_val), deposit_pos_bits);
}
}
