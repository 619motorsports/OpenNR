#include "recording_grid_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// Main 005443F0..0054440F. The output store can redirect the final double load.
__declspec(noinline) double __thiscall RecordedGridView::cached_best_interval_005443f0(std::uint32_t row, std::int32_t* output) {
    using Word = std::uint32_t;
    const Word object = reinterpret_cast<Word>(this);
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
