#include "../platform/msvc_alias.h"
#include "game_server_track_updates.h"
#include "x87_trig.h"
#include "physics/coefficient_table.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003::core {
alignas(4) const std::uint8_t track_lower_limit_006e981c[4]{0x33, 0x33, 0x33, 0x3f};

namespace {
struct TrackTargetRow {
    float first, first_rate, target, second, second_rate, baseline;
};
NR_ASSERT_LAYOUT_32((sizeof(TrackTargetRow) == 24), "");

const volatile float& float_view(const volatile void* storage) {
    return *static_cast<const volatile float*>(storage);
}

std::uint32_t coefficient_word(unsigned index) {
    const auto& record = static_cast<const volatile nr::physics::CoefficientRecord&>(
        nr::physics::coefficient_records_0074aa70[index]);
    return *reinterpret_cast<const volatile std::uint32_t*>(&record.value);
}

std::int32_t average_track_rows(float& average) {
    constexpr float zero = 0.0f, lower_factor = 0.75f, upper_factor = 1.5f;
    constexpr float max_target = 0x1.266666p+0f;
    const auto& min_target = float_view(track_lower_limit_006e981c);
    const auto step = coefficient_word(81); // 0074B218.
    const auto gain = coefficient_word(80); // 0074B200.
    auto sum = binding_load_float(zero);
    const auto count = *reinterpret_cast<const volatile std::int32_t*>(track_target_count_00bdaa38);
    auto* const rows = reinterpret_cast<volatile TrackTargetRow*>(track_values_00bd7a20);
    const auto& reference = float_view(track_reference_00b8fa5c);

    std::int32_t selected = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        auto& row = rows[i];
        const auto update = [&](volatile float& value, const volatile float& rate) {
            const auto change = binding_multiply_float(binding_load_float(float_view(&step)), rate);
            return binding_subtract_from_float(change, value);
        };
        if (binding_compare_float(binding_load_float(row.first), zero) == X87Order::greater)
            binding_store_float(const_cast<float*>(&row.first), update(row.first, row.first_rate));
        if (binding_compare_float(binding_load_float(row.second), zero) != X87Order::greater) continue;

        float updated;
        binding_store_float(&updated, update(row.second, row.second_rate));
        const auto second_order = binding_compare_float(binding_load_float(updated), zero);
        *reinterpret_cast<volatile std::uint32_t*>(&row.second) = __builtin_bit_cast(std::uint32_t, updated);
        if (second_order != X87Order::greater) continue;
        const auto lower = binding_multiply_float(binding_load_float(reference), lower_factor);
        if (binding_compare_float(lower, row.first) != X87Order::less) continue;
        const auto upper = binding_multiply_float(binding_load_float(reference), upper_factor);
        if (binding_compare_float(upper, row.first) != X87Order::greater) continue;

        const auto difference = binding_subtract_float(binding_load_float(updated), row.first);
        const auto adjustment = binding_multiply_float(difference, float_view(&gain));
        const auto target = binding_add_float(adjustment, row.baseline);
        binding_copy_float(const_cast<float*>(&row.target), target);
        if (binding_compare_float(target, max_target) == X87Order::greater)
            *reinterpret_cast<volatile std::uint32_t*>(&row.target) = 0x3f933333;
        if (binding_compare_float(binding_load_float(row.target), min_target) == X87Order::less)
            *reinterpret_cast<volatile std::uint32_t*>(&row.target) = 0x3f333333;
        sum = binding_add_float(sum, row.target);
        ++selected;
    }
    if (selected) binding_store_float(&average, sum / selected);
    return selected;
}
}

// NR2003.exe 0050F2E0, 525 bytes.
void __cdecl update_session_track_0050f2e0() {
    if (*reinterpret_cast<volatile std::int32_t*>(track_target_count_00bdaa38) > 0
        && game_server_model_mode_00509b60(-1) >= 5) {
        float average;
        if (average_track_rows(average) > 0) {
            auto* first = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
            const auto special = (server_packet_field<std::uint8_t>(first, 0x50) & 4) != 0;
            auto* second = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
            const auto percent = special ? server_packet_field<std::uint8_t>(second, 0x64) >> 1
                : server_packet_field<std::uint8_t>(second, 0x5f);
            float target;
            binding_store_float(&target, binding_multiply_float(percent, float_view(&menus::audio_percent_scale_006ea4a4)));
            auto next = static_cast<std::uint32_t>(track_target_count_0045ae70()) + 1u;
            if (binding_compare_float(binding_load_float(average), target) == X87Order::greater) next = 1;

            auto blend = static_cast<std::int32_t>(next);
            if (blend > 3) blend = 3;
            const auto denominator = (static_cast<long double>(blend) + 1.0L) * 2.0L;
            const auto weight = 3.0L / denominator;
            const auto correction = binding_multiply_float(1.0L - weight, target);
            const auto measured = binding_multiply_float(weight, average);
            const auto scaled = binding_multiply_float(correction + measured, float_view(nr::physics::track_constant_006ed00c));
            std::uint32_t value;
            binding_store_float(&value, scaled + 1.0L);
            set_track_target_0045ae20(value);
            set_track_target_count_0045aec0(next);
        }
    }
    [[clang::musttail]] return release_track_pending_0050d710();
}
}
