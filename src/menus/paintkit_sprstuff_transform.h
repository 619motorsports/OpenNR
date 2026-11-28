#pragma once

#include "paintkit_sprstuff_pixels.h"

namespace nr2003::paintkit::sprstuff {

Int reflectTurn(Host* host, Word destination, Word source, bool reflectX, bool reflectY, Int turns);
// With destination zero, replaces the six input floats with bounds information.
Int affineTransform(Host* host, Word destination, Word source, float* matrix);

} // namespace nr2003::paintkit::sprstuff
