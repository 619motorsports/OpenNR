#include "paintkit_vectorgfx_raster.h"

#include "../core/x87_trig.h"

#include <algorithm>
#include <cstring>

namespace nr2003::paintkit::vectorgfx {
namespace {

struct FillEdge {
    const VectorRecord* record;
    float top_y;
    float x;
    float step;
    std::int32_t first_row;
    std::int32_t rows_left;
    std::size_t tie_order;
};

// 1000C595 spills to double and rounds down under the CRT control word.
double floorDouble(double value) noexcept {
    constexpr unsigned short floor_control = 0x173f;
    unsigned short caller_control;
    double rounded;
    __asm__ volatile("fwait; fnstcw %0; fldcw %2; fldl %3; frndint; fstpl %1; fldcw %0"
                     : "=&m"(caller_control), "=m"(rounded)
                     : "m"(floor_control), "m"(value) : "st");
    return rounded;
}

std::int32_t truncateLowWord(long double value) noexcept {
    unsigned short caller_control;
    __asm__ volatile("fwait; fnstcw %0" : "=m"(caller_control));
    const auto truncate_control = static_cast<unsigned short>(caller_control | 0x0c00);
    std::int64_t result;
    __asm__ volatile("fldcw %3; fistpll %0; fldcw %2"
                     : "=m"(result) : "t"(value), "m"(caller_control), "m"(truncate_control) : "st");
    return static_cast<std::int32_t>(static_cast<Word>(result));
}

double roundedCoordinate(float value) noexcept {
    return floorDouble(static_cast<long double>(value) + 0.5L);
}

bool orderedUnequal(float first, float last) noexcept {
    unsigned short status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status)
                     : "t"(first), "m"(last) : "st");
    return (status & 0x4000u) == 0;
}

void registerEdge(std::vector<FillEdge>& edges, const VectorRecord& record,
                  const PolylinePoint& first, const PolylinePoint& last) {
    const bool reverse = last.y < first.y;
    const auto& top = reverse ? last : first;
    const auto& bottom = reverse ? first : last;
    float start_y;
    core::binding_store_float(&start_y, roundedCoordinate(top.y));
    const auto rows = truncateLowWord(static_cast<long double>(roundedCoordinate(bottom.y)) - start_y);
    if (rows <= 0) return;

    FillEdge edge{&record, top.y, 0.0f, 0.0f, 0, rows, edges.size()};
    core::binding_store_float(&edge.x, roundedCoordinate(top.x));
    const long double run = static_cast<long double>(roundedCoordinate(bottom.x)) - edge.x;
    core::binding_store_float(&edge.step, run / static_cast<long double>(rows));
    edge.first_row = truncateLowWord(roundedCoordinate(start_y));
    edges.push_back(edge);
}

void registerRecord(std::vector<FillEdge>& edges, const VectorRecord& record) {
    if ((record.render_flags & 1u) == 0) return;
    for (const auto& shape : record.generated) {
        const auto count = shape->pointCount();
        for (std::size_t i = 1; i < count; ++i)
            registerEdge(edges, record, shape->pointAt(i - 1), shape->pointAt(i));
    }
    if ((record.render_flags & 4u) != 0 && !record.generated.empty()) {
        PolylinePoint first, last, unused;
        if (record.generated.size() == 1) {
            record.generated.front()->copyEndpoints(first, last);
        } else {
            record.generated.front()->copyEndpoints(first, unused);
            record.generated.back()->copyEndpoints(unused, last);
        }
        if (orderedUnequal(last.x, first.x) || orderedUnequal(first.y, last.y))
            registerEdge(edges, record, last, first);
    }
}

class SpanWriter {
public:
    explicit SpanWriter(const VectorRasterSurface& surface) : surface_(surface) {}

    void write(std::int32_t y, std::int32_t first, std::int32_t end, const VectorRecord& record) {
        if (y < 0 || y >= surface_.height) return;
        first = std::max(first, 0);
        end = std::min(end, surface_.width);
        if (first >= end) return;
        auto* output = surface_.pixels + static_cast<std::ptrdiff_t>(surface_.pitch) * y
                                      + static_cast<std::ptrdiff_t>(sizeof(Word)) * first;
        const auto& palette = record.secondary_colors;
        if (palette.empty()) return;
        const auto* colors = palette.data();
        if ((record.render_flags & 0x10u) == 0) {
            const auto color = colors[0];
            for (; first < end; ++first, output += sizeof(Word))
                std::memcpy(output, &color, sizeof color);
            return;
        }
        if (pattern_record_ != &record) {
            const auto count = static_cast<Word>(palette.size());
            long double root = count;
            __asm__ volatile("fsqrt" : "+t"(root));
            pattern_side_ = truncateLowWord(floorDouble(root));
            pattern_record_ = &record;
        }
        if (pattern_side_ <= 0 ||
            static_cast<std::size_t>(pattern_side_) * pattern_side_ >= palette.size()) return;
        auto x = first % pattern_side_;
        const auto* row = colors + 1 + (y % pattern_side_) * pattern_side_;
        for (; first < end; ++first, output += sizeof(Word)) {
            std::memcpy(output, row + x, sizeof(Word));
            if (++x == pattern_side_) x = 0;
        }
    }

private:
    const VectorRasterSurface& surface_;
    const VectorRecord* pattern_record_ = nullptr;
    std::int32_t pattern_side_ = 0;
};

void toggleRecord(std::vector<const VectorRecord*>& inside, const VectorRecord* record) {
    const auto position = std::lower_bound(inside.begin(), inside.end(), record->order,
        [](const VectorRecord* active, float order) { return active->order > order; });
    if (position != inside.end() && (*position)->order == record->order)
        inside.erase(position);
    else
        inside.insert(position, record);
}

} // namespace

void fillVectorRecords(const VectorRasterSurface& surface,
                       const std::deque<std::unique_ptr<VectorRecord>>& records,
                       const VectorRecord* only_record) {
    std::vector<FillEdge> edges;
    if (only_record) {
        registerRecord(edges, *only_record);
    } else {
        for (const auto& record : records)
            if (record) registerRecord(edges, *record);
    }
    if (edges.empty()) return;

    std::sort(edges.begin(), edges.end(), [](const FillEdge& left, const FillEdge& right) {
        if (left.top_y != right.top_y) return left.top_y < right.top_y;
        return left.tie_order < right.tie_order;
    });

    SpanWriter spans(surface);
    std::vector<FillEdge*> active;
    std::vector<const VectorRecord*> inside;
    auto pending = edges.begin();
    auto y = pending->first_row;
    do {
        while (pending != edges.end() && pending->first_row == y) {
            pending->tie_order = active.size();
            active.push_back(&*pending++);
        }
        const auto less_x = [](const FillEdge* left, const FillEdge* right) { return left->x < right->x; };
        if (!std::is_sorted(active.begin(), active.end(), less_x)) {
            std::sort(active.begin(), active.end(), [](const FillEdge* left, const FillEdge* right) {
                if (left->x != right->x) return left->x < right->x;
                return left->tie_order < right->tie_order;
            });
        }

        // Each crossing changes membership after drawing the span to its left.
        inside.clear();
        std::int32_t previous_x = 0;
        for (auto crossing = active.begin(); crossing != active.end(); ++crossing) {
            const auto x = truncateLowWord(roundedCoordinate((*crossing)->x));
            if (previous_x < x && !inside.empty()) {
                const auto end = x + (crossing + 1 == active.end() && x < surface.width);
                spans.write(y, previous_x, end, *inside.front());
            }
            toggleRecord(inside, (*crossing)->record);
            previous_x = x;
        }

        std::size_t live = 0;
        for (auto* edge : active) {
            if (--edge->rows_left == 0) continue;
            core::binding_store_float(&edge->x, static_cast<long double>(edge->step) + edge->x);
            edge->tie_order = live;
            active[live++] = edge;
        }
        active.resize(live);
        if (active.empty()) {
            if (pending == edges.end()) break;
            y = pending->first_row;
        } else {
            ++y;
        }
    } while (true);
}

} // namespace nr2003::paintkit::vectorgfx
