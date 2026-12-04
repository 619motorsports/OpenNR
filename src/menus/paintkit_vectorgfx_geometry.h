#pragma once

#include "paintkit_vectorgfx_state.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <variant>

namespace nr2003::paintkit::vectorgfx {

struct PolylinePoint {
    float x, y;
};

struct PolylineAffine {
    float xx, xy, yx, yy, tx, ty;
};

// Geometry only. This type is not a native vtable receiver.
class PolylineShape {
public:
    static std::unique_ptr<PolylineShape> copyPoints(const PolylinePoint* points, std::size_t count);
    static std::unique_ptr<PolylineShape> takePoints(std::unique_ptr<PolylinePoint[]> points, std::size_t count);
    PolylineShape(const PolylineShape&) = delete;
    PolylineShape& operator=(const PolylineShape&) = delete;

    std::size_t pointCount() const noexcept;
    // Curves require an in-range index. For a segment, any nonzero index selects its last point.
    const PolylinePoint& pointAt(std::size_t index) const noexcept;
    void copyEndpoints(PolylinePoint& first, PolylinePoint& last) const noexcept;
    void transform(const PolylineAffine& affine) noexcept;

private:
    struct Segment {
        explicit Segment(const PolylinePoint* source) noexcept;
        PolylinePoint points[2];
    };
    struct Curve {
        std::unique_ptr<PolylinePoint[]> points;
        std::size_t count;
    };

    explicit PolylineShape(const PolylinePoint* points) noexcept;
    explicit PolylineShape(Curve curve) noexcept;
    PolylinePoint* data() noexcept;

    std::variant<Segment, Curve> storage_;
};

// Owns the staged geometry, not the subscriber or the draw lists.
class PolylineGeometry {
public:
    class Node {
    public:
        const Node* next() const noexcept { return next_; }
        PolylineShape* shape() const noexcept { return shape_.get(); }

    private:
        Node() = default;
        Node* next_;
        Node* previous_;
        std::unique_ptr<PolylineShape> shape_;
        friend class PolylineGeometry;
    };

    PolylineGeometry();
    ~PolylineGeometry();
    PolylineGeometry(const PolylineGeometry&) = delete;
    PolylineGeometry& operator=(const PolylineGeometry&) = delete;

    void append(std::unique_ptr<PolylineShape> shape);
    // For a closed path with both arrays present, count must be positive.
    void appendClosed(VectorStyleState& style, std::int32_t count, const float* x, const float* y);
    void appendFromOffset(VectorStyleState& style, std::int32_t count, const float* x, const float* y);
    void appendOpen(VectorStyleState& style, std::int32_t count, const float* x, const float* y);
    void appendSpline(const VectorStyleState& style, std::int32_t count,
                      const float* x, const float* y, bool use_offset);
    void clearAndResetOffset(VectorStyleState& style) noexcept;
    const Node* first() const noexcept { return sentinel_->next_; }
    const Node* sentinel() const noexcept { return sentinel_.get(); }
    std::size_t shapeCount() const noexcept { return count_; }

private:
    void appendPath(VectorStyleState& style, std::int32_t count, const float* x, const float* y, bool prepend);
    void clear() noexcept;

    std::unique_ptr<Node> sentinel_;
    std::size_t count_ = 0;
};

bool receiveVectorGeometry(PolylineGeometry& geometry, VectorStyleState& style, const play50::Packet& packet);

} // namespace nr2003::paintkit::vectorgfx
