#pragma once

#include "paintkit_sprstuff_pixels.h"

namespace nr2003::paintkit::sprstuff {

void channelRaster(Host* host, Word source, Word destination, Int red, Int green, Int blue,
                   Int alpha, Word flags, Int x, Int y, Int mode, Int tolerance,
                   Int* left, Int* top, Int patternCount, const Word* pattern);

} // namespace nr2003::paintkit::sprstuff
