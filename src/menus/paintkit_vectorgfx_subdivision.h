#pragma once

#include "paintkit_vectorgfx_geometry.h"

#include <vector>

namespace nr2003::paintkit::vectorgfx {

using SubdividedCurves = std::vector<std::unique_ptr<PolylineShape>>;

// Append owned curves in path order. A two-point segment adds nothing.
// Pass a squared threshold and inputs that terminate without a recursion limit.
// Neither the input nor the output has the native list or shape table layout.
void appendSubdividedCurves(const PolylineShape& shape, float squared_threshold,
                            SubdividedCurves& output);

} // namespace nr2003::paintkit::vectorgfx
