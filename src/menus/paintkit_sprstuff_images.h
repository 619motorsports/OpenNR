#pragma once

#include "paintkit_sprstuff_pixels.h"

namespace nr2003::paintkit::sprstuff {

// 8972. Name is a FileTool string handle. Developer data starts with a word count.
Word writeImage(Host* host, Word name, Word id, Word mode, Int quality, const Word* developerData);

// 8973 passes no developer data. 8974 uses the first word as input capacity
// and returns the required word count there when a TGA supplies an MA field.
Word readImage(Host* host, Word name, Word id, Word* format, Word* error, Word* developerData);

// 10010C40. Returns the native format tag, or zero if no header matches.
Word probeImage(const Byte* data, Word bytes, Word* width, Word* height);

} // namespace nr2003::paintkit::sprstuff
