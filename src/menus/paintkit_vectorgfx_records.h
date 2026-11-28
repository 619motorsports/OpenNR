#pragma once

#include "paintkit_vectorgfx_geometry.h"

#include <deque>

namespace nr2003::paintkit::vectorgfx {

struct VectorRecord {
    std::vector<Word> primary_colors;
    std::vector<Word> secondary_colors;
    std::vector<std::unique_ptr<PolylineShape>> source;
    std::vector<std::unique_ptr<PolylineShape>> generated;
    Word render_flags;
    float order;
    float squared_threshold;

    // Append the projected shapes in source order. The caller clears the old projection.
    void project();
};

class VectorRecords {
public:
    std::deque<std::unique_ptr<VectorRecord>> records;

    // Take a snapshot without consuming the staged shapes.
    VectorRecord* append(const VectorStyleState& style, const PolylineGeometry& staging,
                         Word render_flags, float squared_threshold);
    void clearAndResetStyle(VectorStyleState& style);

private:
    struct SampleCursor {
        std::size_t record = 0;
        std::size_t shape = 0;
        std::size_t point = 0;
        bool active = false;
    };

    Word next_order_ = 1;
    SampleCursor cursor_;

    bool sample(const Word* words, Word& result);
    friend bool receiveVectorRecords(VectorRecords&, VectorStyleState&, const PolylineGeometry&,
                                     const play50::Packet&, Word&);
};

bool receiveVectorRecords(VectorRecords& state, VectorStyleState& style, const PolylineGeometry& staging,
                          const play50::Packet& packet, Word& result);

} // namespace nr2003::paintkit::vectorgfx
