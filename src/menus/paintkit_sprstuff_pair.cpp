#include "paintkit_sprstuff_pair.h"

#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <limits>
#include <memory>
#include <new>

namespace nr2003::paintkit::sprstuff {
namespace {

constexpr Word alphaMask = 0xff000000;
constexpr Word rgbMask = 0x00ffffff;
constexpr Word filtered = 0x000f0000;
constexpr Word noDamage = 0x00100000;

Word load(const Byte* pixel) {
    Word value;
    std::memcpy(&value, pixel, sizeof(value));
    return value;
}

void store(Byte* pixel, Word value) {
    std::memcpy(pixel, &value, sizeof(value));
}

Word alpha(Word pixel) { return pixel >> 24; }
Word withAlpha(Word pixel, Word a) { return (pixel & rgbMask) | (a << 24); }
Word channel(Word pixel, unsigned shift) { return (pixel >> shift) & 255; }
Word weight(Word a) { return a + (a >> 7); }

Word lerp(Word oldValue, Word newValue, Word w, Word scale = 256) {
    return (oldValue * (scale - w) + newValue * w) >> 8;
}

struct Channels {
    bool alpha, rgb;
};

Word pickChannels(Word oldPixel, Word newPixel, Channels channels) {
    const Word mask = (channels.rgb ? rgbMask : 0) | (channels.alpha ? alphaMask : 0);
    return ((newPixel ^ oldPixel) & mask) ^ oldPixel;
}

Word mix(Word oldPixel, Word newPixel, Word w, Channels channels, Word scale = 256) {
    Word result = channels.rgb ? 0 : oldPixel & rgbMask;
    if (channels.rgb) {
        constexpr Word redBlue = 0x00ff00ff, green = 0x0000ff00;
        result = (lerp(oldPixel & redBlue, newPixel & redBlue, w, scale) & redBlue) |
                 (lerp(oldPixel & green, newPixel & green, w, scale) & green);
    }
    return result | ((channels.alpha ? lerp(alpha(oldPixel), alpha(newPixel), w, scale)
                                     : alpha(oldPixel)) << 24);
}

// 1001A770's straight-alpha source-over. The divisor uses the computed
// alpha before its 256-to-255 correction, plus one.
Word partialOver(Word dst, Word src, Channels channels) {
    const Word sa = alpha(src), da = alpha(dst);
    const Word sw = weight(sa) * 256;
    const Word dw = weight(da) * (256 - weight(sa));
    const Word a = (dw + sw) >> 8;
    if (!channels.rgb) return withAlpha(dst, a - (a >= 129));
    const Word divisor = (a + 1) * 256;
    const Word b = (channel(dst, 0) * dw + channel(src, 0) * sw) / divisor;
    const Word g = (channel(dst, 8) * dw + channel(src, 8) * sw) / divisor;
    const Word r = (channel(dst, 16) * dw + channel(src, 16) * sw) / divisor;
    return b | (g << 8) | (r << 16) |
           ((channels.alpha ? a - (a >= 129) : da) << 24);
}

Word sourceOver(Word dst, Word src, Channels channels, Int dstMode) {
    const Word sa = alpha(src), da = alpha(dst);
    if (sa == 0) return dst;
    if (sa == 255) return pickChannels(dst, src, channels);
    if (dstMode == 2 || da == 255) return mix(dst, src, weight(sa), {false, channels.rgb});
    if (dstMode == 1 || da == 0) {
        const Word result = pickChannels(dst, src, channels);
        // The RGB-only binary-destination loop clears alpha for partial source.
        return dstMode == 1 && channels.rgb && !channels.alpha ? result & rgbMask : result;
    }
    return partialOver(dst, src, channels);
}

Int nativeTruncate(long double value) {
    // The native __ftol returns a signed 64-bit value. Only EAX survives.
    return static_cast<Int>(static_cast<std::int64_t>(value));
}

struct Axis {
    Int dst, src, mask;
    Int dstSpan, srcSpan;
    Int dstSize, srcSize, maskSize;
};

// The native root keeps its original two ratios while iterating over clipped
// bounds. It stores each ratio as a float and truncates the x87 expressions.
bool clipAxis(Axis& a, bool hasMask) {
    if (a.srcSpan == 0) a.srcSpan = a.srcSize;
    if (a.dstSpan == 0) a.dstSpan = a.srcSpan;
    if (a.srcSpan <= 0 || a.dstSpan <= 0) return false;
    const volatile float toSrc = static_cast<float>(static_cast<long double>(a.srcSpan) / a.dstSpan);
    const volatile float toDst = static_cast<float>(static_cast<long double>(a.dstSpan) / a.srcSpan);
    for (;;) {
        if (static_cast<std::int64_t>(a.dst) + a.dstSpan < 1 || a.dst >= a.dstSize ||
            static_cast<std::int64_t>(a.src) + a.srcSpan < 1 || a.src >= a.srcSize) return false;
        bool clipped = false;
        if (a.dst < 0) {
            a.src = nativeTruncate(a.src - static_cast<long double>(a.dst) * toSrc);
            a.srcSpan = nativeTruncate(a.srcSpan + static_cast<long double>(a.dst) * toSrc);
            a.dstSpan += a.dst;
            if (hasMask) {
                const auto newMask = static_cast<std::int64_t>(a.mask) - a.dst;
                if (newMask > std::numeric_limits<Int>::max()) return false;
                a.mask = static_cast<Int>(newMask);
            }
            a.dst = 0;
            clipped = true;
        }
        if (a.dstSpan > a.dstSize - a.dst) {
            a.dstSpan = a.dstSize - a.dst;
            a.srcSpan = nativeTruncate(a.dstSpan * static_cast<long double>(toSrc));
            clipped = true;
        }
        if (a.srcSpan < 1 || a.dstSpan < 1) return false;
        if (a.src < 0) {
            const auto displacement = static_cast<long double>(a.src) * toDst;
            a.dst = nativeTruncate(a.dst - displacement);
            a.dstSpan = nativeTruncate(a.dstSpan + displacement);
            a.srcSpan += a.src;
            if (hasMask) a.mask = nativeTruncate(a.mask - displacement);
            a.src = 0;
            clipped = true;
        }
        if (static_cast<std::int64_t>(a.src) + a.srcSpan > a.srcSize) {
            a.srcSpan = a.srcSize - a.src;
            a.dstSpan = nativeTruncate(a.srcSpan * static_cast<long double>(toDst));
            clipped = true;
        }
        if (hasMask) {
            if (a.mask < 0) {
                if (a.dstSpan <= 0 || a.mask <= -a.dstSpan ||
                    static_cast<std::int64_t>(a.dst) - a.mask > std::numeric_limits<Int>::max())
                    return false;
                a.dst -= a.mask;
                a.dstSpan += a.mask;
                a.srcSpan = nativeTruncate(a.srcSpan + static_cast<long double>(a.mask) * toSrc);
                a.src = nativeTruncate(a.src - static_cast<long double>(a.mask) * toSrc);
                a.mask = 0;
                clipped = true;
            }
            const Int remaining = a.maskSize - a.mask;
            if (remaining < 1) return false;
            if (remaining < a.srcSpan * static_cast<long double>(toDst)) {
                const Int span = nativeTruncate(remaining * static_cast<long double>(toSrc));
                clipped |= span != a.srcSpan || remaining != a.dstSpan;
                a.srcSpan = span;
                a.dstSpan = remaining;
            }
            if (!clipped && a.dstSpan > remaining) return false;
        }
        if (a.dstSpan < 1 || a.srcSpan < 1) return false;
        if (!clipped) return true;
    }
}

Byte* pixelAt(const PixelView& view, Int x, Int y) {
    // The root loads width as its stride, including for special surfaces.
    return view.pixels + (static_cast<std::size_t>(y) * view.width + x) * sizeof(Word);
}

// 1001D640. Nearest uses a 16.16 step, except when both dimensions scale by
// exact integers. Filtered sampling starts at 0x7fff and interpolates each
// byte independently, including alpha. A clipped edge repeats its end pixel.
void resample(Word* dst, const PixelView& src, const Axis& x, const Axis& y, bool interpolate) {
    const Word outWidth = x.dstSpan, outHeight = y.dstSpan;
    const Word inWidth = x.srcSpan, inHeight = y.srcSpan;
    const Word stepX = (inWidth << 16) / outWidth;
    const Word stepY = (inHeight << 16) / outHeight;
    if (!interpolate) {
        const bool whole = outWidth % inWidth == 0 && outHeight % inHeight == 0;
        const Word scaleX = outWidth / inWidth, scaleY = outHeight / inHeight;
        for (Word j = 0, sy = 0; j < outHeight; ++j, sy += stepY) {
            const Word row = whole ? j / scaleY : (std::min)(sy >> 16, inHeight - 1);
            const Byte* in = pixelAt(src, x.src, y.src + row);
            for (Word i = 0, sx = 0; i < outWidth; ++i, sx += stepX)
                *dst++ = load(in + (whole ? i / scaleX : sx >> 16) * sizeof(Word));
        }
        return;
    }

    const bool useBorder = x.src > 0 && y.src > 0 &&
                           x.src + x.srcSpan < x.srcSize - 1 &&
                           y.src + y.srcSpan < y.srcSize - 1;
    const auto sample = [&](Int col, Int row) {
        if (!useBorder) {
            col = (std::clamp)(col, 0, x.srcSpan - 1);
            row = (std::clamp)(row, 0, y.srcSpan - 1);
        }
        return load(pixelAt(src, x.src + col, y.src + row));
    };
    for (Word j = 0, yy = 0x7fff; j < outHeight; ++j, yy += stepY) {
        const Int row = yy >> 16;
        const Word v = (yy >> 8) & 255;
        for (Word i = 0, xx = 0x7fff; i < outWidth; ++i, xx += stepX) {
            const Int col = xx >> 16;
            const Word u = (xx >> 8) & 255;
            const Word p00 = sample(col - 1, row - 1), p01 = sample(col, row - 1);
            const Word p10 = sample(col - 1, row), p11 = sample(col, row);
            Word result = 0;
            for (unsigned shift = 0; shift <= 24; shift += 8) {
                const Word left = channel(p00, shift) * (256 - v) + channel(p10, shift) * v;
                const Word right = channel(p01, shift) * (256 - v) + channel(p11, shift) * v;
                result |= ((left * (256 - u) + right * u) >> 16) << shift;
            }
            *dst++ = result;
        }
    }
}

Word alphaFromRgb(Word src, Word flags) {
    Word sum = 0, count = 0;
    for (unsigned shift = 0; shift <= 16; shift += 8) {
        if (!(flags & (0xf0u << (shift / 2)))) continue;
        sum += channel(src, shift);
        ++count;
    }
    return count ? sum / count : 0;
}

Word rgbFromAlpha(Word dst, Word src, Word flags) {
    Word result = dst;
    for (unsigned shift = 0; shift <= 16; shift += 8) {
        if (flags & (0xf0u << (shift / 2)))
            result = (result & ~(255u << shift)) | (alpha(src) << shift);
    }
    return result;
}

Word arithmetic(Word dst, Word src, Word op, Channels channels) {
    Word out = dst;
    for (unsigned shift = 0; shift <= 24; shift += 8) {
        if (shift == 24 ? !channels.alpha : !channels.rgb) continue;
        const Word d = channel(dst, shift), s = channel(src, shift);
        Word value;
        switch (op) {
        case 3: value = (std::min)(d + s, 255u); break;
        case 4: value = d > s ? d - s : 0; break;
        case 5: value = (std::max)(d, s); break;
        default: value = (std::min)(d, s); break; // 6
        }
        out = (out & ~(255u << shift)) | (value << shift);
    }
    return out;
}

bool alphaPass(Word a, Int threshold) {
    return threshold >= 0 ? a >= static_cast<Word>(threshold)
                          : a < 0u - static_cast<Word>(threshold);
}

// 1001A770. For unthresholded source-over, the declared alpha modes also
// choose the fast paths. The threshold path instead examines the actual bytes.
Word directPixel(Word dst, Word src, const PairRaster& r, Channels c, Int dm, Int sm) {
    switch (r.operation) {
    case 1:
        if (r.alphaThreshold != 0)
            return alphaPass(alpha(src), r.alphaThreshold) ? sourceOver(dst, src, c, 0) : dst;
        if (dm < 0 || dm > 2 || sm < 0 || sm > 2) return dst;
        if (!c.rgb && dm == 2) return dst;
        if (sm == 1 || sm == 2) {
            if (sm == 1 && alpha(src) != 255) return dst;
            if (!c.rgb) return withAlpha(dst, 255);
            if (!c.alpha && dm == 2) return src;
            return pickChannels(dst, src, c);
        }
        return sourceOver(dst, src, c, dm);
    case 2:
        return alphaPass(alpha(src), r.alphaThreshold) ? pickChannels(dst, src, c) : dst;
    case 3: case 4: case 5: case 6:
        return arithmetic(dst, src, r.operation, c);
    case 11:
        return c.alpha && c.rgb ? withAlpha(dst, alphaFromRgb(src, r.channelsAndFlags)) : dst;
    case 12:
        return rgbFromAlpha(dst, src, r.channelsAndFlags);
    default:
        return dst;
    }
}

// 10018170. Operation 1 composes into a candidate before applying the mask.
// Arithmetic modes use a different denominator from operations 1 and 2.
Word maskedPixel(Word dst, Word src, Word maskAlpha, const PairRaster& r, Channels c) {
    Word candidate;
    switch (r.operation) {
    case 1:
        if (!alpha(src)) return dst;
        candidate = sourceOver(dst, src, c, 0);
        return maskAlpha == 255 ? candidate : mix(dst, candidate, weight(maskAlpha), c);
    case 2:
        candidate = pickChannels(dst, src, c);
        return maskAlpha == 255 ? candidate : mix(dst, candidate, weight(maskAlpha), c);
    case 3: case 4: case 5: case 6:
        candidate = arithmetic(dst, src, r.operation, c);
        break;
    case 11:
        if (!c.alpha || !c.rgb) return dst;
        candidate = withAlpha(dst, alphaFromRgb(src, r.channelsAndFlags));
        c.rgb = false;
        break;
    case 12:
        if (!c.rgb) return dst;
        candidate = rgbFromAlpha(dst, src, r.channelsAndFlags);
        c.alpha = false;
        break;
    default:
        return dst;
    }
    if (maskAlpha == 255) return candidate;
    return mix(dst, candidate, maskAlpha, c, 255);
}

Int directAlphaMode(const PairRaster& r, Channels c, Int dst, Int src) {
    if (!c.alpha) return dst;
    switch (r.operation) {
    case 1:
        if (r.alphaThreshold != 0) return (std::min)(dst, src);
        if (dst < 0 || dst > 2 || src < 0 || src > 2) return dst;
        return dst == 2 ? dst : (std::min)(dst, src);
    case 2: case 5: case 6:
        return (std::min)(dst, src);
    case 3: case 4: case 11:
        return (std::min)(dst, 0);
    default:
        return dst;
    }
}

bool knownOperation(Word op) { return (op >= 1 && op <= 6) || op == 11 || op == 12; }

Word packedRepeatOver(Word dst, Word src, Channels c, Int dm) {
    if (dm != 2 && alpha(dst) == 0) return pickChannels(dst, src, c);
    if (dm != 0 || alpha(dst) == 255) return mix(dst, src, weight(alpha(src)), {false, c.rgb});
    return partialOver(dst, src, c);
}

// 100125D0. The packed stream distinguishes opaque, partial, and transparent
// tags. Copy consumes all tags, including the payload of transparent tags.
void drawPacked(Byte* dst, Word dstStride, const PixelView& src, const Axis& x,
                const Axis& y, Word op, Channels c, Int dm) {
    if ((op != 1 && op != 2) || (op == 1 && !c.rgb && dm == 2)) return;
    const Word rowCount = load(src.pixels);
    if (rowCount != src.height) return;
    const Byte* commands = src.pixels + (static_cast<std::size_t>(rowCount) + 1) * 4;
    const Word first = x.src, last = first + x.srcSpan;
    for (Int dy = 0; dy < y.srcSpan; ++dy) {
        Byte* out = dst + static_cast<std::size_t>(dy) * dstStride;
        const Word row = y.src + dy;
        const Byte* cursor = commands + load(src.pixels + (row + 1) * 4);
        Word pos = 0;
        while (pos < last) {
            const Word tag = load(cursor);
            if (tag > 9) break;
            const Word count = tag >= 7 ? 1 : load(cursor + 4);
            const Byte* values = cursor + (tag >= 7 ? 4 : 8);
            const bool literals = tag >= 4 && tag <= 6;
            if (count == 0 || count > src.width - pos) break;
            cursor = values + (literals ? count * 4 : tag == 3 ? 0 : 4);
            const Word end = (std::min)(pos + count, last);
            if (op == 2 || (tag != 0 && tag != 3 && tag != 4 && tag != 7)) {
                const Word repeated = literals || tag == 3 ? 0 : load(values);
                for (Word i = (std::max)(pos, first); i < end; ++i) {
                    Byte* target = out + (i - first) * 4;
                    const Word s = literals ? load(values + (i - pos) * 4) : repeated;
                    const Word d = load(target);
                    if (op == 2) {
                        store(target, pickChannels(d, s, c));
                    } else if (tag == 1 || tag == 5 || tag == 8) {
                        store(target, c.rgb ? pickChannels(d, s, c) : withAlpha(d, 255));
                    } else if (tag == 2) {
                        store(target, packedRepeatOver(d, s, c, dm));
                    } else if (tag == 6 && dm == 2) {
                        // The opaque-destination literal loop copies all four
                        // bytes for opaque samples, even in RGB-only mode.
                        store(target, alpha(s) == 255 ? s : sourceOver(d, s, c, 2));
                    } else {
                        store(target, sourceOver(d, s, c, 0));
                    }
                }
            }
            pos += count;
        }
    }
}

struct ModeQuery {
    play50::Packet header{0x14, 0x895b, 2};
    Word sprite, selector;
};

Int queryMode(Host& host, Word sprite) {
    ModeQuery packet{{0x14, 0x895b, 2}, sprite, 0};
    return static_cast<Int>(host.vtable->send(&host, &packet.header));
}

bool bitmapFits(const PixelView& view) {
    return view.width <= static_cast<Word>(std::numeric_limits<Int>::max() / 4) &&
           view.height <= static_cast<Word>(std::numeric_limits<Int>::max()) &&
           static_cast<std::uint64_t>(view.width) * view.height <=
               std::numeric_limits<std::size_t>::max() / sizeof(Word);
}

} // namespace

// 1001DAE0. PairRaster holds the normalized 8950, 896E, and 8971 arguments.
Int rasterPair(Host* host, PairRaster r) {
    if (!host || !r.destination || !r.source || !(r.channelsAndFlags & 0xffff)) return 0;
    if (!r.operation) r.operation = 1;
    Int destinationMode = queryMode(*host, r.destination);
    Int sourceMode = queryMode(*host, r.source);
    Int maskMode = 0;
    // Native releases mask first, then source, then destination on every exit.
    PixelLease destination(host), source(host), mask(host);
    if (r.mask) {
        maskMode = queryMode(*host, r.mask);
        if (maskMode == 2) r.mask = 0;
        else if (!mask.borrow(r.mask, 0, 1)) return 0;
    }
    const Word sourceRequest = !r.mask && r.destinationWidth == r.sourceWidth &&
        r.destinationHeight == r.sourceHeight && !r.alphaThreshold &&
        (r.operation == 1 || r.operation == 2) ? 3 : 1;
    destination.borrow(r.destination, 0, 0x10001);
    source.borrow(r.source, 0, sourceRequest);
    if (!destination.view.pixels || !source.view.pixels) return 0;
    if (!bitmapFits(destination.view) || !bitmapFits(source.view) ||
        (r.mask && !bitmapFits(mask.view))) return 1;

    Axis x{r.destinationX, r.sourceX, r.maskX, r.destinationWidth, r.sourceWidth,
           static_cast<Int>(destination.view.width), static_cast<Int>(source.view.width),
           static_cast<Int>(mask.view.width)};
    Axis y{r.destinationY, r.sourceY, r.maskY, r.destinationHeight, r.sourceHeight,
           static_cast<Int>(destination.view.height), static_cast<Int>(source.view.height),
           static_cast<Int>(mask.view.height)};
    if (!clipAxis(x, r.mask != 0) || !clipAxis(y, r.mask != 0)) return 1;

    const Channels channels{(r.channelsAndFlags & 0xf) != 0, (r.channelsAndFlags & 0xfff0) != 0};
    auto* dst = pixelAt(destination.view, x.dst, y.dst);
    const Word dstStride = destination.view.width * 4;
    std::unique_ptr<Word[]> scaled;
    if ((source.view.flags & 0xffff) == 2) {
        if (x.srcSpan > x.dstSize - x.dst || y.srcSpan > y.dstSize - y.dst) return 1;
        const Int originalDestinationMode = destinationMode;
        if (channels.alpha && (r.operation == 2 || (r.operation == 1 && destinationMode != 2)))
            destinationMode = (std::min)(destinationMode, sourceMode);
        // Packed clipping uses its source width/height, not the requested
        // destination span. The provider offers packed data only for 1:1 work.
        drawPacked(dst, dstStride, source.view, x, y, r.operation, channels, originalDestinationMode);
    } else {
        const Byte* input = pixelAt(source.view, x.src, y.src);
        Word inputStride = source.view.width * 4;
        if (x.dstSpan != x.srcSpan || y.dstSpan != y.srcSpan) {
            if (x.srcSpan > 0x7fff || y.srcSpan > 0x7fff) return 1;
            const auto count = static_cast<std::uint64_t>(x.dstSpan) * y.dstSpan;
            if (count > std::numeric_limits<std::size_t>::max() / sizeof(Word)) return 1;
            scaled.reset(new (std::nothrow) Word[static_cast<std::size_t>(count)]);
            if (!scaled) return 1;
            const bool interpolate = (r.channelsAndFlags & filtered) != 0;
            resample(scaled.get(), source.view, x, y, interpolate);
            input = reinterpret_cast<const Byte*>(scaled.get());
            inputStride = x.dstSpan * 4;
            x.srcSpan = x.dstSpan;
            y.srcSpan = y.dstSpan;
            if (interpolate && sourceMode != 2) sourceMode = 0;
        }
        const bool useMask = r.mask != 0;
        if (knownOperation(r.operation)) {
            const Byte* matte = useMask ? pixelAt(mask.view, x.mask, y.mask) : nullptr;
            const Word maskStride = mask.view.width * 4;
            // Do not move overlapping rectangles with memcpy/memmove. Native
            // unscaled raster reads and writes in forward pixel order.
            const bool copyWhole = !matte && r.operation == 2 && !r.alphaThreshold &&
                                   channels.rgb && channels.alpha;
            for (Int j = 0; j < y.srcSpan; ++j) {
                Byte* out = dst + static_cast<std::size_t>(j) * dstStride;
                const Byte* in = input + static_cast<std::size_t>(j) * inputStride;
                if (copyWhole) {
                    for (Int i = 0; i < x.srcSpan; ++i, out += 4, in += 4) store(out, load(in));
                } else if (matte) {
                    const Byte* coverage = matte + static_cast<std::size_t>(j) * maskStride + 3;
                    for (Int i = 0; i < x.srcSpan; ++i, out += 4, in += 4) {
                        const Word m = coverage[i * 4];
                        if (m) store(out, maskedPixel(load(out), load(in), m, r, channels));
                    }
                } else {
                    for (Int i = 0; i < x.srcSpan; ++i, out += 4, in += 4)
                        store(out, directPixel(load(out), load(in), r, channels,
                                               destinationMode, sourceMode));
                }
            }
        }
        destinationMode = useMask ? (std::min)({destinationMode, sourceMode, maskMode})
                                  : directAlphaMode(r, channels, destinationMode, sourceMode);
    }

    if (!(r.channelsAndFlags & noDamage)) {
        struct Damage {
            play50::Packet header;
            Word sprite, selector;
            Int left, top, right, bottom;
        } packet{{0x24, 0x8948, 6}, r.destination, 0, x.dst, y.dst,
                 x.dst + x.srcSpan, y.dst + y.srcSpan};
        host->vtable->send(host, &packet.header);
    }
    struct AlphaMode {
        play50::Packet header;
        Word sprite, selector, mode;
    } packet{{0x18, 0x895c, 3}, r.destination, 0, static_cast<Word>(destinationMode)};
    host->vtable->send(host, &packet.header);
    return 1;
}

Int rasterPairArray(Host* host, PairRaster r, const Int* destinationXs,
                    const Int* destinationYs, Int count) {
    if (!destinationXs || !destinationYs) return 0;
    Int total = 0;
    for (Int i = 0; i < count; ++i) {
        std::memcpy(&r.destinationX, destinationXs + i, sizeof(Int));
        std::memcpy(&r.destinationY, destinationYs + i, sizeof(Int));
        total += rasterPair(host, r);
    }
    return total;
}

} // namespace nr2003::paintkit::sprstuff
