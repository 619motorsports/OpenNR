#include "recording_grid_internal.h"
#include <intrin.h>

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
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
