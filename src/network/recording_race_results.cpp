#include "recording_results.h"
#include "recording_grid_internal.h"
#include "physics/model_wear.h"
#include <cstring>

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error Recorded race ranking requires the Clang i386 x87 compiler rule.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_RECORDING_RANK)
namespace nr2003::server {
extern const double game_expiration_threshold_006e94b0;
}
#else
namespace nr2003::menus {
extern "C" alignas(8) const std::uint8_t lap_class_data_006f0ee0[8] =
    {0x1f, 0x85, 0xeb, 0xd1, 0x4d, 0x62, 0x10, 0x41};
alignas(8) extern const std::uint8_t lap_time_view_006ea4b8[8] =
    {0, 0, 0, 0, 0, 0, 0xf0, 0xbf};
}
#endif

namespace nr2003::network {
#if defined(NR2003_SERVER_RECORDING_RANK)
alignas(8) extern const std::uint8_t recorded_rank_maximum_006efee0[8] =
    {0x1f, 0x85, 0xeb, 0xd1, 0x4d, 0x62, 0x10, 0x41};
alignas(8) extern const std::uint8_t recorded_rank_missing_006e94b8[8] =
    {0, 0, 0, 0, 0, 0, 0xf0, 0xbf};
#endif

namespace {
struct TimeWords { std::uint32_t low, high; };
static_assert(sizeof(TimeWords) == sizeof(double));

// The comparison operands are native qword cells, not copies of their values.
template<class Left, class Right>
std::uint16_t compare_qwords(const Left& left, const Right& right) {
    static_assert(sizeof(Left) == 8 && sizeof(Right) == 8);
    std::uint16_t status;
    __asm__ volatile("fldl %1; fcompl %2; fnstsw %%ax"
                     : "=a"(status) : "m"(left), "m"(right) : "st");
    return status;
}

template<class T>
long double load_qword(const T& value) {
    static_assert(sizeof(T) == 8);
    long double result;
    __asm__ volatile("fldl %1" : "=t"(result) : "m"(value));
    return result;
}

bool earlier(const TimeWords& left, const TimeWords& right) {
    return (grid_abi::compare_time(left, right) & 0x0500u) == 0x0100u;
}

#if defined(NR2003_SERVER_RECORDING_RANK)
constexpr auto& maximum_cell = recorded_rank_maximum_006efee0;
constexpr auto& missing_cell = recorded_rank_missing_006e94b8;
constexpr auto& zero_cell = server::game_expiration_threshold_006e94b0;
#else
constexpr auto& maximum_cell = menus::lap_class_data_006f0ee0;
constexpr auto& missing_cell = menus::lap_time_view_006ea4b8;
constexpr auto& zero_cell = nr::physics::track_constant_006ea4b0;
#endif
constexpr TimeWords maximum_words{grid_detail::maximum_low, grid_detail::maximum_high};
constexpr TimeWords missing_words{0, 0xbff00000u};

TimeWords time_words(double value) {
    TimeWords raw;
    std::memcpy(&raw, &value, sizeof(raw));
    return raw;
}

struct [[gnu::packed, gnu::may_alias]] PackedFloat { float value; };
}
// Keep the five-argument cdecl ABI and reload live inputs at each grid call.
#if defined(NR2003_SERVER_RECORDING_RANK)
void __cdecl rank_recorded_race_00593e50(void* results_arg, RecordedGridView* grid_arg,
#else
void __cdecl rank_recorded_race_00594340(void* results_arg, RecordedGridView* grid_arg,
#endif
    std::uint32_t cutoff_low_arg, std::uint32_t cutoff_high_arg, std::uint32_t mode_arg) {
    using namespace grid_detail;
    void* const volatile& results = results_arg;
    RecordedGridView* const volatile& incoming_grid = grid_arg;
    const volatile std::uint32_t& low = cutoff_low_arg;
    const volatile std::uint32_t& high = cutoff_high_arg;
    const volatile std::uint32_t& mode = mode_arg;
    const bool cached = (compare_qwords(TimeWords{low, high}, maximum_cell) & 0x4400u) == 0x4000u;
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
    if ((compare_qwords(overall, missing_cell) & 0x4400u) != 0x4000u) {
        const auto raw = time_words(overall);
        write_recorded_result_00594060(add(results, 0x1e0), overall_row, 0, raw.low, raw.high, overall_column, 0, 0, 0);
    }
    TimeWords times[48];
    std::int32_t columns[48];
    for (std::uint32_t row = 0; row < 48; ++row) { times[row] = maximum_words; columns[row] = -1; }
    for (std::int32_t row = 0; row <= last; ++row) {
        const auto column = cached ? reinterpret_cast<nr::physics::ModelLapRecords*>(grid)->lap_count_005443c0(row)
            : grid_abi::last_column_words_00543f10(grid, low, high, row);
        columns[row] = column;
        if (column > -1) times[row] = time_words(static_cast<double>(grid_abi::cell_time_00543880(grid, row, column)));
    }
    std::int32_t leader_column = -1;
    auto leader_time = missing_words;
    for (std::int32_t rank = 0; rank < count && rank < 48; ++rank) {
        std::int32_t selected = -1, selected_column = 0;
        auto best = maximum_words;
        for (std::int32_t row = 0; row <= last; ++row) {
            const auto column = columns[row];
            if (column >= selected_column && (column > selected_column || earlier(times[row], best))) {
                best = time_words(static_cast<double>(load_qword(times[row])));
                selected = row;
                selected_column = column;
            }
        }
        if (rank == 0) {
            const volatile double first = static_cast<double>(grid_abi::cell_time_00543880(incoming_grid, selected, 0));
            bool zero_average = selected_column == 0;
            if (!zero_average) {
                const auto condition = compare_qwords(first, zero_cell) & 0x4100u;
                // Ordered less-than or equal sets one of these bits; unordered sets both.
                zero_average = condition == 0x0100u || condition == 0x4000u;
            }
            auto* const output = add(results, 0x1f2);
            const long double average = zero_average
                ? load_qword(zero_cell) : (load_qword(best) - first) / selected_column;
            static_cast<volatile PackedFloat*>(output)->value = static_cast<float>(average);
            word(add(output, 4)) = selected_column;
            leader_column = selected_column;
            leader_time = best;
        }
        auto gap = static_cast<std::uint32_t>(leader_column) - static_cast<std::uint32_t>(selected_column);
        if (static_cast<std::uint8_t>(mode) == 0 && static_cast<std::int32_t>(gap) > 0 && earlier(best, leader_time)) --gap;
        const auto time_gap = time_words(static_cast<double>(grid_abi::gap_to_earliest_00543be0(incoming_grid, selected, selected_column)));
        write_recorded_result_00594060(add(results, static_cast<std::uint32_t>(rank) * 10u), selected, 0,
            time_gap.low, time_gap.high, gap, 0, 0, 0);
        columns[selected] = -1;
        times[selected] = maximum_words;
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
