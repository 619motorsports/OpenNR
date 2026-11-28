#include "bink_yuv_interpolation.h"
#include "bink_yuv_setup.h"

#include <cstdint>
#include <cstring>
#include <intrin.h>

// The last argument identifies the stock descriptor, not a mapped address.
// All preceding slots are in the order used by 3000dbc0 and 300168a0.
extern "C" void __cdecl BinkNativeYuvRgb32Interpolated(
    std::uint8_t* dst, std::uint32_t dx, std::uint32_t dy, std::int32_t dstPitch,
    const std::uint8_t* src, std::uint32_t sx, std::uint32_t sy, std::uint32_t width,
    std::uint32_t height, std::uint32_t srcPitch, std::uint32_t srcHeight,
    std::uint32_t flags, const std::uint8_t* alpha, std::uint32_t descriptor);
extern "C" void __cdecl BinkNativeYuvRgb32InterpolatedMask(
    std::uint8_t* dst, std::uint32_t dx, std::uint32_t dy, std::int32_t dstPitch,
    const std::uint8_t* mask, std::uint32_t maskPitch, const std::uint8_t* src,
    std::uint32_t width, std::uint32_t height, std::uint32_t srcPitch, std::uint32_t srcHeight,
    std::uint32_t flags, const std::uint8_t* alpha, std::uint32_t descriptor);

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Signed = std::int32_t;

static_assert(sizeof(void*) == sizeof(Word));

enum class Format : Word {
    bgrx = 0x3003db98, rgbx = 0x3003dc80, bgra = 0x3003dd68, rgba = 0x3003de50,
    bgr24 = 0x3003df38, rgb24 = 0x3003e020,
    rgb16 = 0x3003e108, rgb16a4 = 0x3003e1f0, rgb16a1 = 0x3003e2d8
};

constexpr Word pixel_bytes(Format format) {
    return format >= Format::rgb16 ? 2 : format >= Format::bgr24 ? 3 : 4;
}

constexpr Word swapChroma = 0x10000;
constexpr Word neutralChroma = 0x20000;
constexpr Word disableMmx = 0x40000;
constexpr Word modeMask = 0x70000000;
constexpr Word interpolateY = 0x10000000;
constexpr Word skipY = 0x20000000;
constexpr Word doubleX = 0x30000000;
constexpr Word doubleXInterpolateY = 0x40000000;
constexpr Word doubleXSkipY = 0x50000000;
constexpr Word field = 0x60000000;

bool doubled(Word mode) {
    return mode == doubleX || mode == doubleXSkipY;
}

// The unmasked driver trades selected byte offsets of the base for whole pixels.
void rebase_destination(Word& dst, Word& dx, Word pixelBytes) {
    const Word remainder = dst & 3;
    if (pixelBytes == 2 && remainder == 2) {
        dst -= 2;
        ++dx;
    } else if (pixelBytes == 3) {
        const Word pixels = (0 - remainder) & 3;
        dst -= 3 * pixels;
        dx += pixels;
    }
}

Word address(const void* pointer) {
    return reinterpret_cast<std::uintptr_t>(pointer);
}

Byte load_byte(Word at) {
    return *reinterpret_cast<const Byte*>(at);
}

Word load_word(Word at) {
    Word pixel;
    std::memcpy(&pixel, reinterpret_cast<const void*>(at), sizeof(pixel));
    return pixel;
}

void store_word(Word at, Word pixel) {
    std::memcpy(reinterpret_cast<void*>(at), &pixel, sizeof(pixel));
}

bool interpolated(Word mode) {
    return mode == interpolateY || mode == doubleXInterpolateY;
}

struct Chroma {
    Word u;
    Word v;

    Chroma offset(Word delta) const { return {u + delta, v + delta}; }
};

Chroma chroma_base(Word src, Word pitch, Word height, Word flags) {
    const Word first = src + pitch * height;
    const Word second = first + (pitch >> 1) * (height >> 1);
    return flags & swapChroma ? Chroma{first, second} : Chroma{second, first};
}

struct Terms {
    Signed blue;
    Signed green;
    Signed red;
};

Terms chroma_terms(Chroma uv, unsigned group) {
    const auto* const table = bink::yuv_chroma_and_clip_30045ce8 + group * 256;
    const Byte u = load_byte(uv.u);
    const Byte v = load_byte(uv.v);
    if (group == 0) {
        return {static_cast<Signed>(table[u]), static_cast<Signed>(table[512 + u] + table[256 + v]),
                static_cast<Signed>(table[768 + v])};
    }
    return {static_cast<std::int16_t>(table[u]), static_cast<std::int16_t>(table[512 + u] + table[256 + v]),
            static_cast<std::int16_t>(table[768 + v])};
}

struct Row {
    Word dst;
    Word y;
    Word a;

    Row offset(Word pitch, Word srcPitch) const {
        return {dst + pitch, y + srcPitch, a + srcPitch};
    }
};

struct RgbLanes {
    Format format;
    Word pixelBytes;
    Word bytesPerPixel;
    bool twice;
    bool reversed;
    bool alpha;
    bool neutral;
    bool mmx;

    RgbLanes(Format format, bool twice, bool neutral, bool mmx)
        : format(format), pixelBytes(pixel_bytes(format)), bytesPerPixel(pixelBytes * (twice ? 2 : 1)),
          twice(twice), reversed(format == Format::rgbx || format == Format::rgba || format == Format::rgb24),
          alpha(format == Format::bgra || format == Format::rgba ||
                format == Format::rgb16a1 || format == Format::rgb16a4), neutral(neutral), mmx(mmx) {}

    RgbLanes(Format format, Word mode, Word flags)
        : RgbLanes(format, doubled(mode), (flags & neutralChroma) != 0,
                   bink::yuv_mmx_available_30041c30 != 0 && !(flags & disableMmx)) {}

    Word alpha16(Word value, bool pairedEdge) const {
        return format == Format::rgb16a1 && !pairedEdge ? (value & 0x80) << 8
                                                        : bink::yuv_high_nibble_3004d168[value];
    }

    Word gray_scalar(Byte y, Word a, bool edge, bool pairedEdge = false) const {
        if (pixelBytes != 2) return bink::yuv_gray_rgb24_30048d04[y] | (a << 24);
        if (twice && !edge) return bink::yuv_gray_pixel_pair_3004d57c[y];
        return bink::yuv_gray_pixel_30048904[y] | (alpha && edge ? alpha16(a, pairedEdge) : 0);
    }

    Word pack(Word b, Word g, Word r, Word a) const {
        return reversed ? (((b | (a << 8)) << 8 | g) << 8 | r)
                        : (((r | (a << 8)) << 8 | g) << 8 | b);
    }

    Word scalar_color(Byte y, const Terms& terms, Word a, bool edge, bool pairedEdge = false) const {
        if (pixelBytes == 2) {
            const Signed luma = edge ? bink::yuv_luma_3004b538[y]
                                     : static_cast<Signed>(bink::yuv_luma_byte_offsets_300458d8[y]) / 4;
            const bool pairTable = twice && !edge;
            const auto& blue = pairTable ? bink::yuv_blue_pair_30042844 : bink::yuv_blue_30044c7c;
            const auto& green = pairTable ? bink::yuv_green_pair_3004e58c : bink::yuv_green_30043454;
            const auto& red = pairTable ? bink::yuv_red_pair_3004c558 : bink::yuv_red_30044068;
            const Signed blueIndex = luma + terms.blue;
            // Stock has two zero words before both blue windows.
            const Word b = blueIndex < -256 ? 0 : blue.middle()[blueIndex];
            return b | green.middle()[luma + terms.green] | red.middle()[luma + terms.red] |
                   (alpha && !pairTable ? alpha16(a, pairedEdge) : 0);
        }
        const auto* const lookup = bink::yuv_clip_for_luma_3004b118[y];
        const Word mask = pixelBytes == 4 && edge ? ~Word{0} : 255;
        return pack(lookup[terms.blue] & mask, lookup[terms.green] & mask,
                    lookup[terms.red] & mask, a);
    }

    static Signed mmx_luma(Byte y) {
        const Signed bias = static_cast<std::uint16_t>(bink::yuv_luma_bias_3003e8a8);
        const Signed scale = static_cast<std::int16_t>(bink::yuv_luma_scale_3003e8b0);
        return ((y > bias ? y - bias : 0) * 4 * scale) >> 16;
    }

    static Word mmx_clip(Signed lane, Signed bias = static_cast<std::int16_t>(bink::yuv_clip_bias_3003e8b8)) {
        const Signed sum = static_cast<std::int16_t>(lane) + bias;
        const auto saturated = static_cast<std::uint16_t>(sum < -0x8000 ? -0x8000 : sum > 0x7fff ? 0x7fff : sum);
        const auto unsignedBias = static_cast<std::uint16_t>(bias);
        return saturated > unsignedBias ? saturated - unsignedBias : 0;
    }

    Word mmx_color(Byte y, const Terms& terms, Word a) const {
        const Signed luma = mmx_luma(y);
        const Word b = mmx_clip(luma + terms.blue);
        const Word g = mmx_clip(luma + terms.green);
        const Word r = mmx_clip(luma + terms.red);
        if (pixelBytes != 2) return pack(b, g, r, a);
        if (!twice && format == Format::rgb16a4)
            return (b >> 4) | ((g >> 4) << 4) | ((r >> 4) << 8) | ((a & 0xf0) << 8);
        if (!twice && format == Format::rgb16a1)
            return (b >> 3) | ((g >> 3) << 5) | ((r >> 3) << 10) | ((a & 0x80) << 8);
        const auto shift = [](Word value, unsigned channel) {
            const auto right = bink::yuv_right_shifts_3004f1b8[channel];
            const auto left = bink::yuv_left_shifts_3004f1a0[channel];
            return left >= 16 || right >= 16 ? 0 : ((value >> right) << left) & 0xffff;
        };
        return shift(b, 0) | shift(g, 1) | shift(r, 2);
    }

    Word gray_mmx(Byte y, unsigned lane) const {
        if (pixelBytes != 2) return 0x010101 * mmx_clip(mmx_luma(y));
        const unsigned bits = 16 * (lane & 3);
        const Signed bias = static_cast<std::uint16_t>(bink::yuv_luma_bias_3003e8a8 >> bits);
        const Signed scale = static_cast<std::int16_t>(bink::yuv_packed_scale_3003e8c8 >> bits);
        const Signed clip = static_cast<std::int16_t>(bink::yuv_packed_clip_3003e8d0 >> bits);
        const Word mask = static_cast<std::uint16_t>(bink::yuv_packed_mask_3003e8c0 >> bits);
        return mmx_clip(((y > bias ? y - bias : 0) * scale) >> 16, clip) * mask;
    }

    void store(Word dst, Word pixel, bool storedPair = false) const {
        if (pixelBytes == 4) {
            store_word(dst, pixel);
            if (twice) store_word(dst + 4, pixel);
        } else if (pixelBytes == 2 && twice) {
            store_word(dst, storedPair ? pixel : (pixel & 0xffff) | (pixel << 16));
        } else {
            const auto low = static_cast<std::uint16_t>(pixel);
            std::memcpy(reinterpret_cast<void*>(dst), &low, sizeof(low));
            if (pixelBytes == 3) {
                *reinterpret_cast<Byte*>(dst + 2) = static_cast<Byte>(pixel >> 16);
                if (twice) {
                    std::memcpy(reinterpret_cast<void*>(dst + 3), &low, sizeof(low));
                    *reinterpret_cast<Byte*>(dst + 5) = static_cast<Byte>(pixel >> 16);
                }
            }
        }
    }

    void edge(Row& first, Row& second, Chroma& uv, Word x, Word width, bool paired) const {
        // 3003df08 points at the non-alpha reversed kernel in this one paired lane.
        const bool usesAlpha = alpha && !(paired && twice && !neutral && reversed);
        for (Word i = 0; i < width; ++i, ++x) {
            const Terms terms = neutral ? Terms{} : chroma_terms(uv, 0);
            const auto pixel = [&](Row& row) {
                const Byte y = load_byte(row.y++);
                const Word a = usesAlpha ? load_byte(row.a++) : 0;
                store(row.dst, neutral ? gray_scalar(y, a, true, paired) : scalar_color(y, terms, a, true, paired));
                row.dst += bytesPerPixel;
            };
            pixel(first);
            if (paired) pixel(second);
            if (!neutral && (x & 1)) uv = uv.offset(1);
        }
    }

    void bulk_row(Row& row, Chroma uv, Word width, Word phase) const {
        // The descriptors share the non-alpha gray and double-width bulk slots.
        const bool usesAlpha = alpha && !neutral && !twice;
        if (neutral && mmx && pixelBytes == 3 && twice) {
            // 3002a5a0 uses a single four-luma load in the doubled 24-bit slot.
            for (Word i = 0; i < width; i += 4) {
                const Word y = load_word(row.y);
                for (unsigned lane = 0; lane != 4; ++lane)
                    store(row.dst + lane * bytesPerPixel, gray_mmx(static_cast<Byte>(y >> (8 * lane)), lane));
                row.y += 4;
                row.dst += 4 * bytesPerPixel;
            }
        } else if (neutral && mmx) {
            // The other MMX gray slots fetch eight lumas before the first store.
            for (Word i = 0; i < width; i += 8) {
                const Word y0 = load_word(row.y);
                const Word y1 = load_word(row.y + 4);
                for (unsigned lane = 0; lane != 4; ++lane)
                    store(row.dst + lane * bytesPerPixel, gray_mmx(static_cast<Byte>(y0 >> (8 * lane)), lane));
                for (unsigned lane = 0; lane != 4; ++lane)
                    store(row.dst + (4 + lane) * bytesPerPixel, gray_mmx(static_cast<Byte>(y1 >> (8 * lane)), lane));
                row.y += 8;
                row.dst += 8 * bytesPerPixel;
            }
        } else if (neutral) {
            for (Word i = 0; i < width; i += 4) {
                const Word y = load_word(row.y);
                for (unsigned lane = 0; lane != 4; ++lane)
                    store(row.dst + lane * bytesPerPixel, gray_scalar(static_cast<Byte>(y >> (8 * lane)), 0, false),
                          pixelBytes == 2 && twice);
                row.y += 4;
                row.dst += 4 * bytesPerPixel;
            }
        } else if (mmx) {
            for (Word i = 0; i < width; i += 4) {
                const Word y = load_word(row.y);
                const Terms first = chroma_terms(uv, 4);
                const Terms second = chroma_terms(uv.offset(1), 4);
                const Terms third = phase ? chroma_terms(uv.offset(2), 4) : Terms{};
                const Word a = usesAlpha ? load_word(row.a) : 0;
                store(row.dst, mmx_color(static_cast<Byte>(y), first, a & 255));
                store(row.dst + bytesPerPixel, mmx_color(static_cast<Byte>(y >> 8), phase ? second : first, (a >> 8) & 255));
                store(row.dst + 2 * bytesPerPixel, mmx_color(static_cast<Byte>(y >> 16), second, (a >> 16) & 255));
                store(row.dst + 3 * bytesPerPixel, mmx_color(static_cast<Byte>(y >> 24), phase ? third : second, a >> 24));
                row.y += 4;
                row.a += usesAlpha ? 4 : 0;
                row.dst += 4 * bytesPerPixel;
                uv = uv.offset(2);
            }
        } else {
            Word remaining = width;
            if (phase) {
                const Terms terms = chroma_terms(uv, 0);
                const Byte y = load_byte(row.y++);
                const Word a = usesAlpha ? load_byte(row.a++) : 0;
                store(row.dst, scalar_color(y, terms, a, false), pixelBytes == 2 && twice);
                row.dst += bytesPerPixel;
                uv = uv.offset(1);
                --remaining;
            }
            while (remaining) {
                const Terms terms = chroma_terms(uv, 0);
                const bool paired = remaining >= 2;
                const Byte y0 = load_byte(row.y++);
                const Byte y1 = paired ? load_byte(row.y++) : 0;
                const Word a0 = usesAlpha ? load_byte(row.a++) : 0;
                store(row.dst, scalar_color(y0, terms, a0, false), pixelBytes == 2 && twice);
                row.dst += bytesPerPixel;
                if (paired) {
                    const Word a1 = usesAlpha ? load_byte(row.a++) : 0;
                    store(row.dst, scalar_color(y1, terms, a1, false), pixelBytes == 2 && twice);
                    row.dst += bytesPerPixel;
                }
                remaining -= paired ? 2 : 1;
                uv = uv.offset(1);
            }
        }
    }

    void bulk(Row& first, Row& second, Chroma& uv, Word width, Word phase) const {
        bulk_row(first, uv, width, phase);
        bulk_row(second, uv, width, phase);
        if (!neutral) uv = uv.offset(width >> 1);
    }
};

// 3000ed00/3000ed50 choose between source parity and destination alignment.
struct EdgeTiming {
    Word choice;

    void begin(Word height) {
        if ((choice & 1) && choice <= 0x2000) choice += 4 * height;
        else if ((choice & 1) || choice == 0) choice = 0x80;
    }

    Word prefix(Word parity, Word alignment) {
        if (alignment != parity) {
            if (bink::yuv_timestamp_status_3004f1d0 != 1) return parity;
            if (!(choice & 1)) {
                choice |= 4;
                bink::yuv_prefix_timestamp_30049104 = static_cast<Word>(__rdtsc());
            }
        }
        return choice & 2 ? alignment : parity;
    }

    void finish() {
        if (!(choice & 4)) return;
        const Word elapsed = static_cast<Word>(__rdtsc()) - bink::yuv_prefix_timestamp_30049104;
        bink::yuv_prefix_timestamp_30049104 = elapsed;
        if (!(choice & 2)) {
            choice = (elapsed << 8) | (choice & 0xfd) | 2;
            return;
        }
        const Word step = (choice >> 3) & 31;
        if (elapsed < (choice >> 8)) choice = step == 0 ? 3 : (8 * step - 1) & 0xf8;
        else choice = step == 31 ? 1 : (8 * step + 8) & 0xf8;
    }
};

EdgeTiming edgeTimings[9][2][2][2];

constexpr Word format_index(Format format) {
    return (static_cast<Word>(format) - static_cast<Word>(Format::bgrx)) / 0xe8;
}

void blit_rgb32(Format format, Byte* dst, Word dx, Word dy, Signed dstPitch, const Byte* src,
    Word sx, Word sy, Word width, Word height, Word srcPitch, Word srcHeight, const Byte* alpha, Word flags) {
    bink::select_yuv_chroma(flags);
    const Word mode = flags & modeMask;
    if (interpolated(mode)) {
        BinkNativeYuvRgb32Interpolated(dst, dx, dy, dstPitch, src, sx, sy, width, height,
                                        srcPitch, srcHeight, flags, alpha, static_cast<Word>(format));
        return;
    }
    const Word pixelBytes = pixel_bytes(format);
    Word target = address(dst);
    rebase_destination(target, dx, pixelBytes);
    const Word origin = target + pixelBytes * dx + static_cast<Word>(dstPitch) * dy;
    Word pitch = static_cast<Word>(dstPitch);
    if (mode == field) {
        sy >>= 1;
        height >>= 1;
        srcHeight >>= 1;
        srcPitch *= 2;
    }
    if (mode == field || mode == skipY || mode == doubleXSkipY) pitch *= 2;
    const RgbLanes blit(format, mode, flags);
    const Word firstY = sy * srcPitch + sx;
    Row first{origin, address(src) + firstY, address(alpha) + firstY};
    Row second = first.offset(pitch, srcPitch);
    const Word chromaPitch = srcPitch >> 1;
    Chroma uv = chroma_base(address(src), srcPitch, srcHeight, flags).offset((sy >> 1) * chromaPitch + (sx >> 1));
    const Word sourceRest = srcPitch - width;
    const Word targetRest = pitch - width * blit.bytesPerPixel;
    const Word chromaRest = chromaPitch - (width >> 1) - (width & sx & 1);
    const Signed last = static_cast<Signed>(sy + height - 1);
    if ((sy & 1) && static_cast<Signed>(sy) <= last) {
        blit.edge(first, second, uv, sx, width, false);
        first = first.offset(targetRest, sourceRest);
        second = first.offset(pitch, srcPitch);
        uv = uv.offset(chromaRest);
        ++sy;
    }

    const Word parity = width < (sx & 1) ? width : sx & 1;
    const Word alignment = width < ((0 - dx) & 3) ? width : (0 - dx) & 3;
    const Word bulkMask = blit.mmx && blit.neutral ? 7 : 3;
    auto& timing = edgeTimings[format_index(format)][blit.twice][blit.mmx][blit.neutral];
    timing.begin(height);
    while (static_cast<Signed>(sy) < last) {
        const Word prefix = timing.prefix(parity, alignment);
        if (prefix) blit.edge(first, second, uv, sx, prefix, true);
        const Word bulk = (width - prefix) & ~bulkMask;
        if (bulk) blit.bulk(first, second, uv, bulk, (sx + prefix) & 1);
        const Word suffix = width - prefix - bulk;
        if (suffix) blit.edge(first, second, uv, sx + prefix + bulk, suffix, true);
        timing.finish();
        first = second.offset(targetRest, sourceRest);
        second = first.offset(pitch, srcPitch);
        uv = uv.offset(chromaRest);
        sy += 2;
    }
    if (static_cast<Signed>(sy) <= last) blit.edge(first, second, uv, sx, width, false);
}

void blit_rgb32_mask(Format format, Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height, Word srcPitch,
    Word srcHeight, const Byte* alpha, Word flags) {
    bink::select_yuv_chroma(flags);
    const Word mode = flags & modeMask;
    if (interpolated(mode)) {
        BinkNativeYuvRgb32InterpolatedMask(dst, dx, dy, dstPitch, mask, maskPitch, src,
            width, height, srcPitch, srcHeight, flags, alpha, static_cast<Word>(format));
        return;
    }
    const Word origin = address(dst) + pixel_bytes(format) * dx + static_cast<Word>(dstPitch) * dy;
    const Word originalPitch = srcPitch;
    const Word originalHeight = height;
    const Word originalSrcHeight = srcHeight;
    const Word otherRow = mode == field ? maskPitch : 0;
    Word pitch = static_cast<Word>(dstPitch);
    if (mode == field) {
        height >>= 1;
        srcHeight >>= 1;
        srcPitch *= 2;
        maskPitch *= 2;
    }
    if (mode == field || mode == skipY || mode == doubleXSkipY) pitch *= 2;
    const RgbLanes blit(format, mode, flags);
    const Chroma base = chroma_base(address(src), srcPitch, srcHeight, flags);
    const Word chromaPitch = srcPitch >> 1;
    const Signed lastX = static_cast<Signed>(width - 1);
    const Signed lastY = static_cast<Signed>(height - 1);
    Word band = address(mask);
    for (Word y = 0; static_cast<Signed>(y + 15) <= lastY; y += 16, band += maskPitch) {
        const auto enabled = [band, otherRow](Word x) {
            const Word cell = band + (x >> 4);
            const Byte here = load_byte(cell);
            return otherRow ? (here | load_byte(cell + otherRow)) != 0 : here != 0;
        };
        const auto block = [&](Word x, Word count) {
            const Row start{origin + y * pitch + x * blit.bytesPerPixel,
                            address(src) + y * srcPitch + x, address(alpha) + y * srcPitch + x};
            const Chroma uvStart = base.offset((y >> 1) * chromaPitch + (x >> 1));
            for (Word line = 0; line != 16; line += 2) {
                Row first = start.offset(line * pitch, line * srcPitch);
                Row second = first.offset(pitch, srcPitch);
                Chroma uv = uvStart.offset((line >> 1) * chromaPitch);
                blit.bulk(first, second, uv, count, 0);
            }
        };
        Word x = 0;
        for (; static_cast<Signed>(x + 31) <= lastX; x += 32) {
            const bool left = enabled(x);
            const bool right = enabled(x + 16);
            if (left && right) block(x, 32);
            else if (left) block(x, 16);
            else if (right) block(x + 16, 16);
        }
        if (static_cast<Signed>(x + 15) <= lastX && enabled(x)) block(x, 16);
    }

    const Word right = width & 15;
    if (right) {
        const Word x = width - right;
        blit_rgb32(format, dst, dx + x * (blit.twice ? 2 : 1), dy, dstPitch, src,
                   x, 0, right, originalHeight, originalPitch, originalSrcHeight, alpha, flags);
    }
    if (height & 15) {
        const Word sourceY = static_cast<Word>(std::uint64_t{height & ~Word{15}} * originalHeight / height);
        const Word targetY = static_cast<Word>(std::uint64_t{sourceY} * (originalPitch * pitch) /
                                               (static_cast<Word>(dstPitch) * srcPitch));
        blit_rgb32(format, dst, dx, dy + targetY, dstPitch, src, 0, sourceY, width,
                   originalHeight - sourceY, originalPitch, originalSrcHeight, alpha, flags);
    }
}

} // namespace

void bink::rgb_interpolation_bulk(Word descriptor, YuvInterpolationPair& rows, Word width,
    bool doubleWidth, bool neutral, bool mmx, bool oddPhase) {
    const RgbLanes blit(static_cast<Format>(descriptor), doubleWidth, neutral, mmx);
    Row first{rows.dst0, rows.y0, rows.a0};
    Row second{rows.dst1, rows.y1, rows.a1};
    Chroma chroma{rows.u, rows.v};
    blit.bulk(first, second, chroma, width, oddPhase);
    rows = {first.dst, second.dst, first.y, second.y, chroma.u, chroma.v, first.a, second.a};
}

Word& bink::rgb_yuv_prefix_history(Word descriptor, bool doubleWidth, bool neutral, bool mmx) {
    return edgeTimings[format_index(static_cast<Format>(descriptor))][doubleWidth][mmx][neutral].choice;
}

extern "C" Signed __stdcall YUV_blit_32bpp(Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* src, Word sx, Word sy, Word width, Word height, Word srcPitch, Word srcHeight, Word flags) {
    blit_rgb32(Format::bgrx, dst, dx, dy, dstPitch, src, sx, sy, width, height, srcPitch, srcHeight, nullptr, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" Signed __stdcall YUV_blit_32rbpp(Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* src, Word sx, Word sy, Word width, Word height, Word srcPitch, Word srcHeight, Word flags) {
    blit_rgb32(Format::rgbx, dst, dx, dy, dstPitch, src, sx, sy, width, height, srcPitch, srcHeight, nullptr, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" Signed __stdcall YUV_blit_32abpp(Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* src, Word sx, Word sy, Word width, Word height, Word srcPitch, Word srcHeight,
    const Byte* alpha, Word flags) {
    blit_rgb32(Format::bgra, dst, dx, dy, dstPitch, src, sx, sy, width, height, srcPitch, srcHeight, alpha, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" Signed __stdcall YUV_blit_32rabpp(Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* src, Word sx, Word sy, Word width, Word height, Word srcPitch, Word srcHeight,
    const Byte* alpha, Word flags) {
    blit_rgb32(Format::rgba, dst, dx, dy, dstPitch, src, sx, sy, width, height, srcPitch, srcHeight, alpha, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" Signed __stdcall YUV_blit_32bpp_mask(Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height, Word srcPitch, Word srcHeight, Word flags) {
    blit_rgb32_mask(Format::bgrx, dst, dx, dy, dstPitch, mask, maskPitch, src, width, height, srcPitch, srcHeight, nullptr, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" Signed __stdcall YUV_blit_32rbpp_mask(Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height, Word srcPitch, Word srcHeight, Word flags) {
    blit_rgb32_mask(Format::rgbx, dst, dx, dy, dstPitch, mask, maskPitch, src, width, height, srcPitch, srcHeight, nullptr, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" Signed __stdcall YUV_blit_32abpp_mask(Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height, Word srcPitch, Word srcHeight,
    const Byte* alpha, Word flags) {
    blit_rgb32_mask(Format::bgra, dst, dx, dy, dstPitch, mask, maskPitch, src, width, height, srcPitch, srcHeight, alpha, flags);
    return bink::yuv_mmx_available_30041c30;
}

extern "C" Signed __stdcall YUV_blit_32rabpp_mask(Byte* dst, Word dx, Word dy, Signed dstPitch,
    const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height, Word srcPitch, Word srcHeight,
    const Byte* alpha, Word flags) {
    blit_rgb32_mask(Format::rgba, dst, dx, dy, dstPitch, mask, maskPitch, src, width, height, srcPitch, srcHeight, alpha, flags);
    return bink::yuv_mmx_available_30041c30;
}

#define BINK_RGB_BLIT(name, format) \
    extern "C" Signed __stdcall name(Byte* dst, Word dx, Word dy, Signed dstPitch, \
        const Byte* src, Word sx, Word sy, Word width, Word height, Word srcPitch, Word srcHeight, Word flags) { \
        blit_rgb32(Format::format, dst, dx, dy, dstPitch, src, sx, sy, width, height, srcPitch, srcHeight, nullptr, flags); \
        return bink::yuv_mmx_available_30041c30; \
    } \
    extern "C" Signed __stdcall name##_mask(Byte* dst, Word dx, Word dy, Signed dstPitch, \
        const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height, Word srcPitch, Word srcHeight, Word flags) { \
        blit_rgb32_mask(Format::format, dst, dx, dy, dstPitch, mask, maskPitch, src, width, height, srcPitch, srcHeight, nullptr, flags); \
        return bink::yuv_mmx_available_30041c30; \
    }

#define BINK_RGB_ALPHA_BLIT(name, format) \
    extern "C" Signed __stdcall name(Byte* dst, Word dx, Word dy, Signed dstPitch, \
        const Byte* src, Word sx, Word sy, Word width, Word height, Word srcPitch, Word srcHeight, \
        const Byte* alpha, Word flags) { \
        blit_rgb32(Format::format, dst, dx, dy, dstPitch, src, sx, sy, width, height, srcPitch, srcHeight, alpha, flags); \
        return bink::yuv_mmx_available_30041c30; \
    } \
    extern "C" Signed __stdcall name##_mask(Byte* dst, Word dx, Word dy, Signed dstPitch, \
        const Byte* mask, Word maskPitch, const Byte* src, Word width, Word height, Word srcPitch, Word srcHeight, \
        const Byte* alpha, Word flags) { \
        blit_rgb32_mask(Format::format, dst, dx, dy, dstPitch, mask, maskPitch, src, width, height, srcPitch, srcHeight, alpha, flags); \
        return bink::yuv_mmx_available_30041c30; \
    }

BINK_RGB_BLIT(YUV_blit_24bpp, bgr24)
BINK_RGB_BLIT(YUV_blit_24rbpp, rgb24)
BINK_RGB_BLIT(YUV_blit_16bpp, rgb16)
BINK_RGB_ALPHA_BLIT(YUV_blit_16a4bpp, rgb16a4)
BINK_RGB_ALPHA_BLIT(YUV_blit_16a1bpp, rgb16a1)

#undef BINK_RGB_ALPHA_BLIT
#undef BINK_RGB_BLIT
