#include "paintkit_vectorgfx_raster.h"

#include "paintkit_spriteeng_leases.h"

#include <limits>
#include <utility>

namespace nr2003::paintkit::vectorgfx {
namespace {

using Records = std::deque<std::unique_ptr<VectorRecord>>;
using Index = Records::size_type;

float order(const Records& records, Index i) noexcept {
    return records[i] ? records[i]->order : std::numeric_limits<float>::infinity();
}

// 1000BCB0 and 1000BD10. Split the range without preserving ties.
Index partitionRecords(Records& records, Index first, Index last) noexcept {
    const float a = order(records, first);
    const float b = order(records, first + (last - first) / 2);
    const float c = order(records, last - 1);
    float pivot = b;
    if (b <= a) {
        if (a < c) pivot = a;
        else if (b < c) pivot = c;
    } else if (c <= b) {
        pivot = a < c ? c : a;
    }

    for (;;) {
        while (order(records, first) < pivot) ++first;
        do { --last; } while (pivot < order(records, last));
        if (last <= first) return first;
        records[first].swap(records[last]);
        ++first;
    }
}

// 1000B760 partitions only runs longer than sixteen entries.
void partitionRuns(Records& records, Index first, Index last) noexcept {
    while (last - first > 16) {
        const Index middle = partitionRecords(records, first, last);
        if (middle - first < last - middle) {
            partitionRuns(records, first, middle);
            first = middle;
        } else {
            partitionRuns(records, middle, last);
            last = middle;
        }
    }
}

// 1000B2E0 and 1000BB00. Finish with insertion, leaving ties from the split in place.
void sortRecords(Records& records) noexcept {
    partitionRuns(records, 0, records.size());
    for (Index i = 1; i < records.size(); ++i) {
        const float key = order(records, i);
        if (!(key < order(records, i - 1))) continue;
        auto saved = std::move(records[i]);
        Index pos = i;
        do {
            records[pos] = std::move(records[pos - 1]);
            --pos;
        } while (pos != 0 && key < order(records, pos - 1));
        records[pos] = std::move(saved);
    }
}

} // namespace

VectorBitmapLease::VectorBitmapLease(play50::Dispatch& host, Word bitmap) : host_(host), bitmap_(bitmap) {
    sprstuff::PixelReply reply{};
    spriteeng::BitmapAcquirePacket packet{{0x1c, 0x8949, 4}, bitmap_, 0, 0x10001, &reply};
    if (host_.vtable->send(&host_, &packet.header)) view = reply.view;
}

VectorBitmapLease::~VectorBitmapLease() noexcept(false) {
    if (!view.pixels) return;
    if (view.flags & 0x20000) {
        spriteeng::BitmapFreePacket packet{{0x10, 0x895d, 1}, view.pixels};
        host_.vtable->send(&host_, &packet.header);
    } else {
        spriteeng::BitmapReleasePacket packet{{0x18, 0x894a, 3}, bitmap_, 0, 0};
        host_.vtable->send(&host_, &packet.header);
    }
}

// 10004BA0 locks the bitmap before sorting or changing the scratch shapes.
void rasterVectorBitmap(play50::Dispatch* host, VectorRecords& owner, Word& stroke_color_index,
                        Word bitmap, bool flush_per_record) {
    if (!host) return;
    const VectorBitmapLease lease(*host, bitmap);
    const auto& view = lease.view;
    if (!view.pixels) return;
    const VectorRasterSurface surface{reinterpret_cast<std::byte*>(view.pixels),
                                      static_cast<std::int32_t>(view.width),
                                      static_cast<std::int32_t>(view.height),
                                      static_cast<std::int32_t>(view.pitch), view.flags, stroke_color_index};

    auto& records = owner.records;
    sortRecords(records);
    for (auto& record : records) if (record) record->generated.clear();
    for (auto& record : records) if (record) record->project();

    if (!flush_per_record) fillVectorRecords(surface, records, nullptr);
    for (const auto& record : records) {
        if (!record) continue;
        if (flush_per_record && (record->render_flags & 1)) fillVectorRecords(surface, records, record.get());
        strokeVectorRecord(surface, *record);
    }

    for (auto& record : records) if (record) record->generated.clear();
}

} // namespace nr2003::paintkit::vectorgfx
