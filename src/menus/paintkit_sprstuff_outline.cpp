#include "paintkit_sprstuff_outline.h"

#include <cstring>
#include <limits>
#include <new>
#include <utility>

namespace nr2003::paintkit::sprstuff {
namespace {

constexpr Word directPixels = 1;
constexpr Word writeDirectPixels = 0x10001;
constexpr Byte solidBit = 0x10;
constexpr Byte jumpCode = 0xff;
constexpr Word maxPixelWidth = std::numeric_limits<Word>::max() / 4;
constexpr Word maxSigned = std::numeric_limits<Int>::max();

struct Point {
    Int x;
    Int y;
};

Point operator+(Point lhs, Point rhs) {
    return {lhs.x + rhs.x, lhs.y + rhs.y};
}

constexpr Point directions[] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
constexpr Point paintSteps[] = {
    {0, 0}, {1, -1}, {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1},
};
// The stack table in 10024bd0 is indexed by 4 * dx + dy, biased by five.
constexpr Byte traceSteps[] = {7, 6, 5, 0, 8, 0, 4, 0, 1, 2, 3};

struct Edge {
    Point point;
    unsigned side;
};

Byte edgeBit(unsigned side) {
    return static_cast<Byte>(1u << side);
}

class Boundary {
public:
    Boundary(Byte* mask, Int width, Int height) : mask_(mask), width_(width), height_(height) {}

    std::size_t markEdges() {
        std::size_t count = 0;
        for (Int y = 0; y < height_; ++y) {
            for (Int x = 0; x < width_; ++x) {
                const Point point{x, y};
                Byte& entry = cell(point);
                if (!(entry & solidBit)) continue;
                for (unsigned side = 0; side < 4; ++side) {
                    if (solid(point + directions[side])) continue;
                    entry |= edgeBit(side);
                    ++count;
                }
            }
        }
        return count;
    }

    // 100247b0, 10024bd0: consume the first available edge in row/column/side order.
    // The mask keeps occupancy separate from the edges left to visit.
    Byte* encode(Byte* out) {
        for (Int y = 0; y < height_; ++y) {
            for (Int x = 0; x < width_; ++x) {
                const Point point{x, y};
                for (unsigned side = 0; side < 4; ++side) {
                    Edge edge{point, side};
                    if (!available(edge)) continue;
                    *out++ = jumpCode;
                    *out++ = static_cast<Byte>(x);
                    *out++ = static_cast<Byte>(x >> 8);
                    *out++ = static_cast<Byte>(y);
                    *out++ = static_cast<Byte>(y >> 8);
                    for (;;) {
                        cell(edge.point) &= static_cast<Byte>(~edgeBit(edge.side));
                        const unsigned first = (edge.side + ((edge.side & 1u) ? 3u : 1u)) & 3u;
                        Edge next = adjacent(edge, first);
                        if (!available(next)) {
                            next = adjacent(edge, (first + 2) & 3u);
                            if (!available(next)) break;
                        }
                        const Int dx = next.point.x - edge.point.x;
                        const Int dy = next.point.y - edge.point.y;
                        const Byte code = traceSteps[5 + 4 * dx + dy];
                        if (code) *out++ = code;
                        edge = next;
                    }
                }
            }
        }
        *out++ = 0;
        return out;
    }

private:
    Byte& cell(Point point) const {
        return mask_[static_cast<std::size_t>(point.y) * width_ + point.x];
    }

    bool solid(Point point) const {
        return point.x >= 0 && point.x < width_ && point.y >= 0 && point.y < height_ &&
               (cell(point) & solidBit);
    }

    bool available(Edge edge) const {
        return (cell(edge.point) & edgeBit(edge.side)) != 0;
    }

    // 10024d50: turn at the same cell, step straight, or turn at the diagonal.
    Edge adjacent(Edge edge, unsigned across) const {
        const Point straight = edge.point + directions[across];
        if (!solid(straight)) return {edge.point, across};
        const Point diagonal = straight + directions[edge.side];
        if (!solid(diagonal)) return {straight, edge.side};
        return {diagonal, (across + 2) & 3u};
    }

    Byte* mask_;
    Int width_;
    Int height_;
};

Byte* pixelRow(const PixelView& view, Word y) {
    return view.pixels + static_cast<Int>(view.pitch * y);
}

Word loadPixel(const Byte* pixel) {
    Word word;
    std::memcpy(&word, pixel, sizeof(word));
    return word;
}

void paintPixel(Byte* pixel, Word color) {
    const Word alpha = color >> 24;
    if (alpha == 0) return;
    if (alpha == 255) {
        std::memcpy(pixel, &color, sizeof(color));
        return;
    }
    const Word old = loadPixel(pixel);
    const Word weight = alpha + (alpha >> 7);
    Word blended = old & 0xff000000;
    for (unsigned shift = 0; shift < 24; shift += 8) {
        const Word source = (color >> shift) & 255;
        const Word destination = (old >> shift) & 255;
        blended |= ((source * weight + destination * (256 - weight)) >> 8) << shift;
    }
    std::memcpy(pixel, &blended, sizeof(blended));
}

Int signedCoordinate(const Byte* bytes) {
    const auto value = static_cast<std::uint16_t>(bytes[0] | (bytes[1] << 8));
    return static_cast<std::int16_t>(value);
}

Int addCoordinate(Int lhs, Int rhs) {
    return static_cast<Int>(static_cast<Word>(lhs) + static_cast<Word>(rhs));
}

} // namespace

// 10011b60, event 8976.
Word OutlineCache::build(Host* host, Word source, Word, Word threshold) {
    PixelLease lease(host);
    if (!lease.borrow(source, 0, directPixels)) return 0;
    const PixelView& view = lease.view;
    constexpr auto maxCells = std::numeric_limits<std::size_t>::max() / 4;
    if (view.width > maxPixelWidth || view.height > maxSigned ||
        (view.height && view.width > maxCells / view.height)) {
        lease.release();
        return 0;
    }

    const std::size_t cells = static_cast<std::size_t>(view.width) * view.height;
    std::unique_ptr<Byte[]> mask;
    if (cells) {
        mask.reset(new (std::nothrow) Byte[cells]);
        if (!mask) {
            lease.release();
            return 0;
        }
        Byte* sample = mask.get();
        for (Word y = 0; y < view.height; ++y) {
            const Byte* row = pixelRow(view, y);
            for (Word x = 0; x < view.width; ++x) {
                *sample++ = row[4 * x + 3] >= threshold ? solidBit : 0;
            }
        }
    }
    Boundary trace(mask.get(), static_cast<Int>(view.width), static_cast<Int>(view.height));
    const std::size_t edges = cells ? trace.markEdges() : 0;
    // The exposed edges form closed loops of at least four edges. Each loop
    // adds five start bytes and at most one step byte per later edge.
    if (edges > (static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()) - 1) / 2) {
        mask.reset();
        lease.release();
        return 0;
    }

    std::size_t slot = 1;
    while (slot < slots_.size() && slots_[slot].data) ++slot;
    if (slot == slots_.size()) slot = 0;
    free(static_cast<Int>(slot));
    std::unique_ptr<Byte[]> data(new (std::nothrow) Byte[2 * edges + 1]);
    if (!data) {
        mask.reset();
        lease.release();
        return 0;
    }
    if (edges) {
        slots_[slot].size = static_cast<std::size_t>(trace.encode(data.get()) - data.get());
    } else {
        data[0] = 0;
        slots_[slot].size = 1;
    }
    slots_[slot].data = std::move(data);
    mask.reset();
    lease.release();
    return static_cast<Word>(slot);
}

// 10011f40, event 8977.
Word OutlineCache::paint(Host* host, Word destination, Int slot, Word pattern,
                        Int x, Int y, Word phase, Word) const {
    const auto slotIndex = static_cast<std::size_t>(slot);
    if (slotIndex >= slots_.size()) return 0;
    const Path& path = slots_[slotIndex];
    if (!path.data) return 0;

    PixelLease target(host);
    PixelLease brush(host);
    const bool gotTarget = target.borrow(destination, 0, writeDirectPixels);
    const bool gotBrush = brush.borrow(pattern, 0, directPixels);
    Word result = 0;
    if (gotTarget && gotBrush) {
        const PixelView& dest = target.view;
        const PixelView& colors = brush.view;
        if (path.data && colors.width && colors.width <= maxPixelWidth &&
            (path.size == 1 ||
             (dest.width && dest.width <= maxPixelWidth && dest.height && dest.height <= maxSigned))) {
            Word index = phase % colors.width;
            Int currentX = 0;
            Int currentY = 0;
            Word paintX = 0;
            Word paintY = 0;
            for (const Byte* read = path.data.get(); *read; ++read) {
                const Byte code = *read;
                if (code == jumpCode) {
                    currentX = addCoordinate(x, signedCoordinate(read + 1));
                    currentY = addCoordinate(y, signedCoordinate(read + 3));
                    read += 4;
                } else if (code <= 8) {
                    currentX = addCoordinate(currentX, paintSteps[code].x);
                    currentY = addCoordinate(currentY, paintSteps[code].y);
                }
                // A rejected coordinate retains the last accepted value on that axis.
                if (static_cast<Word>(currentX) < dest.width) paintX = static_cast<Word>(currentX);
                if (static_cast<Word>(currentY) < dest.height) paintY = static_cast<Word>(currentY);
                paintPixel(pixelRow(dest, paintY) + 4 * paintX, loadPixel(colors.pixels + 4 * index));
                if (++index == colors.width) index = 0;
            }
            result = 1;
        }
    }
    // Both normal releases send update word zero. Do not send a separate damage event.
    brush.release();
    target.release();
    return result;
}

// 10012550 and 100125b0, events 8978 and 8979.
Word OutlineCache::free(Int slot) noexcept {
    const auto index = static_cast<std::size_t>(slot);
    if (index >= slots_.size()) return 0;
    slots_[index] = Path{};
    return 1;
}

Word OutlineCache::reset() noexcept {
    for (auto& slot : slots_) slot = Path{};
    return 1;
}

} // namespace nr2003::paintkit::sprstuff
