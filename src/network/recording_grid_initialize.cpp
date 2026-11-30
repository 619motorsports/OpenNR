#include "recording_grid_internal.h"
#include <intrin.h>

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
