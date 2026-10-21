#include "recording_grid_internal.h"
#include "menus/audio_backend_dispatch.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
using nr::physics::track_constant_006ea4b0;
using nr::physics::track_link_constant_006ed098;
using nr::physics::track_edge_constant_006ea668;
using nr2003::menus::audio_volume_scale_006ee688;
using core::ftol_006c5018;

double __thiscall RecordedGridView::cell_time_00543880(std::uint32_t row, std::uint32_t column) {
    const auto selected = row;
    const auto shift = word(this, 8);
    const auto base = word(this, 12);
    const auto offset = (selected << (shift & 31u)) + column;
    const std::uint64_t ticks = word(pointer(base + offset * 4u)) & mask;
    // ST(0) retains the native extended result without a binary64 store.
    __asm { fild qword ptr ticks
        fmul qword ptr [track_link_constant_006ed098] }
}
std::uint32_t __thiscall RecordedGridView::flag_28_005438c0(std::uint32_t row, std::uint32_t column) {
    const auto selected = row;
    const auto shift = word(this, 8);
    const auto base = word(this, 12);
    const auto offset = (selected << (shift & 31u)) + column;
    return (word(pointer(base + offset * 4u)) >> 28u) & 1u;
}
std::uint32_t __thiscall RecordedGridView::flag_31_00543920(std::uint32_t row, std::uint32_t column) {
    const auto selected = row;
    const auto shift = word(this, 8);
    const auto base = word(this, 12);
    const auto offset = (selected << (shift & 31u)) + column;
    return word(pointer(base + offset * 4u)) >> 31u;
}
void __thiscall RecordedGridView::earliest_row_00543cc0(
    std::int32_t* volatile output, std::uint32_t volatile column) {
    word(output) = 0xffffffffu;
    const auto last = last_row_00543d50();
    std::uint32_t best = mask;
    for (std::uint32_t row = 0; static_cast<std::int32_t>(row) <= last; ++row) {
        const auto shift = word(this, 8);
        const auto selected = column;
        const auto offset = (row << (shift & 31u)) + selected;
        const auto base = word(this, 12);
        const auto ticks = word(pointer(base + offset * 4u)) & mask;
        if (ticks != 0 && ticks < best && flag_28_005438c0(row, selected) == 0 &&
            flag_31_00543920(row, column) == 0) {
            best = ticks;
            word(output) = row;
        }
    }
}
std::int32_t __thiscall RecordedGridView::last_row_00543d50() {
    return grid_detail::last_row(this, maximum_low, maximum_high);
}
std::int32_t __thiscall RecordedGridView::row_count_00543d60() {
    return grid_detail::row_count(this, maximum_low, maximum_high);
}
std::int32_t __thiscall RecordedGridView::last_column_00543d70(std::uint32_t row) {
    return grid_detail::last_column(this, maximum_low, maximum_high, row);
}
std::int32_t __thiscall RecordedGridView::latest_column_00543d90(std::int32_t* output) {
    return grid_detail::latest_column(this, maximum_low, maximum_high, output);
}
double __thiscall RecordedGridView::best_interval_00543db0(
    std::uint32_t row, std::int32_t* output, std::uint32_t exclude) {
    Extended value;
    interval(this, maximum_low, maximum_high, row, output, exclude, value);
    __asm { fld tbyte ptr value }
}
double __thiscall RecordedGridView::best_overall_00543de0(std::int32_t* row, std::int32_t* column) {
    Extended value;
    overall(this, maximum_low, maximum_high, row, column, value);
    __asm { fld tbyte ptr value }
}
bool __thiscall RecordedGridView::row_available_00543e00(double volatile cutoff, std::uint32_t row) {
    const auto selected = row;
    const auto offset = selected << (word(this, 8) & 31u);
    const auto base = word(this, 12);
    if ((word(pointer(base + offset * 4u)) & 0x1fffffffu) == 0) return false;
    std::uint32_t column = 0;
    Extended value;
    grid_detail::cell_time(this, selected, column, value);
    while (at_most(compare(value, track_constant_006ea4b0))) {
        ++column;
        grid_detail::cell_time(this, selected, column, value);
    }
    return at_most(compare(value, const_cast<const double*>(&cutoff)));
}
std::int32_t __thiscall RecordedGridView::last_row_before_00543e80(double volatile cutoff) {
    auto row = word(this) - 1u;
    while (static_cast<std::int32_t>(row) >= 0) {
        const auto high = word(const_cast<const double*>(&cutoff), 4);
        const auto low = word(const_cast<const double*>(&cutoff));
        if (available(this, low, high, row)) return static_cast<std::int32_t>(row);
        --row;
    }
    return -1;
}
std::int32_t __thiscall RecordedGridView::row_count_before_00543ec0(double volatile cutoff) {
    std::uint32_t count = 0;
    std::uint32_t row = 0;
    if (static_cast<std::int32_t>(word(this)) > 0) {
        do {
            const auto high = word(const_cast<const double*>(&cutoff), 4);
            const auto low = word(const_cast<const double*>(&cutoff));
            if (available(this, low, high, row)) ++count;
            ++row;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(word(this)));
    }
    return static_cast<std::int32_t>(count);
}
std::int32_t __thiscall RecordedGridView::last_column_before_00543f10(double volatile cutoff, std::uint32_t row) {
    std::uint32_t limit;
    __asm { fld qword ptr cutoff
        fmul qword ptr [audio_volume_scale_006ee688]
        fadd qword ptr [track_edge_constant_006ea668]
        call ftol_006c5018
        mov limit, eax }
    const auto selected = row;
    const auto shift = word(this, 8);
    const auto base = word(this, 12);
    const auto row_offset = selected << (shift & 31u);
    word(const_cast<const double*>(&cutoff)) = limit;
    const auto first = word(pointer(base + row_offset * 4u));
    if ((first & 0x1fffffffu) == 0 || (first & mask) > limit) return -1;
    auto high = word(this, 4);
    std::uint32_t low = 0;
    if (static_cast<std::int32_t>(high) > 1) {
        do {
            const auto middle = static_cast<std::uint32_t>(static_cast<std::int32_t>(high + low) / 2);
            const auto value = word(pointer(base + (row_offset + middle) * 4u));
            if ((value & 0x1fffffffu) != 0 && (value & mask) <= limit) low = middle;
            else high = middle;
        } while (static_cast<std::int32_t>(low + 1u) < static_cast<std::int32_t>(high));
    }
    if (static_cast<std::int32_t>(low) >= 0) {
        auto cell = base + (row_offset + low) * 4u;
        do {
            const auto ticks = word(pointer(cell)) & mask;
            if (ticks != 0 && ticks <= limit) break;
            --low;
            cell -= 4u;
        } while (static_cast<std::int32_t>(low) >= 0);
    }
    return static_cast<std::int32_t>(low);
}
std::int32_t __thiscall RecordedGridView::latest_column_before_00543fd0(
    double volatile cutoff, std::int32_t* volatile output) {
    word(output) = 0xffffffffu;
    std::int32_t latest = -1;
    const auto last = last_row_00543d50();
    for (std::uint32_t row = 0; static_cast<std::int32_t>(row) <= last; ++row) {
        const auto high = word(const_cast<const double*>(&cutoff), 4);
        const auto low = word(const_cast<const double*>(&cutoff));
        const auto selected = grid_detail::last_column(this, low, high, row);
        if (selected > latest) {
            latest = selected;
            word(output) = row;
        }
    }
    return latest;
}
double __thiscall RecordedGridView::best_interval_before_00544030(
    double volatile cutoff, std::uint32_t volatile row, std::int32_t* volatile output,
    std::uint32_t volatile exclude) {
    auto* initial_output = output;
    const auto low = word(const_cast<const double*>(&cutoff));
    auto current_row = row;
    const auto high = word(const_cast<const double*>(&cutoff), 4);
    word(initial_output) = 0xffffffffu;
    const auto last = grid_detail::last_column(this, low, high, current_row);
    if (last < 1) return -1.0;
    const auto first_offset = current_row << (word(this, 8) & 31u);
    const auto first_base = word(this, 12);
    word(const_cast<const double*>(&cutoff)) = word(pointer(first_base + first_offset * 4u)) & mask;
    std::uint32_t best = mask;
    for (std::uint32_t column = 1; static_cast<std::int32_t>(column) <= last; ++column) {
        const auto offset = (current_row << (word(this, 8) & 31u)) + column;
        const auto base = word(this, 12);
        const auto ticks = word(pointer(base + offset * 4u)) & mask;
        const auto previous = word(const_cast<const double*>(&cutoff));
        if (ticks != 0 && previous != 0 && ticks - previous < best) {
            if (flag_28_005438c0(current_row, column) == 0 &&
                (static_cast<std::uint8_t>(exclude) == 0 || flag_31_00543920(row, column) == 0)) {
                best = ticks - previous;
                word(output) = column;
            }
            current_row = row;
        }
        word(const_cast<const double*>(&cutoff)) = ticks;
    }
    if (word(output) == 0xffffffffu) return -1.0;
    word(const_cast<const double*>(&cutoff)) = best;
    word(const_cast<const double*>(&cutoff), 4) = 0;
    __asm { fild qword ptr cutoff
        fmul qword ptr [track_link_constant_006ed098] }
}
double __thiscall RecordedGridView::best_overall_before_00544150(
    double volatile cutoff, std::int32_t* volatile row, std::int32_t* volatile column) {
    auto* initial_row = row;
    const auto initial_high = word(const_cast<const double*>(&cutoff), 4);
    auto* initial_column = column;
    word(initial_row) = 0xffffffffu;
    const auto initial_low = word(const_cast<const double*>(&cutoff));
    word(initial_column) = 0xffffffffu;
    const auto last = grid_detail::last_row(this, initial_low, initial_high);
    if (last < 0) return -1.0;
    double best;
    word(&best) = maximum_low;
    word(&best, 4) = maximum_high;
    for (std::uint32_t selected = 0; static_cast<std::int32_t>(selected) <= last; ++selected) {
        const auto high = word(const_cast<const double*>(&cutoff), 4);
        const auto low = word(const_cast<const double*>(&cutoff));
        std::int32_t selected_column;
        Extended value;
        interval(this, low, high, selected, &selected_column, 1, value);
        if ((compare(value, track_constant_006ea4b0) & 0x4100u) == 0 &&
            (compare(value, &best) & 0x0500u) == 0x0100u) {
            auto* row_output = row;
            auto* column_output = column;
            const auto result_column = selected_column;
            __asm { fld tbyte ptr value
                fstp qword ptr best }
            word(row_output) = selected;
            word(column_output) = static_cast<std::uint32_t>(result_column);
        }
    }
    if (word(row) == 0xffffffffu) return -1.0;
    return best;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
