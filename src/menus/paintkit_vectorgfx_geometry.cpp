#include "../platform/msvc_alias.h"
#include "paintkit_vectorgfx_geometry.h"

#include "../core/x87_trig.h"

#include <cstring>
#include <new>
#include <utility>

namespace nr2003::paintkit::vectorgfx {
namespace {

NR_ASSERT_LAYOUT_32((sizeof(PolylinePoint) == 8 && offsetof(PolylinePoint, y) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(PolylineAffine) == 24 && offsetof(PolylineAffine, xy) == 4 &&
              offsetof(PolylineAffine, yx) == 8 && offsetof(PolylineAffine, yy) == 12 &&
              offsetof(PolylineAffine, tx) == 16 && offsetof(PolylineAffine, ty) == 20), "");

// Load both coordinates before writing to possibly overlapping fields.
void storeInput(const float* x, const float* y, float* out_x, float* out_y) noexcept {
    const long double next_y = *static_cast<const volatile float*>(y);
    const long double next_x = *static_cast<const volatile float*>(x);
    core::binding_store_float(out_x, next_x);
    core::binding_store_float(out_y, next_y);
}

void copyOffset(const VectorStyleState& style, PolylinePoint& point) noexcept {
    std::memcpy(&point.x, &style.offset_x, sizeof(float));
    std::memcpy(&point.y, &style.offset_y, sizeof(float));
}

void storeSplineControl(PolylinePoint& control, const PolylinePoint& base,
                        const PolylinePoint& first, const PolylinePoint& second) noexcept {
    constexpr auto one_sixth = 0x1.555556p-3f; // 10015120
    const long double dy = static_cast<long double>(first.y) - second.y;
    const volatile float dx = static_cast<long double>(first.x) - second.x;
    const volatile float tx = static_cast<long double>(dx) * one_sixth;
    core::binding_store_float(&control.x, static_cast<long double>(tx) + base.x);
    core::binding_store_float(&control.y, dy * one_sixth + base.y);
}

void transformPoint(PolylinePoint& point, const PolylineAffine& affine, bool first_segment_point) {
    const long double x = point.x, y = point.y;
    const auto yx = x * affine.yx;
    const auto yy = affine.yy * y;
    const auto next_y = (yx + yy) + affine.ty;
    long double next_x;
    if (first_segment_point) {
        const auto xx = x * affine.xx;
        const auto xy = affine.xy * y;
        next_x = (xx + xy) + affine.tx;
    } else {
        const auto xy = affine.xy * y;
        const auto xx = x * affine.xx;
        next_x = (xy + xx) + affine.tx;
    }
    core::binding_store_float(&point.x, next_x);
    core::binding_store_float(&point.y, next_y);
}

} // namespace

PolylineShape::Segment::Segment(const PolylinePoint* source) noexcept {
    std::memcpy(points, source, sizeof points);
}

PolylineShape::PolylineShape(const PolylinePoint* points) noexcept
    : storage_(std::in_place_type<Segment>, points) {}

PolylineShape::PolylineShape(Curve curve) noexcept : storage_(std::move(curve)) {}

std::unique_ptr<PolylineShape> PolylineShape::copyPoints(const PolylinePoint* points, std::size_t count) {
    // 10003B80 copies two points inline, or owns a distinct buffer for a curve.
    if (count < 2) return nullptr;
    if (count == 2) return std::unique_ptr<PolylineShape>(new (std::nothrow) PolylineShape(points));
    auto shape = std::unique_ptr<PolylineShape>(new (std::nothrow) PolylineShape(Curve{nullptr, count}));
    if (shape) {
        auto& curve = std::get<Curve>(shape->storage_);
        curve.points.reset(new PolylinePoint[count]);
        std::memcpy(curve.points.get(), points, count * sizeof(PolylinePoint));
    }
    return shape;
}

std::unique_ptr<PolylineShape> PolylineShape::takePoints(std::unique_ptr<PolylinePoint[]> points,
                                                         std::size_t count) {
    if (!points || count < 3) return nullptr;
    return std::unique_ptr<PolylineShape>(new (std::nothrow) PolylineShape(Curve{std::move(points), count}));
}

std::size_t PolylineShape::pointCount() const noexcept {
    const auto* curve = std::get_if<Curve>(&storage_);
    return curve ? curve->count : 2;
}

const PolylinePoint& PolylineShape::pointAt(std::size_t index) const noexcept {
    const auto* segment = std::get_if<Segment>(&storage_);
    return segment ? segment->points[index != 0] : std::get<Curve>(storage_).points[index];
}

void PolylineShape::copyEndpoints(PolylinePoint& first, PolylinePoint& last) const noexcept {
    std::memmove(&first, &pointAt(0), sizeof first);
    std::memmove(&last, &pointAt(pointCount() - 1), sizeof last);
}

PolylinePoint* PolylineShape::data() noexcept {
    auto* segment = std::get_if<Segment>(&storage_);
    return segment ? segment->points : std::get<Curve>(storage_).points.get();
}

void PolylineShape::transform(const PolylineAffine& affine) noexcept {
    auto* const points = data();
    auto count = pointCount();
    if (count == 2) {
        transformPoint(points[0], affine, true); // 10003840
        transformPoint(points[1], affine, false);
    } else {
        while (count) transformPoint(points[--count], affine, false); // 10003A70
    }
}

PolylineGeometry::PolylineGeometry() : sentinel_(new Node) {
    sentinel_->next_ = sentinel_.get();
    sentinel_->previous_ = sentinel_.get();
}

PolylineGeometry::~PolylineGeometry() {
    clear();
}

void PolylineGeometry::append(std::unique_ptr<PolylineShape> shape) {
    if (!shape) return;
    auto* const node = new Node;
    node->next_ = sentinel_.get();
    node->previous_ = sentinel_->previous_;
    sentinel_->previous_ = node;
    node->previous_->next_ = node;
    node->shape_ = std::move(shape);
    ++count_;
}

void PolylineGeometry::appendClosed(VectorStyleState& style, std::int32_t count,
                                    const float* x, const float* y) {
    if (!x || !y) return;
    PolylinePoint pair[2];
    for (std::int32_t i = 1; i < count; ++i) {
        storeInput(x + i - 1, y + i - 1, &pair[0].x, &pair[0].y);
        storeInput(x + i, y + i, &pair[1].x, &pair[1].y);
        append(PolylineShape::copyPoints(pair, 2));
    }
    storeInput(x, y, &pair[1].x, &pair[1].y);
    storeInput(x + count - 1, y + count - 1, &pair[0].x, &pair[0].y);
    std::memcpy(&style.offset_x, &pair[0].x, sizeof(float));
    std::memcpy(&style.offset_y, &pair[0].y, sizeof(float));
    append(PolylineShape::copyPoints(pair, 2));
}

void PolylineGeometry::clear() noexcept {
    // 10003DA0 destroys all shapes first, then removes the nodes front to back.
    auto* const end = sentinel_.get();
    for (auto* node = end->next_; node != end; node = node->next_) node->shape_.reset();
    auto* node = end->next_;
    while (node != end) {
        auto* const next = node->next_;
        node->previous_->next_ = next;
        next->previous_ = node->previous_;
        delete node;
        --count_;
        node = next;
    }
}

void PolylineGeometry::clearAndResetOffset(VectorStyleState& style) noexcept {
    clear();
    static_cast<volatile float&>(style.offset_x) = 0.0f;
    static_cast<volatile float&>(style.offset_y) = 0.0f;
}

void PolylineGeometry::appendPath(VectorStyleState& style, std::int32_t count,
                                  const float* x, const float* y, bool prepend) {
    if (!x || !y || count <= 0) return;
    const auto total = static_cast<std::size_t>(count) + (prepend ? 1u : 0u);
    if (total == 1) {
        storeInput(x, y, &style.offset_x, &style.offset_y);
        return;
    }

    PolylinePoint pair[2];
    std::unique_ptr<PolylinePoint[]> buffer;
    if (total > 2) buffer.reset(new PolylinePoint[total]);
    auto* point = buffer ? buffer.get() : pair;
    if (prepend) copyOffset(style, *point++);
    for (std::int32_t i = 0; i < count; ++i) {
        storeInput(x + i, y + i, &style.offset_x, &style.offset_y);
        copyOffset(style, *point++);
    }
    if (buffer) {
        append(PolylineShape::takePoints(std::move(buffer), total));
    } else {
        append(PolylineShape::copyPoints(pair, 2));
    }
}

void PolylineGeometry::appendFromOffset(VectorStyleState& style, std::int32_t count,
                                        const float* x, const float* y) {
    appendPath(style, count, x, y, true);
}

void PolylineGeometry::appendOpen(VectorStyleState& style, std::int32_t count,
                                  const float* x, const float* y) {
    appendPath(style, count, x, y, false);
}

// 10002C31 stages with the offset as the first tangent point; 10002E6D uses only input points.
void PolylineGeometry::appendSpline(const VectorStyleState& style, std::int32_t count,
                                    const float* x, const float* y, bool use_offset) {
    if (!x || !y || count <= (use_offset ? 2 : 3)) return;
    PolylinePoint previous, start, end, next;
    std::int32_t index = 0;
    if (use_offset) {
        copyOffset(style, previous);
    } else {
        storeInput(x, y, &previous.x, &previous.y);
        ++index;
    }
    storeInput(x + index, y + index, &start.x, &start.y);
    ++index;
    storeInput(x + index, y + index, &end.x, &end.y);
    for (++index; index < count; ++index) {
        storeInput(x + index, y + index, &next.x, &next.y);
        PolylinePoint points[4];
        points[0] = start;
        storeSplineControl(points[1], start, end, previous);
        storeSplineControl(points[2], end, start, next);
        points[3] = end;
        append(PolylineShape::copyPoints(points, 4));
        previous = start;
        start = end;
        end = next;
    }
}

bool receiveVectorGeometry(PolylineGeometry& geometry, VectorStyleState& style, const play50::Packet& packet) {
    if (packet.size < sizeof packet) return false;
    if (packet.id == 0x9dd8) { // 10001F71
        geometry.clearAndResetOffset(style);
        return true;
    }
    switch (packet.id) {
        case 0x9dd7: case 0x9dda: case 0x9ddb: case 0x9de4: case 0x9de5: break;
        default: return false;
    }
    if (packet.size < sizeof packet + 3 * sizeof(Word)) return true;
    const auto* words = reinterpret_cast<const Word*>(&packet + 1);
    const auto count = static_cast<std::int32_t>(words[0]);
    const auto* x = reinterpret_cast<const float*>(words[1]);
    const auto* y = reinterpret_cast<const float*>(words[2]);
    switch (packet.id) {
        case 0x9dd7: // 10001DE2
            if (count > 0) geometry.appendClosed(style, count, x, y);
            break;
        case 0x9dda: geometry.appendFromOffset(style, count, x, y); break; // 10001FA6
        case 0x9ddb: geometry.appendOpen(style, count, x, y); break;       // 10002069
        case 0x9de4: case 0x9de5: geometry.appendSpline(style, count, x, y, packet.id == 0x9de4); break;
    }
    return true;
}

} // namespace nr2003::paintkit::vectorgfx
