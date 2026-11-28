#include "paintkit_play50_unicode_composite.h"
#include "paintkit_play50_view.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <limits>

namespace nr2003::paintkit::play50 {
namespace {

Word stylePaletteArgb(Word index) {
    return paletteArgb(index <= 255 ? static_cast<std::uint8_t>(index) : 0);
}

// 0x10010353: coverage is independent of the foreground word's alpha except
// at full coverage, where the entire foreground word is stored verbatim.
void blendCoverage(std::byte* pixel, Word foreground, unsigned coverage) {
    if (coverage == 255) {
        std::memcpy(pixel, &foreground, sizeof foreground);
        return;
    }

    const auto alpha = std::to_integer<unsigned>(pixel[3]);
    if (alpha == 0) {
        const Word output = (foreground & 0xffffffu) | (coverage << 24);
        std::memcpy(pixel, &output, sizeof output);
    } else if (alpha == 255) {
        for (unsigned c = 0; c < 3; ++c, foreground >>= 8) {
            const unsigned dest = std::to_integer<unsigned>(pixel[c]);
            pixel[c] = std::byte{static_cast<std::uint8_t>((dest * (255 - coverage) +
                                                           (foreground & 255) * coverage) >> 8)};
        }
    } else {
        const unsigned outAlpha = alpha + coverage - ((alpha * coverage) >> 8);
        pixel[3] = std::byte{static_cast<std::uint8_t>(outAlpha)};
        for (unsigned c = 0; c < 3; ++c, foreground >>= 8) {
            const unsigned dest = std::to_integer<unsigned>(pixel[c]) * alpha;
            const unsigned output = (dest - ((dest * coverage) >> 8) +
                                     (foreground & 255) * coverage) / (outAlpha + 1);
            pixel[c] = std::byte{static_cast<std::uint8_t>(output)};
        }
    }
}

} // namespace

UnicodeGlyphDrawResult compositeUnicodeGlyph(const UnicodeFont& font, const UnicodeFont::Glyph& glyph,
                                             const UnicodeTextState::Style& style, UnicodeGlyphSurface surface,
                                             std::int32_t penX, std::int32_t baselineY) {
    using Status = UnicodeGlyphDrawStatus;
    using Lookup = UnicodeFont::RasterLookup;
    const int advance = glyph.leftBearing + glyph.width + glyph.rightBearing;
    const bool mirror = style.layoutMode == 2;
    const auto x = std::int64_t{penX} + (mirror ? glyph.rightBearing : glyph.leftBearing);
    const auto y = std::int64_t{baselineY} + glyph.baselineOffset - glyph.height;
    const auto left = std::max<std::int64_t>(0, x);
    const auto top = std::max<std::int64_t>(0, y);
    const auto right = std::min<std::int64_t>(surface.width, x + glyph.width);
    const auto bottom = std::min<std::int64_t>(surface.height, y + glyph.height);
    if (left >= right || top >= bottom) return {advance, Status::clippedOut};
    const auto surfaceBytes = std::uint64_t{sizeof(Word)} * static_cast<unsigned>(surface.width) *
                              static_cast<unsigned>(surface.height);
    if (!surface.pixels || surfaceBytes > (std::numeric_limits<std::size_t>::max)()) {
        return {advance, Status::invalidSurface};
    }

    // Native decodes at (0,0) into clipped dimensions, then adds the left
    // crop once to the flat scratch pointer. The four cleared pad bytes matter.
    constexpr unsigned padding = 4;
    const auto sourceOffset = left - x;
    if (sourceOffset > padding) return {advance, Status::nativeScratchOverread};
    const auto width = static_cast<unsigned>(right - left);
    const auto height = static_cast<unsigned>(bottom - top);
    const auto mode = font.rasterMode();
    const bool directPair = mode == -3 && style.directColor;
    const auto lookup = mode == 2 ? Lookup::binaryCoverage : directPair ? Lookup::directPair : Lookup::font;
    std::array<std::uint8_t, 255 * 255 + padding> scratch;
    std::fill_n(scratch.data(), width * height + padding, std::uint8_t{0});
    if (!font.rasterize(glyph, 0, 0, width, height, scratch.data(), width, lookup)) {
        return {advance, Status::invalidRaster};
    }

    const auto foreground = mode < 2 || style.directColor ? style.foregroundArgb :
                                                            stylePaletteArgb(style.foregroundIndex);
    const auto destX = static_cast<std::size_t>(mirror ? surface.width - right : left);
    const auto pitch = static_cast<std::size_t>(surface.width) * sizeof(Word);
    const auto* source = scratch.data() + sourceOffset;
    auto* const firstPixel = surface.pixels + static_cast<std::size_t>(top) * pitch + destX * sizeof(Word);
    for (unsigned row = 0; row < height; ++row) {
        auto* pixel = firstPixel + row * pitch;
        for (unsigned column = 0; column < width; ++column, pixel += sizeof(Word)) {
            const auto value = *source++;
            if (value == 0) continue;
            if (mode < 2) {
                const auto argb = directPair && value == 1 ? foreground :
                                  directPair && value == 2 ? style.secondaryArgb : paletteArgb(value);
                std::memcpy(pixel, &argb, sizeof argb);
            } else {
                blendCoverage(pixel, foreground, value);
            }
        }
    }
    return {advance, Status::composited};
}

} // namespace nr2003::paintkit::play50
