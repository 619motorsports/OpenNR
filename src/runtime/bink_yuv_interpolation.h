#pragma once

#include <cstdint>

namespace bink {

// The common blitters use wrapped x86 byte addresses for their row cursors.
struct YuvInterpolationPair {
    std::uint32_t dst0, dst1, y0, y1, u, v, a0, a1;
};

std::uint32_t& packed_yuv_prefix_history(bool uyvy, bool doubleX, bool neutral, bool mmx);
std::uint32_t& rgb_yuv_prefix_history(std::uint32_t descriptor, bool doubleX, bool neutral, bool mmx);

void rgb_interpolation_bulk(std::uint32_t descriptor, YuvInterpolationPair& rows, std::uint32_t width,
                            bool doubleX, bool neutral, bool mmx, bool oddPhase);

} // namespace bink
