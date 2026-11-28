#include "paintkit_vectorgfx_subdivision.h"

#include "../core/x87_trig.h"

#include <cstring>

namespace nr2003::paintkit::vectorgfx {
namespace {

// 10007604 and 10007672 round each sum before 10007B80 halves it.
template<bool FirstRow = false>
void storeMidpoint(PolylinePoint& midpoint, const PolylinePoint& first,
                   const PolylinePoint& second) noexcept {
    const long double sum_y = FirstRow ? static_cast<long double>(second.y) + first.y
                                       : static_cast<long double>(first.y) + second.y;
    const long double sum_x = static_cast<long double>(first.x) + second.x;
    PolylinePoint sum;
    core::binding_store_float(&sum.x, sum_x);
    core::binding_store_float(&sum.y, sum_y);

    const long double half_y = static_cast<long double>(sum.y) / 2.0L;
    const long double half_x = static_cast<long double>(sum.x) / 2.0L;
    core::binding_store_float(&midpoint.x, half_x);
    core::binding_store_float(&midpoint.y, half_y);
}

bool exceedsThreshold(const PolylinePoint& previous, const PolylinePoint& current,
                      const float& squared_threshold) noexcept {
    const long double dx = static_cast<long double>(previous.x) - current.x;
    const long double dy = static_cast<long double>(previous.y) - current.y;
    const long double dy_squared = dy * dy;
    const long double dx_squared = dx * dx;
    const long double distance = dy_squared + dx_squared;

    // 100076D1 / 10007704 compare without rounding the distance to float.
    // FCOMP sets neither C0 nor C3 only for an ordered greater-than result.
    unsigned short status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status)
                     : "t"(distance), "m"(squared_threshold) : "st");
    return (status & 0x4100u) == 0;
}

struct ArrayPoints {
    const PolylinePoint* points;
    const PolylinePoint& operator()(std::size_t index) const noexcept { return points[index]; }
};

template<class PointAt>
void subdivide(PointAt point_at, std::size_t count, const float& squared_threshold,
               SubdividedCurves& output) {
    const auto center = count - 1;
    const auto last = 2 * center;
    PolylinePoint local[7];
    std::unique_ptr<PolylinePoint[]> heap;
    if (count > 4) heap.reset(new PolylinePoint[last + 1]);
    auto* points = heap ? heap.get() : local;

    // 100075EC interleaves the input controls with the first midpoint row.
    const auto* first = &point_at(0);
    for (std::size_t i = 0; i < center; ++i) {
        const auto& second = point_at(i + 1);
        std::memcpy(points + 2 * i, first, sizeof *first);
        storeMidpoint<true>(points[2 * i + 1], *first, second);
        first = &second;
    }
    std::memcpy(points + last, first, sizeof *first);

    // 10007651 narrows the active row, leaving the child controls at its edges.
    bool left_ready = true, right_ready = true;
    for (std::size_t left = 2, right = last - 2; left <= right; ++left, --right) {
        PolylinePoint old_left, old_right;
        if (left_ready) std::memcpy(&old_left, points + left, sizeof old_left);
        if (right_ready) std::memcpy(&old_right, points + right, sizeof old_right);
        for (auto i = left; i <= right; i += 2)
            storeMidpoint(points[i], points[i - 1], points[i + 1]);

        if (left_ready && exceedsThreshold(old_left, points[left], squared_threshold))
            left_ready = false;
        if (right_ready && exceedsThreshold(old_right, points[right], squared_threshold))
            right_ready = false;
    }

    // 10007728 processes the left half first. Both halves include the center.
    if (left_ready) output.push_back(PolylineShape::copyPoints(points, count));
    else subdivide(ArrayPoints{points}, count, squared_threshold, output);

    if (right_ready) output.push_back(PolylineShape::copyPoints(points + center, count));
    else subdivide(ArrayPoints{points + center}, count, squared_threshold, output);
}

} // namespace

void appendSubdividedCurves(const PolylineShape& shape, float squared_threshold,
                            SubdividedCurves& output) {
    const auto count = shape.pointCount();
    if (count == 2) return; // Segment slot at 100038A0 leaves the list unchanged.
    subdivide([&shape](std::size_t index) -> const PolylinePoint& { return shape.pointAt(index); },
              count, squared_threshold, output);
}

} // namespace nr2003::paintkit::vectorgfx
