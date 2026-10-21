#include "recording_grid_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
double __thiscall RecordedGridView::cached_best_interval_005443f0(std::uint32_t row, std::int32_t* output) {
    using namespace grid_detail;
    auto* original = this;
    const auto offset = row << 4u;
    const auto initial = word(original, 0x10);
    word(output) = word(pointer(initial + offset + 4u));
    const auto base = word(original, 0x10);
    const auto value = base + offset + 8u;
    __asm { mov eax, value
        fld qword ptr [eax] }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
