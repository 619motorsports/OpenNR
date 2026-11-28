#include "paintkit_vectorgfx_raster.h"

#include <cstring>
#include <limits>

namespace nr2003::paintkit::vectorgfx {
namespace {

float spillFloat(long double value) noexcept {
    float stored;
    __asm__ volatile("fstps %0" : "=m"(stored) : "t"(value) : "st");
    return stored;
}

// 1000C595 passes a binary64 to the CRT's downward rounding operation.
double floorCoordinate(long double value) noexcept {
    double argument;
    __asm__ volatile("fstpl %0" : "=m"(argument) : "t"(value) : "st");
    constexpr unsigned short floor_control = 0x173f;
    unsigned short saved;
    double rounded;
    __asm__ volatile("fnstcw %0; fldcw %3; fldl %2; frndint; fstpl %1; fldcw %0"
                     : "=m"(saved), "=m"(rounded) : "m"(argument), "m"(floor_control));
    return rounded;
}

// 1000CB58 chops to signed 64 bits and returns the low 32 bits.
std::int32_t truncateWord(long double value) noexcept {
    unsigned short saved;
    __asm__ volatile("fnstcw %0" : "=m"(saved));
    const auto chop = static_cast<unsigned short>(saved | 0x0c00);
    std::int64_t integer;
    __asm__ volatile("fldcw %3; fistpll %0; fldcw %2"
                     : "=m"(integer) : "t"(value), "m"(saved), "m"(chop) : "st");
    return static_cast<std::int32_t>(static_cast<Word>(integer));
}

long double absolute(long double value) noexcept {
    __asm__("fabs" : "+t"(value));
    return value;
}

unsigned short compare(long double value, double limit) noexcept {
    unsigned short status;
    __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status)
                     : "t"(value), "m"(limit) : "st");
    return status;
}

constexpr unsigned short below = 0x0100;
constexpr unsigned short equal = 0x4000;

std::int32_t roundPixel(float value) noexcept {
    return truncateWord(floorCoordinate(static_cast<long double>(value) + 0.5L));
}

PolylinePoint subtract(const PolylinePoint& a, const PolylinePoint& b) noexcept {
    return {spillFloat(static_cast<long double>(a.x) - b.x),
            spillFloat(static_cast<long double>(a.y) - b.y)};
}

long double cross(const PolylinePoint& a, const PolylinePoint& b) noexcept {
    return static_cast<long double>(a.x) * b.y - static_cast<long double>(a.y) * b.x;
}

struct ClipHits {
    int on_segment = 0;
    int before = 0;
    int after = 0;
};

void clipEdge(PolylinePoint& first, PolylinePoint& last, const PolylinePoint& edge_start,
              const PolylinePoint& edge_end, bool move_first, ClipHits& hits) noexcept {
    const auto line = subtract(last, first);
    const auto edge = subtract(edge_end, edge_start);
    const auto delta = subtract(first, edge_start);
    const auto determinant = cross(line, edge);
    const auto divisor = spillFloat(determinant);
    if (compare(absolute(determinant), 1e-5) & below) return;

    const auto along_edge = cross(line, delta) / divisor;
    const auto along_line = spillFloat(cross(edge, delta) / divisor);
    if ((compare(along_edge, 0.0) & below) || !(compare(along_edge, 1.0) & below)) return;
    if (compare(along_line, 0.0) & below) {
        ++hits.before;
    } else if (!(compare(along_line, 1.0) & (equal | below))) {
        ++hits.after;
    } else {
        ++hits.on_segment;
        const auto dx = (static_cast<long double>(last.x) - first.x) * along_line;
        const auto dy = spillFloat(static_cast<long double>(last.y) - first.y);
        const auto scaled_y = spillFloat(static_cast<long double>(dy) * along_line);
        const PolylinePoint point{spillFloat(dx + first.x),
                                  spillFloat(static_cast<long double>(scaled_y) + first.y)};
        (move_first ? first : last) = point;
    }
}

bool clipSegment(const VectorRasterSurface& surface, PolylinePoint& first, PolylinePoint& last) noexcept {
    const auto y = truncateWord(floorCoordinate(first.y));
    const auto x = truncateWord(floorCoordinate(first.x));
    if (x >= 0 && x < surface.width && y >= 0 && y < surface.height) {
        const auto x2 = truncateWord(floorCoordinate(last.x));
        // 10005D29 checks the first Y again, not the second Y.
        if (x2 >= 0 && x2 < surface.width) return true;
    }

    const bool rightward = !(compare(last.x, first.x) & (equal | below));
    const bool downward = !(compare(last.y, first.y) & (equal | below));
    const auto right = spillFloat(static_cast<long double>(surface.width) - 1.0L);
    const auto bottom = spillFloat(static_cast<long double>(surface.height) - 1.0L);
    const PolylinePoint top_left{0, 0}, top_right{right, 0};
    const PolylinePoint bottom_left{0, bottom}, bottom_right{right, bottom};
    ClipHits hits;
    clipEdge(first, last, top_left, bottom_left, rightward, hits);
    clipEdge(first, last, top_right, top_left, downward, hits);
    clipEdge(first, last, bottom_right, top_right, !rightward, hits);
    clipEdge(first, last, bottom_left, bottom_right, !downward, hits);
    if (!hits.on_segment && (!hits.before || !hits.after)) return false;
    first = {spillFloat(floorCoordinate(static_cast<long double>(first.x) + 0.5L)),
             spillFloat(floorCoordinate(static_cast<long double>(first.y) + 0.5L))};
    last = {spillFloat(floorCoordinate(static_cast<long double>(last.x) + 0.5L)),
            spillFloat(floorCoordinate(static_cast<long double>(last.y) + 0.5L))};
    return true;
}

struct PixelSpan {
    const VectorRasterSurface& surface;
    std::int64_t lower, upper;

    void write(std::int32_t x, std::int32_t y, Word color) const noexcept {
        const auto offset = static_cast<std::int64_t>(y) * surface.pitch +
                            static_cast<std::int64_t>(x) * static_cast<std::int64_t>(sizeof(Word));
        // Keep native linear addressing without writing outside the locked rows.
        if (offset >= lower && offset <= upper && offset >= std::numeric_limits<std::ptrdiff_t>::min() &&
            offset <= std::numeric_limits<std::ptrdiff_t>::max())
            std::memcpy(surface.pixels + static_cast<std::ptrdiff_t>(offset), &color, sizeof color);
    }
};

void plotSegment(const PixelSpan& pixels, const VectorRecord& record,
                 const PolylinePoint& start, const PolylinePoint& end) noexcept {
    PolylinePoint first{spillFloat(roundPixel(start.x)), spillFloat(roundPixel(start.y))};
    PolylinePoint last{spillFloat(roundPixel(end.x)), spillFloat(roundPixel(end.y))};
    if (!clipSegment(pixels.surface, first, last)) return;

    const long double dx = static_cast<long double>(last.x) - first.x;
    const long double dy = static_cast<long double>(last.y) - first.y;
    auto& index = pixels.surface.stroke_color_index;
    const auto count = static_cast<std::int32_t>(record.primary_colors.size());
    if (static_cast<std::int32_t>(index) >= count) index = 1;
    const auto mode = record.render_flags & 0xA;
    if (count == 1 && mode != 2) return;

    const int x_direction = (compare(dx, 0.0) & below) ? -1 : 1;
    const int y_direction = (compare(dy, 0.0) & below) ? -1 : 1;
    unsigned short magnitude_status;
    __asm__ volatile("fabs; fxch; fabs; fxch; fcompp; fnstsw %%ax" : "=a"(magnitude_status)
                     : "t"(dy), "u"(dx) : "st", "st(1)");
    const bool x_major = (magnitude_status & below) != 0;
    const auto major_start = floorCoordinate(x_major ? first.x : first.y);
    const auto major_end = floorCoordinate(x_major ? last.x : last.y);
    const auto length = truncateWord(absolute(static_cast<long double>(major_end) - major_start));
    const auto minor_start = floorCoordinate(x_major ? first.y : first.x);
    const auto minor_end = floorCoordinate(x_major ? last.y : last.x);
    const auto slope = spillFloat((static_cast<long double>(minor_end) - minor_start) / length);
    if ((mode != 2 && mode != 0xA) || count == 0) return;

    const float step_x = x_major ? static_cast<float>(x_direction) : slope;
    const float step_y = x_major ? slope : static_cast<float>(y_direction);
    for (auto i = 0; i < length; ++i) {
        const Word selected = mode == 2 ? 0 : index++;
        const auto y = roundPixel(first.y);
        const auto x = roundPixel(first.x);
        if (selected < record.primary_colors.size())
            pixels.write(x, y, record.primary_colors[selected]);
        if (mode == 0xA && static_cast<std::int32_t>(index) >= count) index = 1;
        if (x_major) {
            first.y = spillFloat(static_cast<long double>(first.y) + step_y);
            first.x = spillFloat(static_cast<long double>(first.x) + step_x);
        } else {
            first.x = spillFloat(static_cast<long double>(first.x) + step_x);
            first.y = spillFloat(static_cast<long double>(first.y) + step_y);
        }
    }
}

} // namespace

void strokeVectorRecord(const VectorRasterSurface& surface, const VectorRecord& record) {
    if (!(record.render_flags & 0xA) || !surface.pixels || surface.width <= 0 || surface.height <= 0)
        return;
    const auto row_offset = static_cast<std::int64_t>(surface.height - 1) * surface.pitch;
    const auto row_bytes = surface.pitch < 0 ? -static_cast<std::int64_t>(surface.pitch) : surface.pitch;
    const PixelSpan pixels{surface, row_offset < 0 ? row_offset : 0,
                          (row_offset > 0 ? row_offset : 0) + row_bytes - static_cast<std::int64_t>(sizeof(Word))};
    for (const auto& shape : record.generated) {
        const auto count = shape->pointCount();
        for (std::size_t i = 1; i < count; ++i)
            plotSegment(pixels, record, shape->pointAt(i - 1), shape->pointAt(i));
    }

    if (!(record.render_flags & 4) || record.generated.empty()) return;
    PolylinePoint first{}, last{}, unused{};
    record.generated.front()->copyEndpoints(first, unused);
    record.generated.back()->copyEndpoints(unused, last);
    if (!(compare(first.x, last.x) & equal) || !(compare(first.y, last.y) & equal))
        plotSegment(pixels, record, first, last);
}

} // namespace nr2003::paintkit::vectorgfx
