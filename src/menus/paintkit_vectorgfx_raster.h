#pragma once

#include "paintkit_play50_dispatch.h"
#include "paintkit_vectorgfx_records.h"
#include "paintkit_sprstuff_pixels.h"

namespace nr2003::paintkit::vectorgfx {

class VectorBitmapLease {
public:
    VectorBitmapLease(play50::Dispatch& host, Word bitmap);
    ~VectorBitmapLease() noexcept(false);
    VectorBitmapLease(const VectorBitmapLease&) = delete;
    VectorBitmapLease& operator=(const VectorBitmapLease&) = delete;

    sprstuff::PixelView view{};

private:
    play50::Dispatch& host_;
    Word bitmap_;
};

struct VectorRasterSurface {
    std::byte* pixels;
    std::int32_t width, height, pitch;
    Word flags;
    Word& stroke_color_index;
};

void fillVectorRecords(const VectorRasterSurface& surface,
                       const std::deque<std::unique_ptr<VectorRecord>>& records, const VectorRecord* only_record);
void strokeVectorRecord(const VectorRasterSurface& surface, const VectorRecord& record);
void rasterVectorBitmap(play50::Dispatch* host, VectorRecords& records, Word& stroke_color_index,
                        Word bitmap, bool flush_per_record);

} // namespace nr2003::paintkit::vectorgfx
