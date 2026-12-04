#include "paintkit_spriteeng_leases.h"

#include <algorithm>
#include <vector>

namespace nr2003::paintkit::spriteeng {
namespace {

using Word = std::uint32_t;
using PixelOffset = std::uint64_t;

struct FillSeed {
    Word x, y;
};

SpriteLeaseRecord* findById(SpriteLeaseState& state, Word id) {
    for (auto* view = static_cast<SpriteView*>(state.first); view; view = view->next) {
        if (view->id == id) return static_cast<SpriteLeaseRecord*>(view);
    }
    return nullptr;
}

PixelOffset pixelCount(const SpriteLeaseRecord& record) {
    return static_cast<PixelOffset>(record.width) * record.height;
}

bool hasPixelWords(const SpriteLeaseRecord& record, PixelOffset count) {
    return record.storage() && count <= record.storageBytes() / sizeof(Word);
}

} // namespace

void floodSpriteRegion(SpriteLeaseState& state, Word sourceId, Word destinationId,
                       Word fillIndex, Word backgroundIndex, Word x, Word y) {
    auto* source = findById(state, sourceId);
    if (!source) return;
    expandSpriteStorage(state, *source);
    if ((source->format & 0x7f) != 0x21 || x >= source->width || y >= source->height) return;

    auto* destination = source;
    if (destinationId && destinationId != sourceId) {
        destination = findById(state, destinationId);
        if (destination) expandSpriteStorage(state, *destination);
        const auto background = static_cast<std::uint8_t>(backgroundIndex);
        if (destination && pixelCount(*destination) == pixelCount(*source)) {
            const auto count = pixelCount(*destination);
            if (!hasPixelWords(*destination, count)) return;
            std::fill_n(reinterpret_cast<Word*>(destination->storage()),
                        static_cast<std::size_t>(count), spritePaletteColor(background));
        } else {
            destination = createSolidSprite(state, destinationId, 0, source->width, source->height,
                                            background);
            if (!destination) return;
        }
    }

    const Word width = source->width;
    const Word height = source->height;
    const auto count = pixelCount(*source);
    if (x >= width || y >= height || !hasPixelWords(*source, count)) return;
    const auto* sourcePixels = reinterpret_cast<const Word*>(source->storage());
    auto* destinationPixels = reinterpret_cast<Word*>(destination->storage());
    const Word destinationWidth = destination->width;
    const Word original = sourcePixels[static_cast<PixelOffset>(y) * width + x];
    const Word fill = spritePaletteColor(static_cast<std::uint8_t>(fillIndex));

    // Keep native linear addressing even when the two row widths differ. A coordinate
    // can alias a different destination row. Outside the pixel area, there is no
    // destination pixel to write or to use as an unvisited seed.
    const auto paint = [&](PixelOffset offset) {
        if (offset < count) destinationPixels[offset] = fill;
    };
    std::vector<FillSeed> pending;
    const auto scanNeighbor = [&](Word row, Word left, Word right) {
        const auto* sourceRow = sourcePixels + static_cast<PixelOffset>(row) * width;
        const auto destinationRow = static_cast<PixelOffset>(row) * destinationWidth;
        const auto eligible = [&](Word column) {
            const auto offset = destinationRow + column;
            return sourceRow[column] == original && offset < count && destinationPixels[offset] != fill;
        };

        for (Word column = left; column <= right;) {
            const Word start = column;
            while (column <= right && eligible(column)) ++column;
            // No pixels change during this scan. The first failed column cannot
            // also be an eligible right endpoint, so queue the last accepted one.
            if (column != start) pending.push_back({column - 1, row});

            const Word stop = column;
            while (column < right && !eligible(column)) ++column;
            if (column == stop) ++column;
        }
    };

    FillSeed seed{x, y};
    for (;;) {
        const auto* sourceRow = sourcePixels + static_cast<PixelOffset>(seed.y) * width;
        const auto destinationRow = static_cast<PixelOffset>(seed.y) * destinationWidth;

        // Do not recheck a popped seed. Extend right first, then left, using
        // only the source color. The destination color gates neighbor seeds only.
        paint(destinationRow + seed.x);
        Word right = seed.x;
        while (right + 1 < width && sourceRow[right + 1] == original) {
            paint(destinationRow + ++right);
        }
        Word left = seed.x;
        while (left > 0 && sourceRow[left - 1] == original) {
            paint(destinationRow + --left);
        }

        if (seed.y + 1 < height) scanNeighbor(seed.y + 1, left, right);
        if (seed.y > 0) scanNeighbor(seed.y - 1, left, right);
        if (pending.empty()) return;
        seed = pending.back();
        pending.pop_back();
    }
}

} // namespace nr2003::paintkit::spriteeng
