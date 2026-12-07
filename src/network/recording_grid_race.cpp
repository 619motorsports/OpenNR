#include "../platform/ptr32.h"
#include "recording_grid_internal.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
using nr::physics::track_constant_006ea4b0;

// NR2003.exe 00543AC0, 132 bytes.
double __thiscall RecordedGridView::earliest_time_00543ac0(std::int32_t* output_row, std::uint32_t column) {
    word(output_row) = 0xffffffffu;
    const auto last = last_row_00543d50();
    const double maximum = pack_cutoff(maximum_low, maximum_high);
    double best = maximum;
    const double zero = read_double(track_constant_006ea4b0);
    for (std::int32_t row = 0; row <= last; ++row) {
        const double sample = cell_time_00543880(row, column);
        if (sample > zero && sample < best) {
            best = sample;
            word(output_row) = static_cast<std::uint32_t>(row);
        }
    }
    if (last < 0 || !(best < maximum)) {
        return -1.0;
    }
    return best;
}
// NR2003.exe 00543BE0, 78 bytes.
double __thiscall RecordedGridView::gap_to_earliest_00543be0(std::uint32_t row, std::uint32_t column) {
    const double stored = cell_time_00543880(row, column);
    if (stored <= read_double(track_constant_006ea4b0)) {
        return -1.0;
    }
    std::int32_t earliest_row = 0;
    return stored - earliest_time_00543ac0(&earliest_row, column);
}
// NR2003.exe 005443A0/005443B0/00544410/00544430/00544450, 4/4/24/19/4 bytes.
std::int32_t __thiscall RecordedGridView::cached_last_row_005443a0() { return word(this, 0x1c); }
std::int32_t __thiscall RecordedGridView::cached_row_count_005443b0() { return word(this, 0x18); }
// Main 00544410..00544427. Keep both late output-home reads before the double load.
__declspec(noinline) double __thiscall RecordedGridView::cached_best_overall_00544410(std::int32_t*, std::int32_t*) {
    using Word = std::uint32_t;
    auto* incoming = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = nr::platform::ptr_to_u32(this);
    const Word row = incoming[0];
    const Word row_value = *reinterpret_cast<const volatile Word*>(object + 0x2Cu);
    *reinterpret_cast<volatile Word*>(row) = row_value;
    const Word column = incoming[1];
    const Word column_value = *reinterpret_cast<const volatile Word*>(object + 0x28u);
    *reinterpret_cast<volatile Word*>(column) = column_value;
    return *reinterpret_cast<const volatile double*>(object + 0x30u);
}
void __thiscall RecordedGridView::cached_column_leader_00544430(std::int32_t* output, std::uint32_t column) {
    const auto base = word(this, 0x14);
    const auto value = word(pointer(base + column * 4u));
    word(output) = value;
}
std::uint32_t __thiscall RecordedGridView::cached_field38_00544450() { return word(this, 0x38); }
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
