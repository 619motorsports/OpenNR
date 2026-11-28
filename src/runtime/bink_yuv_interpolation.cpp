#include "bink_yuv_interpolation.h"
#include "bink_state.h"
#include "bink_yuv_setup.h"

#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Signed = std::int32_t;
using bink::YuvInterpolationPair;

static_assert(sizeof(void*) == sizeof(Word));

constexpr Word swapChroma = 0x10000;
constexpr Word neutralChroma = 0x20000;
constexpr Word disableMmx = 0x40000;
constexpr Word modeMask = 0x70000000;
constexpr Word doubleXMode = 0x40000000;
constexpr Word firstDescriptor = 0x3003db98;
constexpr Word descriptorStride = 0xe8;

enum Format { bgrx, rgbx, bgra, rgba, bgr24, rgb24, rgb16, argb4444, argb1555, yuy2, uyvy };
constexpr Word pixelBytes[] = {4, 4, 4, 4, 3, 3, 2, 2, 2, 2, 2};

Word address(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
Byte load_byte(Word p) { return *reinterpret_cast<const Byte*>(p); }
void store_byte(Word p, Byte x) { *reinterpret_cast<Byte*>(p) = x; }

template <class T>
T load(Word p) {
    T value;
    std::memcpy(&value, reinterpret_cast<const void*>(p), sizeof(value));
    return value;
}

template <class T>
void store(Word p, T value) {
    std::memcpy(reinterpret_cast<void*>(p), &value, sizeof(value));
}

Word ticks() { return static_cast<Word>(__rdtsc()); }
Word min(Word a, Word b) { return a < b ? a : b; }

// 3000e770 retains one RAD allocation. Every setup resets the row split.
struct Scratch {
    void* allocation;
    Word capacity;
    Word split;

    void set_width(Word bytes) {
        split = (bytes + 31) & ~Word{31};
        if (2 * split > capacity) {
            if (allocation) bink::free_300010a0(allocation);
            allocation = nullptr;
            allocation = bink::allocate_30001020(2 * split);
            capacity = 2 * split;
        }
    }
};

Scratch scratch;
Word cloneHistory[11][2][2][2];

enum class Conversion { direct, scratch };

// 3000e7d0 and 3000ebd0. The two measured calls use the same converter.
struct RowSelection {
    Word& history;
    Conversion conversion = Conversion::scratch;
    bool measuring = false;

    void choose(Word height) {
        if (bink::yuv_timestamp_status_3004f1d0 != 1) return;
        if ((history & 1) && history <= 0x2000) {
            history += 4 * height;
            conversion = history & 2 ? Conversion::scratch : Conversion::direct;
        } else {
            history = 0x82;
            measuring = true;
            conversion = Conversion::direct;
        }
    }

    void sample(Word elapsed) {
        if (history & 2) {
            history = (history & 0xfd) | (elapsed << 8);
            conversion = Conversion::scratch;
            return;
        }
        const Word step = (history >> 2) & 63;
        if (elapsed < (history >> 8)) {
            if (!step) {
                history = 3;
                measuring = false;
                return;
            }
            history = 4 * (step - 1) | 2;
        } else {
            if (step == 63) {
                history = 1;
                conversion = Conversion::direct;
                measuring = false;
                return;
            }
            history = 4 * (step + 1) | 2;
        }
        conversion = Conversion::direct;
    }
};

// 3000ed00/3000ed50 share these history words with ordinary blits.
void begin_prefix(Word& history, Word height) {
    if ((history & 1) && history <= 0x2000) history += 4 * height;
    else if ((history & 1) || !history) history = 0x80;
}

Word edge_prefix(Word& history, bool measuringRows, Word parity, Word alignment) {
    if (!measuringRows && parity != alignment) {
        if (bink::yuv_timestamp_status_3004f1d0 != 1) return parity;
        if (!(history & 1)) {
            history |= 4;
            bink::yuv_prefix_timestamp_30049104 = ticks();
        }
    }
    return history & 2 ? alignment : parity;
}

void finish_prefix(Word& history) {
    if (!(history & 4)) return;
    const Word elapsed = ticks() - bink::yuv_prefix_timestamp_30049104;
    bink::yuv_prefix_timestamp_30049104 = elapsed;
    if (!(history & 2)) {
        history = (elapsed << 8) | (history & 0xfd) | 2;
        return;
    }
    const Word step = (history >> 3) & 31;
    if (elapsed < (history >> 8)) history = !step ? 3 : 8 * (step - 1);
    else history = step == 31 ? 1 : 8 * (step + 1);
}

struct Terms { Signed blue, green, red; };

Terms chroma_terms(Word u, Word v) {
    const Byte ub = load_byte(u);
    const Byte vb = load_byte(v);
    const auto* table = bink::yuv_chroma_and_clip_30045ce8;
    return {static_cast<Signed>(table[ub]), static_cast<Signed>(table[512 + ub] + table[256 + vb]),
            static_cast<Signed>(table[768 + vb])};
}

Word packed_pixel(bool reversed, Word y0, Word y1, Word u, Word v) {
    return reversed ? u | y0 << 8 | v << 16 | y1 << 24 : y0 | u << 8 | y1 << 16 | v << 24;
}

void copy_row(Word dst, Word src, Word bytes) {
    __movsd(reinterpret_cast<unsigned long*>(dst), reinterpret_cast<const unsigned long*>(src), bytes >> 2);
    const Word end = bytes & ~Word{3};
    __movsb(reinterpret_cast<Byte*>(dst + end), reinterpret_cast<const Byte*>(src + end), bytes & 3);
}

struct Blit {
    Format format;
    Word descriptor;
    Word baseBytes;
    Word bytes;
    bool isPacked;
    bool reversed;
    bool doubleX;
    bool neutral;
    bool mmx;

    Blit(Format format, Word flags)
        : format(format), descriptor(firstDescriptor + descriptorStride * format),
          baseBytes(pixelBytes[format]), bytes(baseBytes * ((flags & modeMask) == doubleXMode ? 2 : 1)),
          isPacked(format >= yuy2), reversed(format == rgbx || format == rgba || format == rgb24 || format == uyvy),
          doubleX(bytes != baseBytes), neutral((flags & neutralChroma) != 0),
          mmx(bink::yuv_mmx_available_30041c30 != 0 && !(flags & disableMmx)) {}

    Word bulk_width() const { return mmx && neutral != isPacked ? 8 : 4; }

    Word& prefix_history() const {
        return isPacked ? bink::packed_yuv_prefix_history(reversed, doubleX, neutral, mmx)
                        : bink::rgb_yuv_prefix_history(descriptor, doubleX, neutral, mmx);
    }

    RowSelection setup(Word width, Word height, Word flags) const {
        bink::select_yuv_chroma(flags);
        scratch.set_width(bytes * width);
        RowSelection lane{cloneHistory[format][doubleX][neutral][mmx]};
        lane.choose(height);
        return lane;
    }

    Word rgb_edge_pixel(Byte y, const Terms& c, Word alpha) const {
        if (baseBytes == 2) {
            Word color;
            if (neutral) color = bink::yuv_gray_pixel_30048904[y];
            else {
                const Signed luma = bink::yuv_luma_3004b538[y];
                const Signed blue = luma + c.blue;
                color = (blue < -256 ? 0 : bink::yuv_blue_30044c7c.middle()[blue]) |
                        bink::yuv_green_30043454.middle()[luma + c.green] |
                        bink::yuv_red_30044068.middle()[luma + c.red];
            }
            if (format == argb4444) return color | bink::yuv_high_nibble_3004d168[alpha];
            if (format == argb1555) return color | ((alpha & 128) << 8);
            return color;
        }
        if (neutral) return bink::yuv_gray_rgb24_30048d04[y] | (alpha << 24);
        const auto* table = bink::yuv_clip_for_luma_3004b118[y];
        const Word b = table[c.blue];
        const Word g = table[c.green];
        const Word r = table[c.red];
        const Word mask = baseBytes == 3 ? 255 : ~Word{0};
        return ((reversed ? r : b) & mask) | ((g & mask) << 8) |
               (((reversed ? b : r) & mask) << 16) | (alpha << 24);
    }

    void put_rgb(Word dst, Word pixel) const {
        if (baseBytes == 4) store(dst, pixel);
        else if (baseBytes == 2) store(dst, static_cast<std::uint16_t>(pixel));
        else if (neutral) {
            store(dst, static_cast<std::uint16_t>(pixel));
            store_byte(dst + 2, static_cast<Byte>(pixel));
        } else {
            store_byte(dst, static_cast<Byte>(pixel));
            store_byte(dst + 1, static_cast<Byte>(pixel >> 8));
            store_byte(dst + 2, static_cast<Byte>(pixel >> 16));
        }
    }

    void rgb_edge(YuvInterpolationPair& row, Word width, Word x, Word pitch, bool pair) const {
        const bool alpha = format == bgra || format == rgba || format == argb4444 || format == argb1555;
        for (Word i = 0; i < width; ++i, ++x) {
            const Terms terms = neutral ? Terms{} : chroma_terms(row.u, row.v);
            const auto write = [&](Word& dst, Word& y, Word& a) {
                const Byte sample = load_byte(y++);
                const Word opacity = alpha ? load_byte(a++) : 0;
                const Word pixel = rgb_edge_pixel(sample, terms, opacity);
                put_rgb(dst, pixel);
                if (doubleX) put_rgb(dst + baseBytes, pixel);
                put_rgb(dst + pitch, pixel);
                if (doubleX) put_rgb(dst + pitch + baseBytes, pixel);
                dst += bytes;
            };
            write(row.dst0, row.y0, row.a0);
            if (pair) write(row.dst1, row.y1, row.a1);
            if (!neutral && (x & 1)) { ++row.u; ++row.v; }
        }
    }

    void packed_edge(YuvInterpolationPair& row, Word width, Word pitch, bool pair) const {
        const Word count = (width + static_cast<Word>(pair)) >> 1;
        for (Word i = 0; i < count; ++i) {
            const Byte u = neutral ? 128 : load_byte(row.u++);
            const Byte v = neutral ? 128 : load_byte(row.v++);
            const auto write = [&](Word& dst, Word& y) {
                const Byte first = load_byte(y);
                const Byte second = load_byte(y + 1);
                const Word word0 = packed_pixel(reversed, first, doubleX ? first : second, u, v);
                store(dst, word0);
                if (doubleX) {
                    const Word word1 = packed_pixel(reversed, second, second, u, v);
                    store(dst + 4, word1);
                    store(dst + pitch, word0);
                    store(dst + pitch + 4, word1);
                } else store(dst + pitch, word0);
                y += 2;
                dst += 2 * bytes;
            };
            write(row.dst0, row.y0);
            if (pair) write(row.dst1, row.y1);
        }
    }

    void edge(YuvInterpolationPair& row, Word width, Word x, Word pitch, bool pair) const {
        if (isPacked) packed_edge(row, width, pitch, pair);
        else rgb_edge(row, width, x, pitch, pair);
    }

    void packed_scalar_row(Word dst, Word y, Word u, Word v, Word width) const {
        if (neutral) {
            for (Word i = 0; i < width; i += 2) {
                const Byte y0 = load_byte(y + i), y1 = load_byte(y + i + 1);
                store(dst, packed_pixel(reversed, y0, doubleX ? y0 : y1, 128, 128));
                if (doubleX) store(dst + 4, packed_pixel(reversed, y1, y1, 128, 128));
                dst += 2 * bytes;
            }
        } else if (doubleX && !reversed) {
            for (Word i = 0; i < width; i += 4) {
                const Word c = i >> 1;
                const Byte v0 = load_byte(v + c);
                const Byte y0 = load_byte(y + i), u0 = load_byte(u + c);
                store(dst, packed_pixel(false, y0, y0, u0, v0));
                const Byte y1 = load_byte(y + i + 1), v1 = load_byte(v + c + 1);
                store(dst + 4, packed_pixel(false, y1, y1, u0, v0));
                const Byte y2 = load_byte(y + i + 2), u1 = load_byte(u + c + 1);
                store(dst + 8, packed_pixel(false, y2, y2, u1, v1));
                const Byte y3 = load_byte(y + i + 3);
                store(dst + 12, packed_pixel(false, y3, y3, u1, v1));
                dst += 16;
            }
        } else if (doubleX) {
            // The scalar UYVY lane latches the high copy of Y2 before storing Y1.
            for (Word i = 0; i < width; i += 4) {
                const Word c = i >> 1;
                const Byte y0 = load_byte(y + i), v0 = load_byte(v + c), u0 = load_byte(u + c);
                store(dst, packed_pixel(true, y0, y0, u0, v0));
                const Byte y1 = load_byte(y + i + 1), y2high = load_byte(y + i + 2);
                store(dst + 4, packed_pixel(true, y1, y1, u0, v0));
                const Byte v1 = load_byte(v + c + 1), y2low = load_byte(y + i + 2), u1 = load_byte(u + c + 1);
                store(dst + 8, packed_pixel(true, y2low, y2high, u1, v1));
                const Byte y3 = load_byte(y + i + 3);
                store(dst + 12, packed_pixel(true, y3, y3, u1, v1));
                dst += 16;
            }
        } else {
            for (Word i = 0; i < width; i += 4) {
                const Word c = i >> 1;
                const Byte y1 = load_byte(y + i + 1), v1 = load_byte(v + c + 1);
                const Byte v0 = load_byte(v + c), y3 = load_byte(y + i + 3);
                store(dst, packed_pixel(reversed, load_byte(y + i), y1, load_byte(u + c), v0));
                store(dst + 4, packed_pixel(reversed, load_byte(y + i + 2), y3, load_byte(u + c + 1), v1));
                dst += 8;
            }
        }
    }

    void packed_mmx_regular(Word dst, Word y, Word u, Word v, Word width) const {
        const Word step = neutral ? 4 : 8;
        for (Word i = 0; i < width; i += step) {
            const Word c = i >> 1;
            const Word cb = neutral ? 0x8080 : load<Word>(u + c);
            const Word cr = neutral ? 0x8080 : load<Word>(v + c);
            const auto luma = neutral ? load<Word>(y + i) : load<std::uint64_t>(y + i);
            const auto pair = [&](Word offset) {
                return packed_pixel(reversed, static_cast<Byte>(luma >> (16 * offset)),
                                    static_cast<Byte>(luma >> (16 * offset + 8)),
                                    static_cast<Byte>(cb >> (8 * offset)), static_cast<Byte>(cr >> (8 * offset)));
            };
            store(dst, pair(0) | (std::uint64_t{pair(1)} << 32));
            if (!neutral) store(dst + 8, pair(2) | (std::uint64_t{pair(3)} << 32));
            dst += step * 2;
        }
    }

    void packed_mmx_double(const YuvInterpolationPair& row, Word width) const {
        for (Word i = 0; i < width; i += 4) {
            const Word c = i >> 1;
            const Word cb = neutral ? 0x8080 : load<std::uint16_t>(row.u + c);
            const Word cr = neutral ? 0x8080 : load<std::uint16_t>(row.v + c);
            const auto write = [&](Word dst, Word y) {
                const Word luma = load<Word>(y + i);
                const auto pair = [&](Word offset) {
                    const Byte y0 = static_cast<Byte>(luma >> (16 * offset));
                    const Byte y1 = static_cast<Byte>(luma >> (16 * offset + 8));
                    const Byte u = static_cast<Byte>(cb >> (8 * offset));
                    const Byte v = static_cast<Byte>(cr >> (8 * offset));
                    return packed_pixel(reversed, y0, y0, u, v) |
                           (std::uint64_t{packed_pixel(reversed, y1, y1, u, v)} << 32);
                };
                dst += i * 4;
                if (neutral && reversed) {
                    store(dst, pair(0));
                    store(dst + 8, pair(1));
                } else {
                    store(dst + 8, pair(1));
                    store(dst, pair(0));
                }
            };
            write(row.dst1, row.y1);
            write(row.dst0, row.y0);
        }
    }

    void convert(YuvInterpolationPair& row, Word width, bool odd) const {
        if (!isPacked) {
            bink::rgb_interpolation_bulk(descriptor, row, width, doubleX, neutral, mmx, odd);
            return;
        }
        if (!mmx) {
            packed_scalar_row(row.dst0, row.y0, row.u, row.v, width);
            packed_scalar_row(row.dst1, row.y1, row.u, row.v, width);
        } else if (doubleX) packed_mmx_double(row, width);
        else {
            packed_mmx_regular(row.dst0, row.y0, row.u, row.v, width);
            packed_mmx_regular(row.dst1, row.y1, row.u, row.v, width);
        }
        row.dst0 += bytes * width;
        row.dst1 += bytes * width;
        row.y0 += width;
        row.y1 += width;
        if (!neutral) { row.u += width >> 1; row.v += width >> 1; }
    }

    void bulk(YuvInterpolationPair& row, Word width, Word pitch, bool odd, RowSelection& lane) const {
        const Word start = lane.measuring ? ticks() : 0;
        const Word dst0 = row.dst0, dst1 = row.dst1;
        Word converted;
        if (lane.conversion == Conversion::direct) {
            const auto original = row;
            convert(row, width, odd);
            converted = row.dst0 - dst0;
            row = original;
            row.dst0 += pitch;
            row.dst1 += pitch;
            convert(row, width, odd);
        } else {
            const Word first = address(scratch.allocation);
            const Word second = first + scratch.split;
            row.dst0 = first;
            row.dst1 = second;
            convert(row, width, odd);
            converted = row.dst0 - first;
            copy_row(dst0, first, converted);
            copy_row(dst0 + pitch, first, converted);
            copy_row(dst1, second, converted);
            copy_row(dst1 + pitch, second, converted);
        }
        row.dst0 = dst0 + converted;
        row.dst1 = dst1 + converted;
        if (lane.measuring) lane.sample(ticks() - start);
    }
};

struct Source {
    const Byte* pixels;
    const Byte* alpha;
    Word pitch;
    Word height;
    Word flags;

    YuvInterpolationPair rows(Word dst, Word dstPitch, Word sx, Word sy) const {
        const Word p = address(pixels);
        const Word half = pitch >> 1;
        const Word offset = sy * pitch + sx;
        const Word first = p + pitch * height + (sy >> 1) * half + (sx >> 1);
        const Word second = first + half * (height >> 1);
        const Word a = address(alpha) + offset;
        const bool swap = (flags & swapChroma) != 0;
        return {dst, dst + dstPitch, p + offset, p + offset + pitch,
                swap ? first : second, swap ? second : first, a, a + pitch};
    }
};

void next_pair(YuvInterpolationPair& row, Word pitch, Word srcPitch, Word dstRest,
               Word srcRest, Word uvRest) {
    row.dst0 = row.dst1 + dstRest;
    row.dst1 = row.dst0 + pitch;
    row.y0 = row.y1 + srcRest;
    row.y1 = row.y0 + srcPitch;
    row.a0 = row.a1 + srcRest;
    row.a1 = row.a0 + srcPitch;
    row.u += uvRest;
    row.v += uvRest;
}

// 3000dbc0: special single/paired edges bracket the selected bulk converter.
void whole(Format format, Word dst, Word dx, Word dy, Word pitch, const Source& src,
           Word sx, Word sy, Word width, Word height) {
    const Blit blit(format, src.flags);
    const Word alignment = dst & 3;
    if (blit.baseBytes == 2 && alignment == 2) {
        dst -= 2;
        ++dx;
    } else if (blit.baseBytes == 3 && alignment) {
        const Word rebase = 4 - alignment;
        dst -= 3 * rebase;
        dx += rebase;
    }
    const Word origin = dst + blit.baseBytes * dx + pitch * dy;
    auto lane = blit.setup(width, height, src.flags);
    const Word step = 2 * pitch;
    auto row = src.rows(origin, step, sx, sy);
    const Word srcRest = src.pitch - width;
    const Word dstRest = step - width * blit.bytes;
    const Word uvRest = (src.pitch >> 1) - (width >> 1) - ((width & sx) & 1);
    const Signed last = static_cast<Signed>(sy + height - 1);
    if ((sy & 1) && static_cast<Signed>(sy) <= last) {
        blit.edge(row, width, sx, pitch, false);
        row.dst0 += dstRest;
        row.dst1 = row.dst0 + step;
        row.y0 += srcRest;
        row.y1 = row.y0 + src.pitch;
        row.a0 += srcRest;
        row.a1 = row.a0 + src.pitch;
        row.u += uvRest;
        row.v += uvRest;
        ++sy;
    }
    auto& history = blit.prefix_history();
    begin_prefix(history, height);
    const Word parity = min(sx & 1, width);
    const Word leading = min((0 - dx) & 3, width);
    while (static_cast<Signed>(sy) < last) {
        const Word prefix = edge_prefix(history, lane.measuring, parity, leading);
        const Word bulk = (width - prefix) & ~(blit.bulk_width() - 1);
        const Word suffix = width - prefix - bulk;
        if (prefix) blit.edge(row, prefix, sx, pitch, true);
        if (bulk) blit.bulk(row, bulk, pitch, ((sx + prefix) & 1) != 0, lane);
        if (suffix) blit.edge(row, suffix, sx + prefix + bulk, pitch, true);
        finish_prefix(history);
        next_pair(row, step, src.pitch, dstRest, srcRest, uvRest);
        sy += 2;
    }
    if (static_cast<Signed>(sy) <= last) blit.edge(row, width, sx, pitch, false);
}

Word mul_div(Word a, Word b, Word denominator) {
    return static_cast<Word>(std::uint64_t{a} * b / denominator);
}

// 300168a0: stage both setup widths before traversing the 16x16 mask grid.
void masked(Format format, Word dst, Word dx, Word dy, Word pitch, Word mask, Word maskPitch,
            const Source& src, Word width, Word height) {
    const Blit blit(format, src.flags);
    const Word origin = dst + blit.baseBytes * dx + pitch * dy;
    static_cast<void>(blit.setup(16, height, src.flags));
    auto lane = blit.setup(32, height, src.flags);
    const Word step = 2 * pitch;
    const Word blocksX = width >> 4;
    const Word blocksY = height >> 4;
    for (Word by = 0; by < blocksY; ++by) {
        const Word band = by * 16;
        const Word maskRow = mask + by * maskPitch;
        for (Word bx = 0; bx < blocksX; bx += 2) {
            const bool left = load_byte(maskRow + bx) != 0;
            const bool right = bx + 1 < blocksX && load_byte(maskRow + bx + 1) != 0;
            if (!left && !right) continue;
            const Word x = (bx + !left) * 16;
            const Word count = left && right ? 32 : 16;
            auto row = src.rows(origin + band * step + x * blit.bytes, step, x, band);
            const Word dstRest = step - count * blit.bytes;
            const Word srcRest = src.pitch - count;
            const Word uvRest = (src.pitch >> 1) - (count >> 1);
            for (Word pair = 0; pair != 8; ++pair) {
                blit.bulk(row, count, pitch, false, lane);
                next_pair(row, step, src.pitch, dstRest, srcRest, uvRest);
            }
        }
    }
    if (width & 15) {
        const Word x = width & ~Word{15};
        whole(format, dst, dx + (blit.doubleX ? 2 * x : x), dy, pitch, src, x, 0, width - x, height);
    }
    if (height & 15) {
        const Word y = height & ~Word{15};
        const Word targetY = mul_div(y, src.pitch * step, pitch * src.pitch);
        whole(format, dst, dx, dy + targetY, pitch, src, 0, y, width, height - y);
    }
}

Format rgb_format(Word descriptor) {
    return static_cast<Format>((descriptor - firstDescriptor) / descriptorStride);
}

} // namespace

extern "C" void __cdecl BinkNativeYuvPackedInterpolated(
    Word reversed, Byte* dst, Word dx, Word dy, Signed dstPitch, const Byte* src, Word sx, Word sy,
    Word width, Word height, Word srcPitch, Word srcHeight, Word flags) {
    whole(reversed ? uyvy : yuy2, address(dst), dx, dy, static_cast<Word>(dstPitch),
          {src, nullptr, srcPitch, srcHeight, flags}, sx, sy, width, height);
}

extern "C" void __cdecl BinkNativeYuvPackedInterpolatedMask(
    Word reversed, Byte* dst, Word dx, Word dy, Signed dstPitch, const Byte* mask, Word maskPitch,
    const Byte* src, Word width, Word height, Word srcPitch, Word srcHeight, Word flags) {
    masked(reversed ? uyvy : yuy2, address(dst), dx, dy, static_cast<Word>(dstPitch), address(mask),
           maskPitch, {src, nullptr, srcPitch, srcHeight, flags}, width, height);
}

extern "C" void __cdecl BinkNativeYuvRgb32Interpolated(
    Byte* dst, Word dx, Word dy, Signed dstPitch, const Byte* src, Word sx, Word sy, Word width,
    Word height, Word srcPitch, Word srcHeight, Word flags, const Byte* alpha, Word descriptor) {
    whole(rgb_format(descriptor), address(dst), dx, dy, static_cast<Word>(dstPitch),
          {src, alpha, srcPitch, srcHeight, flags}, sx, sy, width, height);
}

extern "C" void __cdecl BinkNativeYuvRgb32InterpolatedMask(
    Byte* dst, Word dx, Word dy, Signed dstPitch, const Byte* mask, Word maskPitch, const Byte* src,
    Word width, Word height, Word srcPitch, Word srcHeight, Word flags, const Byte* alpha, Word descriptor) {
    masked(rgb_format(descriptor), address(dst), dx, dy, static_cast<Word>(dstPitch), address(mask),
           maskPitch, {src, alpha, srcPitch, srcHeight, flags}, width, height);
}
