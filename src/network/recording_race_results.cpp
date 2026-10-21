#include "recording_results.h"
#include "recording_grid_internal.h"
#include "physics/model_wear.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace race_result_detail {
struct Pair { std::uint32_t low, high; };
std::uint16_t compare(const void* left, const void* right) {
    std::uint16_t status;
    __asm { mov eax, left
        mov ecx, right
        fld qword ptr [eax]
        fcomp qword ptr [ecx]
        fnstsw ax
        mov status, ax }
    return status;
}
bool less(std::uint16_t status) { return (status & 0x0500u) == 0x0100u; }
}
// NR2003.exe 00594340, 867 bytes. Reload the native incoming words at each provider boundary.
void __cdecl rank_recorded_race_00594340(void*, RecordedGridView*, std::uint32_t, std::uint32_t, std::uint32_t) {
    using namespace grid_detail;
    using namespace race_result_detail;
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const Pair maximum{maximum_low, maximum_high};
    const Pair missing{0, 0xbff00000u};
    const auto cached = (race_result_detail::compare(const_cast<const std::uint32_t*>(incoming + 2), &maximum) & 0x4400u) == 0x4000u;
    reset_recorded_results_00593fc0(pointer(incoming[0]));
    std::int32_t last, count;
    auto* grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
    auto cutoff_low = incoming[2];
    auto cutoff_high = incoming[3];
    if (cached) {
        last = grid->cached_last_row_005443a0();
        count = grid->cached_row_count_005443b0();
        cutoff_low = incoming[2];
        cutoff_high = incoming[3];
    } else {
        last = grid_detail::last_row(grid, cutoff_low, cutoff_high);
        count = grid_detail::row_count(grid, cutoff_low, cutoff_high);
    }
    if (count < 1) return;
    Pair overall;
    std::int32_t overall_row, overall_column;
    if (cached) {
        __asm { lea eax, overall_column
            push eax
            lea eax, overall_row
            push eax
            mov ecx, grid
            call RecordedGridView::cached_best_overall_00544410
            fstp qword ptr overall }
    } else {
        __asm { lea eax, overall_column
            push eax
            lea eax, overall_row
            push eax
            push cutoff_high
            push cutoff_low
            mov ecx, grid
            call RecordedGridView::best_overall_before_00544150
            fstp qword ptr overall }
    }
    if ((race_result_detail::compare(&overall, &missing) & 0x4400u) != 0x4000u)
        write_recorded_result_00594060(add(pointer(incoming[0]), 0x1e0), overall_row, 0,
            overall.low, overall.high, overall_column, 0, 0, 0);
    Pair times[48];
    std::int32_t columns[48];
    for (std::uint32_t row = 0; row < 48; ++row) { times[row] = maximum; columns[row] = -1; }
    for (std::int32_t row = 0; row <= last; ++row) {
        const auto column = cached ? reinterpret_cast<nr::physics::ModelLapRecords*>(grid)->lap_count_005443c0(row)
            : grid_detail::last_column(grid, incoming[2], incoming[3], row);
        columns[row] = column;
        if (column > -1) {
            auto* output = &times[row];
            __asm { push column
                push row
                mov ecx, grid
                call RecordedGridView::cell_time_00543880
                mov eax, output
                fstp qword ptr [eax] }
        }
    }
    std::int32_t leader_column = -1;
    Pair leader_time = missing;
    for (std::int32_t rank = 0; rank < count && rank < 48; ++rank) {
        std::int32_t selected = -1, selected_column = 0;
        Pair best = maximum;
        for (std::int32_t row = 0; row <= last; ++row) {
            const auto column = columns[row];
            if (column >= selected_column && (column > selected_column || less(race_result_detail::compare(&times[row], &best)))) {
                // Native FLD/FSTP64 quiets the selected sample before later arithmetic.
                auto* sample = &times[row];
                __asm { mov eax, sample
                    fld qword ptr [eax]
                    fstp qword ptr best }
                selected = row;
                selected_column = column;
            }
        }
        if (rank == 0) {
            Pair first;
            auto* live_grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
            __asm { push 0
                push selected
                mov ecx, live_grid
                call RecordedGridView::cell_time_00543880
                fstp qword ptr first }
            bool zero_average = selected_column == 0;
            if (!zero_average) {
                const auto status = race_result_detail::compare(&first, nr::physics::track_constant_006ea4b0);
                zero_average = (status & 0x4100u) == 0x0100u || (status & 0x4100u) == 0x4000u;
            }
            auto* output = add(pointer(incoming[0]), 0x1f2);
            if (zero_average) {
                __asm { fld qword ptr [nr::physics::track_constant_006ea4b0]
                    mov eax, output
                    fstp dword ptr [eax] }
            } else {
                __asm { fld qword ptr best
                    fsub qword ptr first
                    fidiv selected_column
                    mov eax, output
                    fstp dword ptr [eax] }
            }
            word(add(output, 4)) = selected_column;
            leader_column = selected_column;
            leader_time = best;
        }
        auto gap = static_cast<std::uint32_t>(leader_column) - static_cast<std::uint32_t>(selected_column);
        if (static_cast<std::uint8_t>(incoming[4]) == 0 && static_cast<std::int32_t>(gap) > 0 && less(race_result_detail::compare(&best, &leader_time))) --gap;
        Pair time_gap;
        auto* live_grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
        __asm { push selected_column
            push selected
            mov ecx, live_grid
            call RecordedGridView::gap_to_earliest_00543be0
            fstp qword ptr time_gap }
        write_recorded_result_00594060(add(pointer(incoming[0]), static_cast<std::uint32_t>(rank) * 10u), selected, 0,
            time_gap.low, time_gap.high, gap, 0, 0, 0);
        columns[selected] = -1;
        times[selected] = maximum;
    }
    for (auto& column : columns) column = 0;
    for (std::int32_t column = 1; column <= leader_column; ++column) {
        std::int32_t row;
        reinterpret_cast<RecordedGridView*>(incoming[1])->cached_column_leader_00544430(&row, column);
        if (row != -1) ++columns[row];
    }
    auto* output = pointer(incoming[0]);
    for (std::uint32_t row = 0; row < 48; ++row) {
        const auto identity = recording_byte(address(output) + row * 10u + 9u);
        if (identity != 0xffu) {
            auto* packed = add(output, row * 10u + 4u);
            const auto old = word(packed);
            word(packed) = (((static_cast<std::uint32_t>(columns[identity]) << 10u) ^ old) & 0xffc00u) ^ old;
        }
    }
    const auto field = reinterpret_cast<RecordedGridView*>(incoming[1])->cached_field38_00544450();
    word(output, 0x202) = field;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
