#pragma once
#include "../platform/msvc_alias.h"

#include "paintkit_sprstuff_pixels.h"

namespace nr2003::paintkit::sprstuff {

// The 16 normalized words of 1001DAE0, in native order. Zero destination
// extents inherit the source extents. Zero source extents use the full bitmap.
struct PairRaster {
    Word destination, source;
    Int destinationX, destinationY, destinationWidth, destinationHeight;
    Int sourceX, sourceY, sourceWidth, sourceHeight;
    // Low nibble enables alpha. The next three nibbles select B, G, and R
    // separately for operations 11–12 and together for operations 1–6.
    Word channelsAndFlags, mask;
    Int maskX, maskY;
    // 0 defaults to source-over (1). Other operations: copy (2), add (3),
    // subtract (4), maximum (5), minimum (6), RGB to alpha (11), alpha to RGB (12).
    Word operation;
    // Direct unmasked over/copy threshold. Positive selects >=; negative
    // selects values strictly below its magnitude. Zero disables the test.
    Int alphaThreshold;
};

NR_ASSERT_LAYOUT_32((sizeof(PairRaster) == 16 * sizeof(Word)), "");

Int rasterPair(Host* host, PairRaster request);

// 1001ECE0 replaces the destination coordinates with one entry from each array.
Int rasterPairArray(Host* host, PairRaster request, const Int* destinationXs,
                    const Int* destinationYs, Int count);

} // namespace nr2003::paintkit::sprstuff
