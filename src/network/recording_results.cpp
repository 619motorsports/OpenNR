#include "recording_results.h"
#include "recording_grid_internal.h"
#include "physics/model_wear.h"

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error Recorded result ranking requires the Clang i386 x87 compiler rule.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::network {
namespace {
struct TimeWords { std::uint32_t low, high; };
static_assert(sizeof(TimeWords) == 8);
constexpr TimeWords maximum{grid_detail::maximum_low, grid_detail::maximum_high};
constexpr TimeWords missing{0, 0xbff00000u}; // -1.0 in binary64
constexpr int row_count = 48;
constexpr int record_size = 10;

template <class T>
struct [[gnu::packed, gnu::may_alias]] Field { T value; };

template <class T>
volatile Field<T>* field(std::uintptr_t base, std::uint32_t offset = 0) {
    return reinterpret_cast<volatile Field<T>*>(base + offset);
}

bool earlier(const TimeWords& left, const TimeWords& right) {
    return (grid_abi::compare_time(left, right) & 0x0500u) == 0x0100u;
}
template<class T>
T live(const T& slot) { return static_cast<const volatile T&>(slot); }
}

// NR2003.exe 00594060, 97 bytes. Read later fields after the native public-word alias stores.
__declspec(noinline) void __cdecl write_recorded_result_00594060(void* output_arg, std::uint32_t identity_arg,
    std::uint32_t state_arg, std::uint32_t time_low, std::uint32_t time_high, std::uint32_t first_arg,
    std::uint32_t second_arg, std::uint32_t third_arg, std::uint32_t fourth_arg) {
    const auto output = reinterpret_cast<std::uintptr_t>(live(output_arg));
    const auto identity = static_cast<std::uint8_t>(live(identity_arg));
    const auto state = static_cast<std::uint8_t>(live(state_arg));
    const auto first = live(first_arg);
    field<std::uint8_t>(output, 9)->value = identity;
    // The native load precedes the state store even though all its bits are replaced.
    [[maybe_unused]] const auto packed = field<std::uint32_t>(output, 4)->value;
    field<std::uint8_t>(output, 8)->value = state;
    const auto third = live(third_arg);
    const auto second = live(second_arg);
    const TimeWords raw_time{live(time_low), live(time_high)};
    const long double time = field<double>(reinterpret_cast<std::uintptr_t>(&raw_time))->value;
    const auto fourth = live(fourth_arg);
    field<float>(output)->value = static_cast<float>(time);
    field<std::uint32_t>(output, 4)->value =
        (first & 0x3ffu) | ((second & 0x3ffu) << 10u) | ((third & 0x3fu) << 20u) | (fourth << 26u);
}
// NR2003.exe 00594100, 76 bytes.
__declspec(noinline) void __cdecl mirror_recorded_result_00594100(void* results) {
    const auto original = reinterpret_cast<std::uintptr_t>(results);
    const auto packed = field<std::uint32_t>(original, 4)->value;
    const long double sample = field<float>(original)->value;
    const auto state = field<std::uint8_t>(original, 8)->value;
    TimeWords time;
    field<double>(reinterpret_cast<std::uintptr_t>(&time))->value = static_cast<double>(sample);
    const auto identity = field<std::uint8_t>(original, 9)->value;
    write_recorded_result_00594060(reinterpret_cast<void*>(original + row_count * record_size),
        identity, state, time.low, time.high, packed & 0x3ffu, (packed >> 10u) & 0x3ffu,
        (packed >> 20u) & 0x3fu, packed >> 26u);
}
// NR2003.exe 00594150, 487 bytes. Modes outside zero and one retain unspecified native private-array contents.
__declspec(noinline) void __cdecl rank_recorded_best_00594150(void* results_arg, RecordedGridView* grid_arg,
    std::uint32_t low_arg, std::uint32_t high_arg, std::uint32_t mode_arg, std::int32_t minimum_arg) {
    const TimeWords cutoff{live(low_arg), live(high_arg)};
    const bool cached = grid_abi::equal_time(cutoff, maximum);
    reset_recorded_results_00593fc0(live(results_arg));
    auto* const grid = live(grid_arg);
    struct alignas(8) {
        TimeWords times[row_count];
        std::int32_t columns[row_count];
    } samples;
    static_assert(sizeof(samples) == 0x240);
    // Invalid modes leave these stack slots untouched, not initialized to the sentinel.
    // Tell the compiler the slots can hold bytes without making any machine stores.
    __asm__ volatile("" : "=m"(samples));
    auto& times = samples.times;
    auto& columns = samples.columns;
    for (std::int32_t row = 0; row < row_count; ++row) {
        const auto mode = live(mode_arg);
        if (mode == 1) {
            *static_cast<volatile std::int32_t*>(&columns[row]) = 0;
            std::int32_t last;
            if (cached) {
                last = reinterpret_cast<nr::physics::ModelLapRecords*>(grid)->lap_count_005443c0(row);
            } else {
                const auto high = live(high_arg);
                const auto low = live(low_arg);
                last = grid_abi::last_column_words_00543f10(grid, low, high, row);
            }
            const auto minimum = live(minimum_arg);
            if (last < minimum) {
                times[row] = maximum;
            } else {
                // Only the first cell return is rounded before the subtraction.
                const volatile double final_time = static_cast<double>(
                    grid_abi::cell_time_00543880(grid, row, static_cast<std::uint32_t>(minimum)));
                const auto initial_time = grid_abi::cell_time_00543880(grid, row, 0);
                const long double elapsed = final_time - initial_time;
                const auto rate = live(minimum_arg);
                field<double>(reinterpret_cast<std::uintptr_t>(&times[row]))->value =
                    static_cast<double>(elapsed / rate);
            }
        } else if (mode == 0) {
            long double interval;
            if (cached) {
                interval = grid_abi::cached_best_interval_005443f0(grid, row, &columns[row]);
            } else {
                const auto high = live(high_arg);
                const auto low = live(low_arg);
                interval = grid_abi::best_interval_words_00544030(grid, low, high, row, &columns[row], 1);
            }
            field<double>(reinterpret_cast<std::uintptr_t>(&times[row]))->value = static_cast<double>(interval);
            if (times[row].low == missing.low && times[row].high == missing.high) times[row] = maximum;
        }
    }
    std::int32_t last_row = -1;
    std::int32_t valid = 0;
    for (std::int32_t row = 0; row < row_count; ++row) {
        if (earlier(times[row], maximum)) {
            last_row = row;
            ++valid;
        }
    }
    if (valid < 1) return;
    auto output_address = reinterpret_cast<std::uintptr_t>(live(results_arg));
    for (std::int32_t rank = 0; rank < valid && rank < row_count; ++rank) {
        std::int32_t selected = -1;
        TimeWords best = maximum;
        for (std::int32_t row = 0; row <= last_row; ++row) {
            if (earlier(times[row], best)) {
                best = times[row];
                selected = row;
            }
        }
        const auto column = columns[selected];
        write_recorded_result_00594060(reinterpret_cast<void*>(output_address), selected, 0,
            best.low, best.high, column, 0, 0, 0);
        output_address += record_size;
        times[selected] = maximum;
    }
    mirror_recorded_result_00594100(live(results_arg));
}
}
