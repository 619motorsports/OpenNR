#include "paintkit_sprstuff_channels.h"

#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>

namespace nr2003::paintkit::sprstuff {
namespace {

constexpr Int softFill = 1;
constexpr Int hardFill = 2;
constexpr Int boundsOnly = 20;
constexpr Word suppressDamage = 0x100000;

Word loadPixel(const Byte* pixel) {
    Word value;
    std::memcpy(&value, pixel, sizeof(value));
    return value;
}

void storePixel(Byte* pixel, Word value) {
    std::memcpy(pixel, &value, sizeof(value));
}

// The native linear 32-bit views use width as the row stride, not pitch.
Byte* pixelAt(const PixelView& view, Int x, Int y) {
    return view.pixels + (view.width * static_cast<Word>(y) + static_cast<Word>(x)) * 4;
}

struct Bounds {
    Int left, top, right = -1, bottom = -1;

    void include(Int x, Int y) {
        left = std::min(left, x);
        top = std::min(top, y);
        right = std::max(right, x);
        bottom = std::max(bottom, y);
    }
};

struct Span {
    std::int16_t y, first, last, dy;
};

// 1001fd90 uses the same bounded scanline stack in all three fill modes.
void fill(const PixelView& source, const PixelView& destination, Byte* visited, Bounds& bounds,
          Int seedX, Int seedY, Int mode, Int tolerance, Word flags,
          const std::array<Int, 4>& color, Int patternSide, const Word* pattern) {
    const Int width = static_cast<Int>(source.width);
    const Int height = static_cast<Int>(source.height);
    Word compareMask = 0;
    constexpr unsigned compareShift[]{24, 0, 8, 16}; // Flag nibbles select A, B, G, R.
    for (unsigned n = 0; n < 4; ++n) {
        if (flags & (0xfu << (4 * n))) compareMask |= 0xffu << compareShift[n];
    }
    const Word seed = loadPixel(pixelAt(source, seedX, seedY)) & compareMask;
    Word replaceMask = 0;
    Word replacement = 0;
    for (unsigned n = 0; n < color.size(); ++n) {
        if (color[n] < 0) continue;
        replaceMask |= 0xffu << (8 * n);
        replacement |= (static_cast<Word>(color[n]) & 0xff) << (8 * n);
    }

    std::array<Span, 10000> stack;
    std::size_t size = 0;
    const auto push = [&](Int y, Int first, Int last, Int dy) {
        if (size == stack.size() || y + dy < 0 || y + dy >= height) return;
        stack[size++] = {static_cast<std::int16_t>(y), static_cast<std::int16_t>(first),
                         static_cast<std::int16_t>(last), static_cast<std::int16_t>(dy)};
    };
    push(seedY, seedX, seedX, 1);
    push(seedY + 1, seedX, seedX, -1);

    while (size != 0) {
        const auto [parentY, first, last, dy] = stack[--size];
        const Int y = parentY + dy;
        Byte* const row = visited + source.width * static_cast<Word>(y);
        const auto distance = [&](Int x) {
            if (row[x]) return -1;
            const Word pixel = loadPixel(pixelAt(source, x, y)) & compareMask;
            if (tolerance == 0) return pixel == seed ? 0 : -1;
            Int delta = 0;
            for (unsigned shift = 0; shift < 32; shift += 8) {
                const Int a = static_cast<Int>((pixel >> shift) & 0xff);
                const Int b = static_cast<Int>((seed >> shift) & 0xff);
                const Int difference = std::abs(a - b);
                if (difference >= tolerance) return -1;
                delta = std::max(delta, difference);
            }
            return delta;
        };
        const auto paint = [&](Int x, Int delta) {
            if (mode == hardFill) {
                Byte* const pixel = pixelAt(destination, x, y);
                storePixel(pixel, (loadPixel(pixel) & ~replaceMask) | replacement);
            } else if (mode == softFill) {
                Byte* const pixel = pixelAt(destination, x, y);
                const Word weight = static_cast<Word>(256 - (delta * 256) / tolerance);
                for (unsigned n = 0; n < color.size(); ++n) {
                    if (color[n] < 0) continue;
                    const Word difference = static_cast<Word>(color[n]) - pixel[n];
                    pixel[n] = static_cast<Byte>(pixel[n] + ((difference * weight) >> 8));
                }
            }
            row[x] = 1;
            bounds.include(x, y);
        };
        const auto paintBorder = [&](Int x) {
            if (patternSide == 0 || row[x]) return;
            const Int index = patternSide == 1 ? 0 : (y % patternSide) * patternSide + x % patternSide;
            storePixel(pixelAt(destination, x, y), pattern[index]);
            bounds.include(x, y);
        };

        Int x = first;
        for (; x >= 0; --x) {
            const Int delta = distance(x);
            if (delta < 0) break;
            paint(x, delta);
        }
        if (x >= 0) paintBorder(x);

        Int start = x + 1;
        if (x < first) {
            // The left sweep proved [start, first] belongs to this run.
            if (start < first) push(y, start, first - 1, -dy);
            x = first + 1;
        } else {
            for (++x; x <= last && distance(x) < 0; ++x) paintBorder(x);
            if (x > last) continue;
            start = x;
        }

        for (;;) {
            for (; x < width; ++x) {
                const Int delta = distance(x);
                if (delta < 0) break;
                paint(x, delta);
            }
            if (x < width) paintBorder(x);
            push(y, start, x - 1, dy);
            if (x > last + 1) push(y, last + 1, x - 1, -dy);

            for (++x; x <= last && distance(x) < 0; ++x) paintBorder(x);
            if (x > last) break;
            start = x;
        }
    }
}

template<std::size_t N>
Word send(Host* host, Word command, const std::array<Word, N>& words) {
    struct {
        play50::Packet header;
        std::array<Word, N> args;
    } packet{{static_cast<Word>(sizeof(play50::Packet) + sizeof(words)), command, static_cast<Word>(N)}, words};
    return host->vtable->send(host, &packet.header);
}

} // namespace

void channelRaster(Host* host, Word sourceId, Word destinationId, Int red, Int green, Int blue,
                   Int alpha, Word flags, Int x, Int y, Int mode, Int tolerance,
                   Int* left, Int* top, Int patternCount, const Word* pattern) {
    if (patternCount > 0 && !pattern) return;
    // The native floor(sqrt(count)) fits exactly in this integer range.
    const Int patternSide = patternCount > 0 ? static_cast<Int>(std::sqrt(static_cast<double>(patternCount))) : 0;
    if (mode == 0) mode = hardFill;

    PixelLease source(host);
    PixelLease destination(host);
    const bool haveDestination = destination.borrow(destinationId, 0, 0x10001);
    const bool haveSource = source.borrow(sourceId, 0, 1);
    if (!haveDestination || !haveSource) return;

    Int alphaMode = static_cast<Int>(send(host, 0x895b, std::array<Word, 2>{destinationId, 0}));
    if (alpha >= 0) {
        alphaMode = std::min(alphaMode, alpha == 0 ? 1 : alpha == 255 ? 2 : 0);
        if (mode == softFill && tolerance != 0) alphaMode = 0;
    }

    const Int width = static_cast<Int>(source.view.width);
    const Int height = static_cast<Int>(source.view.height);
    if (static_cast<Int>(destination.view.width) < width ||
        static_cast<Int>(destination.view.height) < height || x < 0 || y < 0 || x >= width || y >= height) return;

    Bounds bounds{width, height};
    {
        auto visited = std::unique_ptr<Byte[]>(new (std::nothrow) Byte[source.view.width * source.view.height]{});
        // The native deallocator assumes the scratch allocation succeeded.
        if (!visited) return;
        if (mode == softFill && tolerance == 0) mode = hardFill;
        if (mode == softFill || mode == hardFill || mode == boundsOnly) {
            fill(source.view, destination.view, visited.get(), bounds, x, y, mode, tolerance,
                 flags, {blue, green, red, alpha}, patternSide, pattern);
        }
    }

    if (left && top) {
        send(host, 0x8955, std::array<Word, 5>{destinationId, static_cast<Word>(bounds.left),
            static_cast<Word>(bounds.top), static_cast<Word>(bounds.right + 1 - bounds.left),
            static_cast<Word>(bounds.bottom + 1 - bounds.top)});
        send(host, 0x8901, std::array<Word, 2>{destinationId, 0});
        *left = bounds.left;
        *top = bounds.top;
    } else if (!(flags & suppressDamage)) {
        send(host, 0x8948, std::array<Word, 6>{destinationId, 0, static_cast<Word>(bounds.left),
            static_cast<Word>(bounds.top), static_cast<Word>(bounds.right + 1), static_cast<Word>(bounds.bottom + 1)});
    }
    send(host, 0x895c, std::array<Word, 3>{destinationId, 0, static_cast<Word>(alphaMode)});
}

} // namespace nr2003::paintkit::sprstuff
