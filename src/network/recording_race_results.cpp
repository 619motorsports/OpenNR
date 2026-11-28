#include "recording_results.h"
#include "recording_grid_internal.h"
#include "physics/model_wear.h"
#include <cstring>

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error Recorded race ranking requires the Clang i386 x87 compiler rule.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr2003::network {
namespace {
struct TimeWords { std::uint32_t low, high; };
static_assert(sizeof(TimeWords) == sizeof(double));

double time_value(TimeWords raw) {
    double value;
    std::memcpy(&value, &raw, sizeof(value));
    return value;
}

TimeWords time_words(double value) {
    TimeWords raw;
    std::memcpy(&raw, &value, sizeof(raw));
    return raw;
}

struct [[gnu::packed, gnu::may_alias]] PackedFloat { float value; };
}
// 00594340 / Server 00593E50: reload the live inputs at each grid call.
void __cdecl rank_recorded_race_00594340(void* results_arg, RecordedGridView* grid_arg,
    std::uint32_t cutoff_low_arg, std::uint32_t cutoff_high_arg, std::uint32_t mode_arg) {
    using namespace grid_detail;
    void* const volatile& results = results_arg;
    RecordedGridView* const volatile& incoming_grid = grid_arg;
    const volatile std::uint32_t& low = cutoff_low_arg;
    const volatile std::uint32_t& high = cutoff_high_arg;
    const volatile std::uint32_t& mode = mode_arg;
    constexpr TimeWords max_words{maximum_low, maximum_high};
    const auto maximum = time_value(max_words);
    const bool cached = grid_abi::equal_time(TimeWords{low, high}, max_words);
    reset_recorded_results_00593fc0(results);
    std::int32_t last, count;
    auto* const grid = incoming_grid;
    auto cutoff_low = low;
    auto cutoff_high = high;
    if (cached) {
        last = grid->cached_last_row_005443a0();
        count = grid->cached_row_count_005443b0();
        cutoff_low = low;
        cutoff_high = high;
    } else {
        last = grid_abi::last_row_words_00543e80(grid, cutoff_low, cutoff_high);
        count = grid_abi::row_count_words_00543ec0(grid, cutoff_low, cutoff_high);
    }
    if (count < 1) return;
    std::int32_t overall_row, overall_column;
    const auto overall = static_cast<double>(cached
        ? grid_abi::cached_best_overall_00544410(grid, &overall_row, &overall_column)
        : grid_abi::best_overall_words_00544150(grid, cutoff_low, cutoff_high, &overall_row, &overall_column));
    if (!grid_abi::equal_time(overall, -1.0)) {
        const auto raw = time_words(overall);
        write_recorded_result_00594060(add(results, 0x1e0), overall_row, 0, raw.low, raw.high, overall_column, 0, 0, 0);
    }
    double times[48];
    std::int32_t columns[48];
    for (std::uint32_t row = 0; row < 48; ++row) { times[row] = maximum; columns[row] = -1; }
    for (std::int32_t row = 0; row <= last; ++row) {
        const auto column = cached ? reinterpret_cast<nr::physics::ModelLapRecords*>(grid)->lap_count_005443c0(row)
            : grid_abi::last_column_words_00543f10(grid, low, high, row);
        columns[row] = column;
        if (column > -1) times[row] = static_cast<double>(grid_abi::cell_time_00543880(grid, row, column));
    }
    std::int32_t leader_column = -1;
    double leader_time = -1.0;
    for (std::int32_t rank = 0; rank < count && rank < 48; ++rank) {
        std::int32_t selected = -1, selected_column = 0;
        double best = maximum;
        for (std::int32_t row = 0; row <= last; ++row) {
            const auto column = columns[row];
            if (column >= selected_column && (column > selected_column || times[row] < best)) {
                best = static_cast<double>(static_cast<long double>(times[row]));
                selected = row;
                selected_column = column;
            }
        }
        if (rank == 0) {
            const volatile double first = static_cast<double>(grid_abi::cell_time_00543880(incoming_grid, selected, 0));
            const auto zero = *reinterpret_cast<const volatile double*>(nr::physics::track_constant_006ea4b0);
            const bool zero_average = selected_column == 0 || first <= zero;
            auto* const output = add(results, 0x1f2);
            const long double average = zero_average
                ? zero : (static_cast<long double>(best) - first) / selected_column;
            static_cast<volatile PackedFloat*>(output)->value = static_cast<float>(average);
            word(add(output, 4)) = selected_column;
            leader_column = selected_column;
            leader_time = best;
        }
        auto gap = static_cast<std::uint32_t>(leader_column) - static_cast<std::uint32_t>(selected_column);
        if (static_cast<std::uint8_t>(mode) == 0 && static_cast<std::int32_t>(gap) > 0 && best < leader_time) --gap;
        const auto time_gap = time_words(static_cast<double>(grid_abi::gap_to_earliest_00543be0(incoming_grid, selected, selected_column)));
        write_recorded_result_00594060(add(results, static_cast<std::uint32_t>(rank) * 10u), selected, 0,
            time_gap.low, time_gap.high, gap, 0, 0, 0);
        columns[selected] = -1;
        times[selected] = maximum;
    }
    for (auto& column : columns) column = 0;
    for (std::int32_t column = 1; column <= leader_column; ++column) {
        std::int32_t row;
        incoming_grid->cached_column_leader_00544430(&row, column);
        if (row != -1) ++columns[row];
    }
    auto* const output = results;
    for (std::uint32_t row = 0; row < 48; ++row) {
        const auto identity = recording_byte(address(output) + row * 10u + 9u);
        if (identity != 0xffu) {
            auto* packed = add(output, row * 10u + 4u);
            const auto old = word(packed);
            word(packed) = (((static_cast<std::uint32_t>(columns[identity]) << 10u) ^ old) & 0xffc00u) ^ old;
        }
    }
    const auto field = incoming_grid->cached_field38_00544450();
    word(output, 0x202) = field;
}
}
