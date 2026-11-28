#include "paintkit_sprstuff_pixels.h"

#include "paintkit_play50_dispatch.h"
#include "paintkit_spriteeng_leases.h"

#include <algorithm>
#include <cstring>
#include <limits>
#include <memory>
#include <new>

namespace nr2003::paintkit::sprstuff {

namespace {

constexpr Word directPixels = 1;
constexpr Word packedRows = 2;
constexpr Word representationMask = 0xffff;
constexpr Word providerAllocated = 0x20000;
constexpr Word existingDirectPixels = 0x10001;
constexpr Word pixelBytes = 4;

Word loadWord(const Byte* bytes) {
    Word value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}

Word takeWord(const Byte*& cursor) {
    const Word value = loadWord(cursor);
    cursor += sizeof(value);
    return value;
}

bool contains(const PixelView& view, Int x, Int y) {
    return view.pixels && x >= 0 && static_cast<Word>(x) < view.width &&
           y >= 0 && static_cast<Word>(y) < view.height;
}

Byte* directPixel(const PixelView& view, Int x, Int y) {
    // These roots use width, not the reported byte pitch.
    const Word index = static_cast<Word>(y) * view.width + static_cast<Word>(x);
    return view.pixels + index * pixelBytes;
}

// 1001f730. SpriteEng supplies the packed block without a byte extent.
Word* decodePackedRow(const Byte* packed, Word row, Word width, Word* output) {
    const Word rowCount = loadWord(packed);
    if (row >= rowCount) return nullptr;
    const Word rowOffset = loadWord(packed + (row + 1) * pixelBytes);
    const Byte* cursor = packed + ((rowCount + 1) * pixelBytes + rowOffset);
    Word covered = 0;
    while (covered < width) {
        const Word code = takeWord(cursor);
        if (code >= 7) {
            ++covered;
            if (code <= 9) *output++ = takeWord(cursor);
            continue;
        }

        const Word count = takeWord(cursor);
        if (count > width - covered) return nullptr;
        covered += count;
        if (code <= 3) {
            const Word value = code == 3 ? 0 : takeWord(cursor);
            std::fill_n(output, count, value);
        } else {
            const Word bytes = count * pixelBytes;
            std::memcpy(output, cursor, bytes);
            cursor += bytes;
        }
        output += count;
    }
    return output;
}

} // namespace

// 10004870 and the inlined 8949 callers.
bool PixelLease::borrow(Word id, Word select, Word request) {
    if (!host) return false;
    release();
    PixelReply reply;
    spriteeng::BitmapAcquirePacket packet{{0x1c, 0x8949, 4}, id, select, request, &reply};
    if (host->vtable->send(host, &packet.header) == 0) return false;

    spriteId = id;
    selector = select;
    view = reply.view;
    return view.pixels != nullptr;
}

// 10004900.
void PixelLease::release() {
    if (!host) return;
    if (view.pixels) {
        if (view.flags & providerAllocated) {
            spriteeng::BitmapFreePacket packet{{0x10, 0x895d, 1}, view.pixels};
            host->vtable->send(host, &packet.header);
        } else {
            spriteeng::BitmapReleasePacket packet{{0x18, 0x894a, 3}, spriteId, selector, updateWord};
            host->vtable->send(host, &packet.header);
        }
    }
    spriteId = 0;
    selector = 0;
    view = {};
    updateWord = 0;
    pixelBytes = 4;
}

PixelLease::~PixelLease() noexcept(false) { release(); }

// 1001f810, event 8951.
Int readPixel(Host* host, Word id, Int x, Int y, Word* red, Word* green,
              Word* blue, Word* alpha) {
    PixelLease lease(host);
    if (!lease.borrow(id, 0, directPixels | packedRows) || !contains(lease.view, x, y)) return 0;

    const Byte* pixel;
    std::unique_ptr<Word[]> decoded;
    switch (lease.view.flags & representationMask) {
    case directPixels:
        pixel = directPixel(lease.view, x, y);
        break;
    case packedRows: {
        if (lease.view.width > std::numeric_limits<std::size_t>::max() / pixelBytes) return 0;
        decoded.reset(new (std::nothrow) Word[lease.view.width]);
        if (!decoded) return 0;
        const Word* end = decodePackedRow(lease.view.pixels, static_cast<Word>(y),
                                          lease.view.width, decoded.get());
        if (!end) return 0;
        if (!(red || green || blue || alpha)) return 1;
        if (x >= end - decoded.get()) return 0;
        pixel = reinterpret_cast<const Byte*>(decoded.get() + x);
        break;
    }
    default:
        // The native stack slot still points to the input ID in this case.
        pixel = reinterpret_cast<const Byte*>(&id);
        break;
    }

    if (blue) *blue = loadWord(pixel) & 0xff;
    if (green) *green = pixel[1];
    if (red) *red = pixel[2];
    if (alpha) *alpha = loadWord(pixel) >> 24;
    return 1;
}

// 1001faa0, event 8952.
Int updatePixel(Host* host, Word id, Int x, Int y, Int red, Int green, Int blue, Int alpha) {
    PixelLease lease(host);
    if (!lease.borrow(id, 0, existingDirectPixels) || !contains(lease.view, x, y)) return 0;

    Word mask = 0;
    Word value = 0;
    const auto replace = [&](Int requested, unsigned shift) {
        if (requested < 0) return;
        mask |= 0xffu << shift;
        value |= (static_cast<Word>(requested) & 0xff) << shift;
    };
    replace(blue, 0);
    replace(green, 8);
    replace(red, 16);
    replace(alpha, 24);
    if (mask) {
        Byte* const pixel = directPixel(lease.view, x, y);
        if (mask != 0xffffffffu) value |= loadWord(pixel) & ~mask;
        std::memcpy(pixel, &value, sizeof(value));
    }
    return 1;
}

// 10021d80, event 896c.
Int alphaBounds(Host* host, Word id, Word* x, Word* y, Word* width, Word* height,
                Int threshold) {
    PixelLease lease(host);
    if (!lease.borrow(id, 0, existingDirectPixels)) return 0;

    const PixelView& view = lease.view;
    const bool atMost = threshold < 0;
    const Word limit = atMost ? 0u - static_cast<Word>(threshold)
                              : threshold == 0 ? 1u : static_cast<Word>(threshold);
    Word left = view.width;
    Word top = view.height;
    Word right = 0;
    Word bottom = 0;
    const Byte* row = view.pixels;
    for (Word rowIndex = 0; rowIndex < view.height; ++rowIndex) {
        const Byte* pixel = row;
        for (Word column = 0; column < view.width; ++column, pixel += pixelBytes) {
            const Word alpha = loadWord(pixel) >> 24;
            if (atMost ? alpha > limit : alpha < limit) continue;
            left = std::min(left, column);
            right = std::max(right, column);
            top = std::min(top, rowIndex);
            bottom = rowIndex;
        }
        row += view.width * pixelBytes;
    }

    const bool found = left < view.width && top < view.height;
    if (x) *x = found ? left : 0;
    if (y) *y = found ? top : 0;
    if (width) *width = found ? right - left + 1 : view.width;
    if (height) *height = found ? bottom - top + 1 : view.height;
    return found ? 1 : 0;
}

} // namespace nr2003::paintkit::sprstuff
