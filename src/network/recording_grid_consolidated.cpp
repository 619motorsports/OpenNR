#include "../platform/ptr32.h"
#include "recording_grid_internal.h"
#include "menus/audio_backend_dispatch.h"
#include <intrin.h>
#include "physics/model_wear.h"
#include "physics/model_lap_discovery_value.h"

// === src/network/recording_grid_queries.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
using nr::physics::track_constant_006ea4b0;
using nr::physics::track_link_constant_006ed098;
using nr::physics::track_edge_constant_006ea668;
using nr2003::menus::audio_volume_scale_006ee688;
using core::_ftol;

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
    const auto limit = static_cast<std::uint32_t>(
        static_cast<std::int64_t>(cutoff * read_double(&audio_volume_scale_006ee688) + read_double(track_edge_constant_006ea668)));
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
    return static_cast<double>(static_cast<std::int64_t>(best)) * read_double(track_link_constant_006ed098);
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
            best = value.value;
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/recording_grid_cache.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;

void __thiscall RecordedGridView::reset_column_00544220(std::uint32_t column) {
    const auto base = word(this, 0x14);
    word(pointer(base + column * 4u)) = 0xffffffffu;
}
void __thiscall RecordedGridView::reset_00544240() {
    const auto initial_rows = word(this);
    word(this, 0x18) = 0;
    word(this, 0x1c) = 0xffffffffu;
    word(this, 0x20) = 0xffffffffu;
    word(this, 0x24) = 0xffffffffu;
    word(this, 0x28) = 0xffffffffu;
    word(this, 0x2c) = 0xffffffffu;
    word(this, 0x30) = 0;
    word(this, 0x34) = 0xbff00000u;
    std::uint32_t row = 0, offset = 0;
    if (static_cast<std::int32_t>(initial_rows) > 0) {
        do {
            word(pointer(word(this, 0x10) + offset)) = 0xffffffffu;
            word(pointer(word(this, 0x10) + offset + 4u)) = 0xffffffffu;
            const auto base = word(this, 0x10);
            word(pointer(base + offset + 8u)) = 0;
            word(pointer(base + offset + 12u)) = 0xbff00000u;
            ++row;
            offset += 16u;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(word(this)));
    }
    std::uint32_t column = 0;
    if (static_cast<std::int32_t>(word(this, 4)) > 0) {
        do { reset_column_00544220(column++); }
        while (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(word(this, 4)));
    }
    word(this, 0x38) = 0xffffffffu;
    word(this, 0x3c) = 0xffffffffu;
    word(this, 0x40) = 0xffffffffu;
}

// Main 00543410 / Server 00542F20 clear the cells before rebuilding the cache.
void __thiscall RecordedGridView::clear_00543410() {
    auto* base = reinterpret_cast<std::uint8_t*>(this);
    const auto rows = recording_word(base + 4u);
    const auto output = recording_word(base + 12u);
    const auto columns = recording_word(base);
    const auto words = (rows * columns) & 0x3fffffffu;
    for (std::uint32_t index = 0; index != words; ++index)
        recording_word(reinterpret_cast<void*>(output + index * 4u)) = 0;
    reset_00544240();
    recompute_005442c0();
}

// Main 00593FC0 / Server 00593AD0 reset the same packed result layout.
void __cdecl reset_recorded_results_00593fc0(void* results) {
    auto* base = static_cast<std::uint8_t*>(results);
    recording_word(base + 0x1eau) = 0xffffffffu;
    recording_word(base + 0x1eeu) = 0;
    for (std::uint32_t index = 0; index != 48; ++index) {
        auto* row = base + index * 10u;
        recording_byte(reinterpret_cast<std::uintptr_t>(row + 9u)) = 0xff;
        recording_byte(reinterpret_cast<std::uintptr_t>(row + 8u)) = 0;
        recording_word(row) = 0xbf800000;
        recording_word(row + 4u) = 0;
    }
    recording_word(base + 0x1e0u) = 0xbf800000;
    recording_word(base + 0x1f2u) = 0xbf800000;
    recording_byte(reinterpret_cast<std::uintptr_t>(base + 0x1e9u)) = 0xff;
    recording_byte(reinterpret_cast<std::uintptr_t>(base + 0x1e8u)) = 0;
    recording_word(base + 0x1e4u) = 0;
    recording_word(base + 0x1f6u) = 0xffffffffu;
    recording_word(base + 0x1fau) = 0;
    recording_word(base + 0x1feu) = 0;
    recording_word(base + 0x202u) = 0;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/recording_grid_cached.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// Main 005443F0..0054440F. The output store can redirect the final double load.
__declspec(noinline) double __thiscall RecordedGridView::cached_best_interval_005443f0(std::uint32_t row, std::int32_t* output) {
    using Word = std::uint32_t;
    const Word object = nr::platform::ptr_to_u32(this);
    const Word selected_row = row;
    const Word initial = *reinterpret_cast<const volatile Word*>(object + 0x10u);
    const Word offset = selected_row << 4u;
    auto* const destination = output;
    const Word selected = *reinterpret_cast<const volatile Word*>(initial + offset + 4u);
    *reinterpret_cast<volatile Word*>(destination) = selected;
    const Word base = *reinterpret_cast<const volatile Word*>(object + 0x10u);
    return *reinterpret_cast<const volatile double*>(base + offset + 8u);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/recording_grid_copy.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// NR2003.exe 00543470, 142 bytes. The first public word becomes the live column limit after clear.
void __thiscall RecordedGridView::copy_rows_00543470(RecordedGridView*, std::uint32_t) {
    using namespace grid_detail;
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = this;
    original->clear_00543410();
    auto* source = pointer(incoming[0]);
    const auto first_row = incoming[1];
    const auto target_rows = word(original);
    const auto remaining = word(source) - first_row;
    const auto rows = static_cast<std::int32_t>(target_rows) < static_cast<std::int32_t>(remaining) ? target_rows : remaining;
    const auto source_columns = word(source, 4);
    const auto target_columns = word(original, 4);
    auto columns = static_cast<std::int32_t>(target_columns) < static_cast<std::int32_t>(source_columns) ? target_columns : source_columns;
    incoming[0] = columns;
    for (std::uint32_t row = 0; static_cast<std::int32_t>(row) < static_cast<std::int32_t>(rows); ++row) {
        for (std::uint32_t column = 0; static_cast<std::int32_t>(column) < static_cast<std::int32_t>(columns); ++column) {
            const auto source_row = incoming[1] + row;
            const auto source_shift = word(source, 8);
            const auto source_base = word(source, 12);
            const auto source_index = (source_row << (source_shift & 31u)) + column;
            const auto value = word(pointer(source_base + source_index * 4u));
            const auto target_shift = word(original, 8);
            const auto target_base = word(original, 12);
            const auto target_index = (row << (target_shift & 31u)) + column;
            word(pointer(target_base + target_index * 4u)) = value;
            columns = incoming[0];
        }
    }
    original->reset_00544240();
    original->recompute_005442c0();
}

// 00543500. Equal row stamps leave the row and its cached data unchanged.
void __thiscall RecordedGridView::merge_rows_00543500(RecordedGridView* source) {
    using namespace grid_detail;
    if (!source) return;
    std::uint32_t column_row;
    const auto latest = nr::physics::read_model_lap_value_005443e0(source, nullptr, &column_row);
    const auto source_columns = static_cast<std::int32_t>(latest + 1u);
    const auto target_columns = static_cast<std::int32_t>(word(this, 4));
    const auto columns = source_columns < target_columns ? source_columns : target_columns;
    auto* const incoming = reinterpret_cast<nr::physics::ModelLapRecords*>(source);
    auto* const current = reinterpret_cast<nr::physics::ModelLapRecords*>(this);
    bool changed = false;
    for (std::int32_t row = 0; row <= source->cached_last_row_005443a0(); ++row) {
        const auto stamp = incoming->lap_count_005443c0(row);
        if (stamp == current->lap_count_005443c0(row)) continue;
        for (std::int32_t column = 0; column < columns; ++column) {
            const auto source_cell = (std::uint32_t(row) << (word(source, 8) & 31)) + column;
            const auto value = word(pointer(word(source, 0x0c)), source_cell * 4);
            const auto target_cell = (std::uint32_t(row) << (word(this, 8) & 31)) + column;
            word(pointer(word(this, 0x0c)), target_cell * 4) = value;
        }
        const auto offset = std::uint32_t(row) * 16;
        const auto* from = pointer(word(source, 0x10) + offset);
        auto* to = pointer(word(this, 0x10) + offset);
        for (unsigned field = 0; field < 16; field += 4) word(to, field) = word(from, field);
        changed = true;
    }
    if (!changed) return;
    for (std::int32_t column = 0; column < columns; ++column) {
        const auto* from = pointer(word(source, 0x14));
        auto* to = pointer(word(this, 0x14));
        word(to, column * 4) = word(from, column * 4);
    }
    for (unsigned field = 0x18; field <= 0x40; field += 4) word(this, field) = word(source, field);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/recording_grid_initialize.cpp ===
namespace nr2003::network {
// Main 005433C0 / Server 00542ED0. Keep native argument access order and let Server link without Main's grid copies and caches.
__declspec(noinline) RecordedGridView* __thiscall RecordedGridView::initialize_005433c0(
    void*, void*, void*, std::int32_t, std::int32_t) {
    auto* home = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* output = reinterpret_cast<volatile std::uint32_t*>(this);
    const auto rows = home[0];
    const auto columns = home[1];
    output[3] = rows;
    output[5] = home[2];
    auto count = static_cast<std::int32_t>(home[4]);
    output[4] = columns;
    output[0] = home[3];
    output[1] = static_cast<std::uint32_t>(count);
    output[2] = 0;
    if (count > 1) {
        std::uint32_t depth = 0;
        do {
            ++depth;
            count /= 2;
        } while (count > 1);
        output[2] = depth;
    }
    return this;
}
}
