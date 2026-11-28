#pragma once

#include "paintkit_play50_unicode.h"

namespace nr2003::paintkit::play50 {

struct UnicodeGlyphSurface {
    // Direct little-endian AARRGGBB pixels, exactly width * 4 bytes per row.
    std::byte* pixels;
    std::int32_t width;
    std::int32_t height;
};

enum class UnicodeGlyphDrawStatus {
    composited,
    clippedOut,
    invalidSurface,
    invalidRaster,
    nativeScratchOverread,
};

struct UnicodeGlyphDrawResult {
    std::int32_t advance;
    UnicodeGlyphDrawStatus status;
};

// Draw at the native pen X and baseline Y. Advance includes both bearings even
// if nothing is drawn. A failed draw leaves the destination unchanged.
UnicodeGlyphDrawResult compositeUnicodeGlyph(const UnicodeFont& font, const UnicodeFont::Glyph& glyph,
                                             const UnicodeTextState::Style& style, UnicodeGlyphSurface surface,
                                             std::int32_t penX, std::int32_t baselineY);

} // namespace nr2003::paintkit::play50
