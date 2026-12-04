#include "game_server_track_frame.h"
#include "game_server_track_reset.h"
#include "physics/coefficient_table.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::surface_quarter_006ea50c;
using nr::physics::ModelLapRecords;
using nr::physics::race_interface_00538ae0;
using nr::physics::snapshot_model_damage_00567630;
using nr::physics::get_model_damage_00567610;
using network::unlock_protected_005f58a0;
using menus::audio_fade_step_006ea4cc;
using nr::physics::coefficient_records_0074aa70;

namespace {

constexpr unsigned profile_value(unsigned record) {
    return record - 0x0074aa70 + offsetof(nr::physics::CoefficientRecord, value);
}

enum : unsigned {
    ai_fuel_use = profile_value(0x0074b0b8),
    ai_wall_offset = profile_value(0x0074b130),
    asc_update_interval = profile_value(0x0074b640),
    asc_max_str_delta_neg = profile_value(0x0074b658),
    asc_max_str_delta_pos = profile_value(0x0074b670),
    asc_kdt1 = profile_value(0x0074b688),
    asc_kdt3_ahead = profile_value(0x0074b6a0),
    asc_kdt3_behind = profile_value(0x0074b6b8),
    asc_kddt1 = profile_value(0x0074b6d0),
    asc_kddt3_fast = profile_value(0x0074b6e8),
    asc_kddt3_slow = profile_value(0x0074b700),
    asc_str_min = profile_value(0x0074b718),
    asc_str_max = profile_value(0x0074b730),
    asc_gain_rate = profile_value(0x0074b748),
    asc_base_bias_low = profile_value(0x0074b760),
    asc_base_bias_high = profile_value(0x0074b778),
};

float coeff_float(unsigned offset) {
    return *reinterpret_cast<const float*>(reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + offset);
}

std::uint32_t float_to_bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

// Main 0052D160. The 0052BEA0 leaf updates only the packed mask DWORD.
__declspec(noinline) void __cdecl apply_passive_masks_0052d160(std::uint8_t* model) {
    auto* state = server_packet_field<std::uint8_t*>(model, 0x5AE);
    if (!state) return;
    const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
    if (kind - 1u > 4u) return;

    auto& flags = server_packet_field<std::uint32_t>(model, 0x16BA);
    flags = 0;
    switch (kind) {
    case 1:
        flags = flags | 2u;
        flags = flags | 8u;
        break;
    case 2:
        flags = flags | 8u;
        flags = flags | 32u;
        flags = flags | 4u;
        break;
    case 3:
    case 5:
        flags = flags | 2u;
        flags = flags | 8u;
        flags = flags | 32u;
        flags = flags | 4u;
        break;
    case 4:
        break;
    }
}

} // namespace

// Main 0052D030.
__declspec(noinline) void __thiscall TrackFrameModel::update_passive_0052d030() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* state = server_packet_field<std::uint8_t*>(model, 0x5AE);
    const float old_speed = server_packet_field<float>(model, 0x1872);

    const std::uint32_t height = server_packet_field<std::uint32_t>(model, 0x18D2);
    server_packet_field<float>(model, 0x1A92) = static_cast<float>(
        std::atan2(static_cast<double>(server_packet_field<float>(state, 0x38)),
                   static_cast<double>(server_packet_field<float>(state, 0x34))));

    write_track_reset_coordinates_0051e1c0(
        state, height, model + 0x186A, model + 0x1886, model + 0x18B6, model + 0x18AA,
        model + 0x1872, model + 0x188A, model + 0x18BA, model + 0x18AE,
        model + 0x1AA6, model + 0x1AB2);

    server_packet_field<float>(model, 0x1876) = server_packet_field<float>(model, 0x1872) - old_speed;

    const double proj_x =
        static_cast<double>(server_packet_field<float>(state, 0x70)) * static_cast<double>(server_packet_field<float>(model, 0x1ABA)) +
        static_cast<double>(server_packet_field<float>(state, 0x64)) * static_cast<double>(server_packet_field<float>(model, 0x1AB6)) +
        static_cast<double>(server_packet_field<float>(model, 0x1AB2)) * static_cast<double>(server_packet_field<float>(state, 0x58));
    const float proj_x_f = static_cast<float>(proj_x);
    server_packet_field<float>(model, 0x1A9E) = proj_x_f;

    const double proj_y =
        static_cast<double>(server_packet_field<float>(state, 0x74)) * static_cast<double>(server_packet_field<float>(model, 0x1ABA)) +
        static_cast<double>(server_packet_field<float>(state, 0x68)) * static_cast<double>(server_packet_field<float>(model, 0x1AB6)) +
        static_cast<double>(server_packet_field<float>(state, 0x5C)) * static_cast<double>(server_packet_field<float>(model, 0x1AB2));
    server_packet_field<float>(model, 0x1AA2) = static_cast<float>(proj_y);

    server_packet_field<float>(model, 0x18A6) = static_cast<float>(std::atan2(static_cast<double>(proj_x_f), proj_y));

    const float proj_scale = *reinterpret_cast<const float*>(track_reset_projection_scale_006f51dc);
    const float finish_limit = *reinterpret_cast<const float*>(track_finish_limit_006ef678);
    server_packet_field<float>(model, 0x18F2) = static_cast<float>(
        static_cast<double>(std::fabs(proj_x_f)) * static_cast<double>(proj_scale) + static_cast<double>(finish_limit));

    const auto tick = server_simulation_tick_00546840();
    auto* track = reinterpret_cast<SessionTrackModel*>(model);
    if (static_cast<std::uint8_t>(track->needs_update_0052be50(tick))) {
        apply_passive_masks_0052d160(model);
        track->notify_neighbors_0052b420();
    }
    // The native 00401A50 tail matches 00401AB0 after normalizing its two calls.
    return read_rules_00401ab0();
}

// NR2003.exe 0052C640, 2538 bytes.
__declspec(noinline) void __cdecl update_track_models_0052c640() {
    using GetRecordsFn = void* (__thiscall*)(void*);
    using PathTableFn = std::uint8_t* (__thiscall*)(void*, void*);
    using RadiusFn = double (__cdecl*)(std::uint32_t);
    using SpacingFn = double (__cdecl*)(void*, void*);
    using TotalFn = double (__thiscall*)(void*);

    auto* const spacing_fn = reinterpret_cast<SpacingFn>(&track_frame_spacing_0051eff0);
    auto* const radius_fn = reinterpret_cast<RadiusFn>(&track_segment_radius_00516f1a);
    TotalFn damage_total_fn = nullptr;
    {
        auto pmf = &TrackFrameDamage::total_0054ba90;
        std::memcpy(&damage_total_fn, &pmf, sizeof(damage_total_fn));
    }

    const float cache_wrap = *reinterpret_cast<const float*>(track_cache_wrap_00bd79d0);
    const float speed_bias = *reinterpret_cast<const float*>(track_child_update_speed_bias_006efe48);
    const float finish_limit = *reinterpret_cast<const float*>(track_finish_limit_006ef678);
    const float fade_step = *reinterpret_cast<const float*>(&audio_fade_step_006ea4cc);

    if (!*track_target_pending_00bd79b8) {
        initialize_track_frame_0052c120();
        *track_target_pending_00bd79b8 = 1;
    }

    std::uint8_t active = 0;
    if (*track_target_mode_00bdaa28 && nr::physics::race_mode_005099b0() == 7 &&
        server_packet_field<std::uint8_t>(static_cast<std::uint8_t*>(nr::physics::model_interface_00538ab0()), 0x10327) == 0) {
        const auto selected = server_packet_field<std::int32_t>(static_cast<std::uint8_t*>(server_session_interface_00538ac0()), 0x30);
        if (selected >= 0) {
            const float update_interval = coeff_float(asc_update_interval);
            auto counter = server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 0);
            ++counter;
            server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 0) = counter;
            const std::int32_t threshold = static_cast<std::int32_t>(update_interval);
            if (static_cast<std::int32_t>(counter) >= threshold) {
                server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 0) = 0;
                active = 1;
                auto* first = nr::physics::get_model_record_004f5970(selected);
                const std::int32_t server_model_idx = selected_server_model_0055ab00();
                auto* second = nr::physics::get_model_record_004f5970(server_model_idx);

                std::uint8_t flag = 0;
                reinterpret_cast<ServerRaceFlags*>(race_interface_00538ae0())->read_flag_0053d5f0(&flag, selected_server_model_0055ab00());

                bool invalid = (flag & 3) || !server_packet_field<std::uint32_t>(second, 4);
                if (!invalid) {
                    const auto state = server_packet_field<std::uint8_t*>(second, 0x5AE);
                    if (!state) invalid = true;
                    else {
                        const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
                        invalid = kind == 2 || kind == 4;
                    }
                }
                if (!invalid) {
                    invalid = !server_packet_field<std::uint32_t>(first, 4);
                    if (!invalid) {
                        const auto state = server_packet_field<std::uint8_t*>(first, 0x5AE);
                        if (!state) invalid = true;
                        else {
                            const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
                            invalid = kind == 2 || kind == 4;
                        }
                    }
                }
                if (invalid) server_packet_field<std::uint32_t>(track_target_field_00bdaa2c, 8) = 0;

                const std::int32_t second_row = static_cast<std::int32_t>(
                    std::lrint(static_cast<float>(server_packet_field<float>(second, 0x186A) * cache_wrap)));
                auto* rows_table = server_packet_field<std::uint8_t*>(server_packet_field<std::uint8_t*>(track_notify_rows_00749378, 0), 0);
                const float second_time = server_packet_field<float>(rows_table, static_cast<std::uint32_t>((second_row + 1) * 28));

                const std::int32_t first_row = static_cast<std::int32_t>(
                    std::lrint(static_cast<float>(server_packet_field<float>(first, 0x186A) * cache_wrap)));
                rows_table = server_packet_field<std::uint8_t*>(server_packet_field<std::uint8_t*>(track_notify_rows_00749378, 0), 0);
                const float first_time = server_packet_field<float>(rows_table, static_cast<std::uint32_t>((first_row + 1) * 28));

                auto* first_interface = reinterpret_cast<std::uint8_t*>(nr::physics::model_interface_00538ab0());
                auto* second_interface = reinterpret_cast<std::uint8_t*>(nr::physics::model_interface_00538ab0());
                rows_table = server_packet_field<std::uint8_t*>(server_packet_field<std::uint8_t*>(track_notify_rows_00749378, 0), 0);
                const float lap_time = server_packet_field<float>(
                    rows_table, server_packet_field<std::uint32_t>(track_frame_row_00b8faa0, 0) * 28u);

                const std::int32_t cur_server_idx = selected_server_model_0055ab00();
                auto* first_vt = server_packet_field<std::uint8_t*>(first_interface, 0);
                auto* second_vt = server_packet_field<std::uint8_t*>(second_interface, 0);
                const std::int32_t laps =
                    static_cast<ModelLapRecords*>(server_packet_field<GetRecordsFn>(first_vt, 0x30)(first_interface))->lap_count_005443c0(cur_server_idx) -
                    static_cast<ModelLapRecords*>(server_packet_field<GetRecordsFn>(second_vt, 0x30)(second_interface))->lap_count_005443c0(selected);

                const double dt = static_cast<double>(laps) * static_cast<double>(lap_time) +
                                  (static_cast<double>(second_time) - static_cast<double>(first_time));
                double str_cur = static_cast<double>(*reinterpret_cast<const float*>(track_target_first_00748520));
                const double ddt = (dt - static_cast<double>(server_packet_field<float>(track_target_field_00bdaa2c, 4))) /
                                   static_cast<double>(update_interval);

                const double kdt3 = static_cast<double>(coeff_float(dt > 0.0 ? asc_kdt3_behind : asc_kdt3_ahead));
                const double kddt3 = static_cast<double>(coeff_float(ddt > 0.0 ? asc_kddt3_slow : asc_kddt3_fast));
                const double poly = kddt3 * ddt * ddt * ddt + kdt3 * dt * dt * dt +
                                    static_cast<double>(coeff_float(asc_kddt1)) * ddt +
                                    static_cast<double>(coeff_float(asc_kdt1)) * dt;
                const float angle_scale = *reinterpret_cast<const float*>(track_frame_angle_scale_006f51d8);
                const double angle = std::atan(poly) * static_cast<double>(angle_scale);
                const double max_delta = static_cast<double>(
                    coeff_float(angle < 0.0 ? asc_max_str_delta_neg : asc_max_str_delta_pos));
                const double delta_rate = angle * max_delta;

                const float gain_cur = server_packet_field<float>(track_target_field_00bdaa2c, 8);
                str_cur += static_cast<double>(gain_cur) * static_cast<double>(update_interval) * delta_rate * static_cast<double>(speed_bias);

                const double bias_err =
                    (str_cur - static_cast<double>(*reinterpret_cast<const float*>(track_target_second_0074851c))) *
                    static_cast<double>(update_interval) * static_cast<double>(speed_bias);
                const double bias_k = static_cast<double>(
                    coeff_float(bias_err > 0.0 ? asc_base_bias_high : asc_base_bias_low));
                str_cur -= bias_k * bias_err;

                const float str_min = coeff_float(asc_str_min);
                const float str_max = coeff_float(asc_str_max);
                if (str_cur < static_cast<double>(str_min)) str_cur = static_cast<double>(str_min);
                if (str_cur > static_cast<double>(str_max)) str_cur = static_cast<double>(str_max);
                *reinterpret_cast<float*>(track_target_first_00748520) = static_cast<float>(str_cur);

                const double gain_step = static_cast<double>(coeff_float(asc_gain_rate)) *
                                         static_cast<double>(update_interval) * static_cast<double>(speed_bias);
                if (gain_cur < track_one_006e97d8) {
                    const double next_gain = static_cast<double>(gain_cur) + gain_step;
                    server_packet_field<float>(track_target_field_00bdaa2c, 8) =
                        (next_gain > static_cast<double>(track_one_006e97d8)) ? 1.0f : static_cast<float>(next_gain);
                } else {
                    const double next_gain = static_cast<double>(gain_cur) - gain_step;
                    server_packet_field<float>(track_target_field_00bdaa2c, 8) =
                        (next_gain < static_cast<double>(track_one_006e97d8)) ? 1.0f : static_cast<float>(next_gain);
                }
                server_packet_field<float>(track_target_field_00bdaa2c, 4) = static_cast<float>(dt);
            }
        }
    }

    std::uint8_t* previous = nullptr;
    std::uint8_t* first_model = nullptr;
    std::uint8_t* model = nullptr;
    server_packet_field<std::uint32_t>(track_frame_count_00bdaa24, 0) = 0;

    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* item = static_cast<std::uint8_t*>(cursor);
        if (server_packet_field<std::uint8_t>(item, 0x59B)) {
            server_packet_field<std::uint32_t>(item, 0x1916) = 0;
            server_packet_field<std::uint32_t>(item, 0x191A) = 0;
            server_packet_field<std::uint32_t>(item, 0x191E) = 0;
            server_packet_field<std::uint32_t>(item, 0x18B2) = 0;
        }
    }

    for (;;) {
        if (!model) {
            model = server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0);
        } else {
            const auto link = server_packet_field<std::uintptr_t>(model, 4);
            model = link ? reinterpret_cast<std::uint8_t*>(link - 4) : nullptr;
            if (model == server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0)) {
                break;
            }
        }
        if (!model) break;

        const auto row_idx = static_cast<std::uint32_t>(
            std::lrint(static_cast<float>(server_packet_field<float>(model, 0x186A) * cache_wrap)));
        server_packet_field<std::uint32_t>(model, 0x186E) = row_idx;

        std::uint32_t index = 0;
        if (!server_packet_field<std::uint8_t>(model, 0x59B)) {
            reinterpret_cast<TrackFrameModel*>(model)->update_passive_0052d030();
            index = server_packet_field<std::uint32_t>(server_packet_field<std::uint8_t*>(model, 0x5AE), 0x54) & 0x7FFF;
        } else {
            auto* receiver = server_packet_field<std::uint8_t*>(model, 0x1A76);
            const auto count = server_packet_field<std::uint32_t>(track_frame_count_00bdaa24, 0);
            index = server_packet_field<std::uint32_t>(receiver, 0x54) & 0x7FFF;
            server_packet_field<std::uint32_t>(track_frame_count_00bdaa24, 0) = count + 1;
            receiver = server_packet_field<std::uint8_t*>(model, 0x1A76);
            if (receiver) {
                const float sin_val = static_cast<float>(
                    static_cast<double>(server_packet_field<float>(receiver, 0x38)) *
                        static_cast<double>(server_packet_field<float>(receiver, 0x24)) -
                    static_cast<double>(server_packet_field<float>(receiver, 0x34)) *
                        static_cast<double>(server_packet_field<float>(receiver, 0x28)));
                server_packet_field<float>(model, 0x1A96) = sin_val;
                server_packet_field<float>(model, 0x1A9A) = static_cast<float>(
                    std::sqrt(static_cast<double>(track_one_006e97d8) -
                              static_cast<double>(sin_val) * static_cast<double>(sin_val)));
            } else {
                server_packet_field<std::uint32_t>(model, 0x1A96) = 0;
                server_packet_field<std::uint32_t>(model, 0x1A9A) = 0x3F800000;
            }

            ++server_packet_field<std::uint32_t>(model, 0x1D2E);
            if (server_packet_field<std::int32_t>(model, 0x1D2E) >= 9) {
                server_packet_field<std::uint32_t>(model, 0x1D2E) = 0;
                const float forward_scale = *reinterpret_cast<const float*>(track_child_forward_scale_006f410c);
                const float scaled_speed = static_cast<float>(
                    static_cast<double>(server_packet_field<float>(model, 0x1862)) * static_cast<double>(forward_scale));
                const std::uint32_t env_bb5c = *reinterpret_cast<const std::uint32_t*>(track_frame_environment_00e0bb5c);
                const std::uint32_t env_bb40 = *reinterpret_cast<const std::uint32_t*>(track_frame_environment_00e0bb40);
                reinterpret_cast<TrackFrameController*>(model + 12)->configure_0051a830(
                    0x3F8CCCCDu, env_bb5c, env_bb40, float_to_bits(scaled_speed), 0x3F800000u);

                std::uint32_t query_out = 0;
                const auto last = server_packet_field<std::uint32_t>(model, 0x1906);
                const auto middle = server_packet_field<std::uint32_t>(model, 0x18FE);
                reinterpret_cast<TrackFrameController*>(model + 12)->query_0051a870(&query_out, middle, last);

                const float fuel_step = static_cast<float>(
                    static_cast<double>(coeff_float(ai_fuel_use)) * static_cast<double>(*reinterpret_cast<const float*>(&surface_quarter_006ea50c)));
                reinterpret_cast<TrackFrameController*>(model + 12)->step_0051aac0(float_to_bits(fuel_step));

                auto* protected_value = model + 0x518;
                auto* lock_address = protected_value + 12;
                network::lock_protected_005f5890(lock_address);
                auto* mask = server_packet_field<std::uint8_t*>(protected_value, 8);
                auto* value = server_packet_field<std::uint8_t*>(protected_value, 0);
                std::uint32_t decoded_words[2];
                for (std::uint32_t i = 0; i < 2; ++i) {
                    const auto word = server_packet_field<std::uint32_t>(value, i * 4);
                    decoded_words[i] = word ^ server_packet_field<std::uint32_t>(mask, i * 4);
                }
                unlock_protected_005f58a0(lock_address);

                double decoded_val = 0.0;
                std::memcpy(&decoded_val, decoded_words, sizeof(decoded_val));
                auto* obj_58a = server_packet_field<std::uint8_t*>(model, 0x58A);
                const float height_bias = *reinterpret_cast<const float*>(track_frame_height_bias_006f5134);
                server_packet_field<float>(model, 0x190E) = static_cast<float>(
                    decoded_val + static_cast<double>(server_packet_field<float>(obj_58a, 8)) + static_cast<double>(height_bias));

                const auto car_idx = server_packet_field<std::int32_t>(model, 0x5B2);
                auto* snapshot = static_cast<std::uint8_t*>(snapshot_model_damage_00567630(car_idx));
                const float power_scale = *reinterpret_cast<const float*>(track_response_power_scale_006ea620);
                const float damage_input = static_cast<float>(
                    static_cast<double>(server_packet_field<float>(model, 0x1872)) * static_cast<double>(power_scale));
                const std::uint8_t changed =
                    reinterpret_cast<TrackFrameDamage*>(snapshot)->accumulate_0054b4f0(float_to_bits(damage_input));
                if (changed) {
                    nr::physics::restore_model_damage_00567660(server_packet_field<std::int32_t>(model, 0x5B2));
                } else if (server_packet_field<std::uint32_t>(snapshot, 12) & 0x02000000u) {
                    auto* damage = get_model_damage_00567610(server_packet_field<std::int32_t>(model, 0x5B2));
                    reinterpret_cast<TrackFrameDamage*>(damage)->copy_accumulator_0054b550(snapshot);
                }
            }

            auto remaining = server_packet_field<std::int32_t>(model, 0x18FA);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x18FA) = static_cast<std::uint32_t>(remaining) - 1;
            }
            if (static_cast<std::int32_t>(index) < server_packet_field<std::int32_t>(model, 0x1866)) {
                reinterpret_cast<TrackFrameModel*>(model)->rewind_segment_0052d340();
            }
            remaining = server_packet_field<std::int32_t>(model, 0x1B2A);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x1B2A) = static_cast<std::uint32_t>(remaining) - 1;
            }
            remaining = server_packet_field<std::int32_t>(model, 0x1B12);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x1B12) = static_cast<std::uint32_t>(remaining) - 1;
                if (server_packet_field<std::uint32_t>(model, 0x1B12) == 0) {
                    reinterpret_cast<TrackFrameModel*>(model)->detach_bank_0052e0d0();
                }
            }
            remaining = server_packet_field<std::int32_t>(model, 0x1B1A);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x1B1A) = static_cast<std::uint32_t>(remaining) - 1;
            }
            remaining = server_packet_field<std::int32_t>(model, 0x1B1E);
            if (remaining > 0) {
                server_packet_field<std::uint32_t>(model, 0x1B1E) = static_cast<std::uint32_t>(remaining) - 1;
            }
            server_packet_field<std::uint32_t>(model, 0x1D9B) = (server_packet_field<std::int8_t>(model, 0x1D9B) & 1u) * 2;

            receiver = nr::physics::get_model_damage_00567610(server_packet_field<std::int32_t>(model, 0x5B2));
            const float speed_scale = *reinterpret_cast<const float*>(track_frame_speed_scale_006f51d4);
            float speed_term = static_cast<float>(
                static_cast<double>(server_packet_field<float>(model, 0x1872)) * static_cast<double>(speed_scale));
            if (speed_term < track_zero_006ea454) speed_term = 0.0f;

            const double damage_total = damage_total_fn(receiver);
            float next_1b2e = static_cast<float>(
                (damage_total + static_cast<double>(track_half_006ea44c) - static_cast<double>(speed_term)) *
                    static_cast<double>(speed_bias) +
                static_cast<double>(server_packet_field<float>(model, 0x1B2E)));
            if (next_1b2e < track_zero_006ea454) next_1b2e = 0.0f;
            server_packet_field<float>(model, 0x1B2E) = next_1b2e;

            if (active) {
                reinterpret_cast<ModelPreparationWeights*>(model + 0x16BE)->finalize_004f6e90();
            }
            reinterpret_cast<ModelPreparationWeights*>(model + 0x16BE)->update_004f7200();

            const float wall_margin = static_cast<float>(
                static_cast<double>(coeff_float(ai_wall_offset)) +
                static_cast<double>(server_packet_field<float>(model, 0x18F2)) -
                static_cast<double>(finish_limit));
            auto* ctrl = server_packet_field<std::uint8_t*>(model, 0x13B3);
            auto* ctrl_vt = server_packet_field<std::uint8_t*>(ctrl, 0);
            const std::uint32_t row = server_packet_field<std::uint32_t>(model, 0x186E);
            auto* table = server_packet_field<PathTableFn>(ctrl_vt, 0x50)(ctrl, model);
            const auto row_offset = row * 28u;
            const float lat = server_packet_field<float>(model, 0x1886);
            auto* table_lo = server_packet_field<std::uint8_t*>(table, 0x10);
            auto* table_hi = server_packet_field<std::uint8_t*>(table, 0x14);
            bool inside = false;
            if (static_cast<double>(server_packet_field<float>(table_lo, row_offset + 0x14u)) - static_cast<double>(wall_margin) >
                static_cast<double>(lat)) {
                inside = (static_cast<double>(server_packet_field<float>(table_hi, row_offset + 0x14u)) + static_cast<double>(wall_margin) <
                          static_cast<double>(lat));
            }
            if (inside) {
                server_packet_field<std::uint32_t>(model, 0x139F) |= 0x20;
            } else {
                server_packet_field<std::uint32_t>(model, 0x139F) &= 0xFFFFFFDFu;
                receiver = server_packet_field<std::uint8_t*>(model, 0x13A7);
                using Query = std::uint8_t (__thiscall*)(void*, void*);
                const auto query = server_packet_field<Query>(server_packet_field<std::uint8_t*>(receiver, 0), 0x30);
                if (query(receiver, model)) reinterpret_cast<TrackFrameModel*>(model)->activate_bank_0052e0a0(0x42900000);
            }
            reinterpret_cast<TrackFrameModel*>(model)->read_rules_00401ab0();
        }

        if (static_cast<std::int32_t>(index) < server_packet_field<std::int32_t>(model, 0x1866)) {
            reinterpret_cast<TrackFrameModel*>(model)->advance_segment_0052d470();
        }
        server_packet_field<std::uint32_t>(model, 0x1BCE) = 0;
        server_packet_field<std::uint32_t>(model, 0x1BDA) = 0;

        const double vx = static_cast<double>(server_packet_field<float>(model, 0x1872));
        const double vy = static_cast<double>(server_packet_field<float>(model, 0x188A));
        server_packet_field<float>(model, 0x1862) = static_cast<float>(std::sqrt(vy * vy + vx * vx));

        auto* pos = server_packet_field<std::uint8_t*>(model, 0x5AE) + 0x0C;
        const auto* origin = reinterpret_cast<const float*>(track_frame_origin_00e0b840);
        const float dx = server_packet_field<float>(pos, 0) - origin[0];
        const double dy = static_cast<double>(server_packet_field<float>(pos, 4)) - static_cast<double>(origin[1]);
        const double dz = static_cast<double>(server_packet_field<float>(pos, 8)) - static_cast<double>(origin[2]);
        server_packet_field<float>(model, 0x5AA) = static_cast<float>(
            std::sqrt(dz * dz + dy * dy + static_cast<double>(dx) * static_cast<double>(dx)) *
            static_cast<double>(speed_bias));
        server_packet_field<std::uint32_t>(model, 0x59E) = 0x3F800000;
        server_packet_field<std::uint32_t>(model, 0x5A2) = 0x3F800000;
        server_packet_field<std::uint32_t>(model, 0x5A6) = 0x3F800000;

        const float radius = static_cast<float>(radius_fn(index));
        if (!(radius == track_zero_006ea454)) {
            const double eff_r = static_cast<double>(radius) - static_cast<double>(server_packet_field<float>(model, 0x1886));
            const float ratio = static_cast<float>(eff_r / static_cast<double>(radius));
            server_packet_field<float>(model, 0x1AC2) = ratio;
            if (ratio > fade_step) {
                server_packet_field<float>(model, 0x1ABE) = static_cast<float>(static_cast<double>(radius) / eff_r);
            } else {
                server_packet_field<std::uint32_t>(model, 0x1AC2) = 0x3DCCCCCD;
                server_packet_field<std::uint32_t>(model, 0x1ABE) = 0x41200000;
            }
        } else {
            server_packet_field<std::uint32_t>(model, 0x1ABE) = 0x3F800000;
            server_packet_field<std::uint32_t>(model, 0x1AC2) = 0x3F800000;
        }

        server_packet_field<std::uint32_t>(model, 0x1866) = index;
        if (previous) {
            server_packet_field<float>(previous, 0x1AC6) = static_cast<float>(spacing_fn(model, previous));
        }
        if (!first_model) first_model = model;
        previous = model;
    }

    if (previous && first_model) {
        server_packet_field<float>(previous, 0x1AC6) = static_cast<float>(spacing_fn(first_model, previous));
    }
    finish_track_frame_0051f9b0();
}
}
