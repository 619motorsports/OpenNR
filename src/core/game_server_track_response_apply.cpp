#include "game_server_track_response.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;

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

inline std::uint32_t f32_to_u32(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

inline double call_response_position(std::int32_t index) {
    using PosFn = double (__cdecl*)(std::int32_t);
    return reinterpret_cast<PosFn>(&track_response_position_00533810)(index);
}
}

// NR2003.exe 00534050, 1498 bytes. Byte flags retain their incoming-word aliases.
void __cdecl apply_track_response_00534050(void* volatile input, std::uint32_t first,
    std::uint32_t second, std::uint32_t left, std::uint32_t right) {
    auto* model = static_cast<std::uint8_t*>(input);
    auto* receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    auto* vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    using QueryObj = std::uint8_t* (__thiscall*)(void*, void*);
    auto* track_obj = server_packet_field<QueryObj>(vtable, 0x4C)(receiver, model);

    const auto row = server_packet_field<std::uint32_t>(model, 0x186E);
    auto* rows = server_packet_field<std::uint8_t*>(track_obj, 0x0C);
    const float center_offset = static_cast<float>(
        static_cast<double>(server_packet_field<float>(model, 0x1886)) -
        server_packet_field<float>(rows, row * 28u + 0x14u));

    std::int32_t center = track_response_index_005337e0(f32_to_u32(center_offset));
    std::int32_t lower = track_response_index_005337e0(first);
    std::int32_t upper = track_response_index_005337e0(second);

    if (lower > upper) {
        upper = static_cast<std::int32_t>(static_cast<std::uint32_t>(upper) + static_cast<std::uint32_t>(lower)) / 2;
        lower = upper;
    }
    if (center < lower) center = lower;
    if (center > upper) center = upper;

    auto* samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
    *reinterpret_cast<volatile std::int32_t*>(track_response_selected_00bdaf6c) = center;
    float best_sample = samples[center];
    float anchor = best_sample;
    float min_seen = best_sample;

    double pos_baseline = read_f32(track_response_baseline_006ee5e0);
    double neg_baseline = pos_baseline;
    double step_accum = read_f32(track_zero_006ea454);
    double dip_bonus = read_f32(track_zero_006ea454);

    std::int32_t positive_best = center;
    std::int32_t negative_best = center;
    std::int32_t negative_barrier = lower;
    std::int32_t positive_barrier = upper;
    float step_val = 0.0f;

    std::int32_t barrier = lower;
    std::int32_t cursor = center - 1;
    const std::int32_t negative_start = cursor;
    if (cursor >= lower) {
        do {
            if (barrier == lower) {
                auto* limits = *reinterpret_cast<float* volatile*>(track_response_limits_0074bf54);
                if (limits[cursor] < neg_baseline && cursor < negative_start) {
                    barrier = cursor;
                    step_val = u32_to_f32(0xBAC63BB9u);
                }
            }
            if (samples[cursor] < min_seen) {
                min_seen = samples[cursor];
                if ((static_cast<double>(best_sample) - read_f32(model_prepare_numerator_006e9818)) > min_seen) {
                    dip_bonus = (static_cast<double>(min_seen) - best_sample) * read_f32(track_half_006ea44c);
                }
            }
            step_accum += step_val;
            if ((dip_bonus + samples[cursor] + step_accum) > best_sample) {
                best_sample = samples[cursor];
                *reinterpret_cast<volatile std::int32_t*>(track_response_selected_00bdaf6c) = cursor;
                negative_best = cursor;
            }
            if (barrier < cursor) {
                auto* marks = *reinterpret_cast<std::uint8_t** volatile*>(track_response_marks_0074bf50);
                if (!marks[cursor]) {
                    server_packet_field<std::uint8_t>(model, 0x16B7) = 0;
                    samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                }
            }
            neg_baseline += read_f32(track_response_negative_00bdb20c);
            --cursor;
        } while (cursor >= lower);
        negative_barrier = barrier;
    }

    min_seen = anchor;
    step_accum = read_f32(track_zero_006ea454);
    dip_bonus = read_f32(track_zero_006ea454);
    step_val = 0.0f;
    cursor = center + 1;
    const std::int32_t positive_start = cursor;
    if (cursor <= upper) {
        do {
            if (positive_barrier == upper) {
                auto* limits = *reinterpret_cast<float* volatile*>(track_response_limits_0074bf54);
                if (limits[cursor] < pos_baseline && cursor > positive_start) {
                    positive_barrier = cursor;
                    step_val = u32_to_f32(0xBAC63BB9u);
                }
            }
            if (samples[cursor] < min_seen) {
                min_seen = samples[cursor];
                if ((static_cast<double>(anchor) - read_f32(model_prepare_numerator_006e9818)) > min_seen) {
                    dip_bonus = (static_cast<double>(min_seen) - anchor) * read_f32(track_half_006ea44c);
                }
            }
            step_accum += step_val;
            if ((dip_bonus + samples[cursor] + step_accum) > anchor) {
                anchor = samples[cursor];
                positive_best = cursor;
                if ((step_accum + samples[cursor]) > best_sample) {
                    best_sample = samples[cursor];
                    *reinterpret_cast<volatile std::int32_t*>(track_response_selected_00bdaf6c) = cursor;
                }
            }
            if (positive_barrier > cursor) {
                auto* marks = *reinterpret_cast<std::uint8_t** volatile*>(track_response_marks_0074bf50);
                if (!marks[cursor]) {
                    server_packet_field<std::uint8_t>(model, 0x16B7) = 0;
                    samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
                }
            }
            ++cursor;
            pos_baseline += read_f32(track_response_positive_00bdb208);
        } while (cursor <= upper);
    }

    std::int32_t positive_left = positive_best;
    bool pos_right_hit = false;
    bool pos_left_hit = false;
    bool neg_right_hit = false;
    bool neg_left_hit = false;

    const float speed_limit = read_f32(track_response_speed_limit_00bdb224);
    const float boundary_bias = read_f32(track_response_boundary_bias_006f52e0);

    double threshold_base = samples[positive_left];
    if (threshold_base > speed_limit) threshold_base = speed_limit;
    float threshold = static_cast<float>(threshold_base - boundary_bias);

    std::int32_t positive_right = positive_left;
    cursor = positive_left + 1;
    while (cursor <= upper) {
        if (samples[cursor] < threshold) {
            pos_right_hit = true;
            break;
        }
        positive_right = cursor;
        ++cursor;
    }
    if (static_cast<std::uint8_t>(right) != 0) pos_right_hit = true;

    cursor = positive_left - 1;
    while (cursor >= lower) {
        if (samples[cursor] < threshold) {
            pos_left_hit = true;
            break;
        }
        positive_left = cursor;
        --cursor;
    }
    const bool force_left = static_cast<std::uint8_t>(left) != 0;
    if (force_left) pos_left_hit = true;

    std::int32_t negative_right;
    std::int32_t negative_left;
    if (negative_best == center) {
        neg_right_hit = pos_right_hit;
        neg_left_hit = pos_left_hit;
        negative_right = positive_right;
        negative_left = positive_left;
    } else {
        double neg_base = samples[negative_best];
        if (neg_base > speed_limit) neg_base = speed_limit;
        threshold = static_cast<float>(neg_base - boundary_bias);

        negative_right = negative_best;
        cursor = negative_right + 1;
        while (cursor <= upper) {
            if (samples[cursor] < threshold) {
                neg_right_hit = true;
                break;
            }
            negative_right = cursor;
            ++cursor;
        }
        if (static_cast<std::uint8_t>(right) != 0) neg_right_hit = true;

        negative_left = negative_best;
        cursor = negative_left - 1;
        while (cursor >= lower) {
            if (samples[cursor] < threshold) {
                neg_left_hit = true;
                break;
            }
            negative_left = cursor;
            --cursor;
        }
        if (force_left) neg_left_hit = true;
    }

    std::int32_t selected = *reinterpret_cast<volatile std::int32_t*>(track_response_selected_00bdaf6c);
    const bool right_flag = (selected == positive_best) ? pos_right_hit : neg_right_hit;
    const std::int32_t right_boundary = (selected == positive_best) ? positive_right : negative_right;
    if (right_flag) {
        *reinterpret_cast<volatile float*>(track_response_first_00bdaa4c) =
            static_cast<float>(call_response_position(right_boundary));
    } else {
        *reinterpret_cast<volatile std::uint32_t*>(track_response_first_00bdaa4c) = 0x461C4000u;
    }

    const bool left_flag = (selected == positive_best) ? pos_left_hit : neg_left_hit;
    const std::int32_t left_boundary = (selected == positive_best) ? positive_left : negative_left;
    if (left_flag) {
        *reinterpret_cast<volatile float*>(track_response_second_00bdaa40) =
            static_cast<float>(call_response_position(left_boundary));
    } else {
        *reinterpret_cast<volatile std::uint32_t*>(track_response_second_00bdaa40) = 0xC61C4000u;
    }

    *reinterpret_cast<volatile float*>(track_response_value_00bdaf58) =
        static_cast<float>(call_response_position(selected));

    if (selected < negative_barrier) {
        selected = negative_barrier;
        *reinterpret_cast<volatile std::int32_t*>(track_response_selected_00bdaf6c) = selected;
    }
    if (selected > positive_barrier) {
        *reinterpret_cast<volatile std::int32_t*>(track_response_selected_00bdaf6c) = positive_barrier;
    }

    const std::int32_t clamped_selected = *reinterpret_cast<volatile std::int32_t*>(track_response_selected_00bdaf6c);
    const float selected_sample = samples[clamped_selected];
    receiver = server_packet_field<std::uint8_t*>(model, 0x13B3);
    vtable = server_packet_field<std::uint8_t*>(receiver, 0);
    track_obj = server_packet_field<QueryObj>(vtable, 0x4C)(receiver, model);

    const float scaled_pos = static_cast<float>(
        static_cast<double>(server_packet_field<float>(model, 0x186A)) *
        read_f32(track_response_row_scale_00bdaf68));
    const std::int32_t row_idx = static_cast<std::int32_t>(std::lrint(scaled_pos));
    auto* table18 = server_packet_field<std::uint8_t*>(track_obj, 0x18);
    const float row_limit = server_packet_field<float>(table18, (static_cast<std::uint32_t>(row_idx) << 6) + 0x30u);
    const float model_limit = server_packet_field<float>(model, 0x1966);
    double min_limit = server_packet_field<float>(model, 0x1B79);
    if (!(min_limit < model_limit)) min_limit = model_limit;
    if (!(min_limit < row_limit)) min_limit = row_limit;

    const double panic_threshold = min_limit -
        static_cast<double>(read_f32(
            reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + ai_panic_decel_offset)) *
            read_f32(model_prepare_numerator_006e9818);
    if (selected_sample > panic_threshold) {
        server_packet_field<std::uint8_t>(model, 0x16B7) = 0;
    }

    cursor = *reinterpret_cast<volatile std::int32_t*>(track_response_selected_00bdaf6c);
    samples = *reinterpret_cast<float* volatile*>(track_response_samples_0074bf4c);
    *reinterpret_cast<volatile float*>(track_response_limit_00bdaf5c) = samples[cursor];

    const std::int32_t step = (center > cursor) ? 1 : -1;
    while (cursor != center) {
        if (*reinterpret_cast<volatile float*>(track_response_limit_00bdaf5c) > samples[cursor]) {
            *reinterpret_cast<volatile float*>(track_response_limit_00bdaf5c) = samples[cursor];
        }
        cursor += step;
    }
}
}
