#include "recording_grid_internal.h"
#include <intrin.h>
#include "physics/model_wear.h"
#include "physics/model_lap_discovery_value.h"

namespace nr2003::network {
// 005433C0. Keep the live argument words in native read and write order.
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
