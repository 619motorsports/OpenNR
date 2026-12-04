#pragma once

#include "paintkit_sprstuff_pixels.h"

namespace nr2003::paintkit::sprstuff {

struct ModeRasterWork {
    Host* const& host;
    const Word* first;
    const Word* second;
    Word* target;
    Int first_stride, second_stride, target_stride;
    Int width, height;
    Word target_id, channels, options, strength;
    const Word* data;
    Int first_alpha, second_alpha, target_alpha;
};

void dissolveRaster(ModeRasterWork& work);
void rasterMode(Host* const& host, const Word* words);

} // namespace nr2003::paintkit::sprstuff
