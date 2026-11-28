#pragma once

#include "paintkit_vectorgfx_state.h"

namespace nr2003::paintkit::play50 {
struct Dispatch;
class Subscriber;
}

namespace nr2003::paintkit::vectorgfx {

class PolylineGeometry;
class VectorRecords;

struct VectorDrawState {
    // Native receiver +0x54..+0x60. Reads use signed or unsigned arithmetic by route.
    Word x = 0, y = 0, width = 0, height = 0;
    // Native receiver +0x64..+0x70. The unnamed bounds query resets these before use.
    std::int32_t min_x = 0, max_x = 0, min_y = 0, max_y = 0;
};

// Native 10004BA0. The raster owner must finish any bitmap lease before returning.
using VectorRaster = void(play50::Subscriber&, play50::Dispatch*, const VectorDrawState&,
                          VectorRecords&, Word bitmap, bool flush_per_record);

bool receiveVectorDraw(play50::Subscriber& receiver, play50::Dispatch* const& host,
                       VectorDrawState& draw, VectorStyleState& style, PolylineGeometry& geometry,
                       VectorRecords& records, VectorRaster& raster, const play50::Packet& packet,
                       Word& result);

} // namespace nr2003::paintkit::vectorgfx
