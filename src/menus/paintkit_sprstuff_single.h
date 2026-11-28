#pragma once

#include "paintkit_sprstuff_pixels.h"

namespace nr2003::paintkit::sprstuff {

struct SingleRaster {
    Word destination;
    Int x, y, width, height;
    Word red, green, blue, alpha, channels;
    Word mask;
    Int mask_x, mask_y;
    Word mode;
    Int setting;
};

void rasterSingle(Host* const& host, SingleRaster request);

} // namespace nr2003::paintkit::sprstuff
