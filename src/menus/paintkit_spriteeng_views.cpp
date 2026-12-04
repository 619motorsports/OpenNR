#include "paintkit_spriteeng_views.h"

#include <cmath>
#include <cstring>

namespace nr2003::paintkit::spriteeng {
namespace {
using Word = std::uint32_t;
using Int = std::int32_t;

Word loadWord(const std::uint8_t* bytes) {
    Word value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}

Word takeWord(const std::uint8_t*& bytes) {
    const Word value = loadWord(bytes);
    bytes += sizeof(Word);
    return value;
}

// 0x100025D0. Read only the run that owns this pixel.
Word packedAlpha(const SpriteView& view, Word x, Word y) {
    const auto* data = view.pixels;
    const Word rows = loadWord(data);
    if (y >= rows) return 0;
    const auto* cursor = data + (rows + 1) * sizeof(Word) +
                         loadWord(data + (y + 1) * sizeof(Word));
    for (Word remaining = view.width; remaining != 0;) {
        const Word code = takeWord(cursor);
        const Word count = code < 7 ? takeWord(cursor) : 1;
        if (count > remaining) return 0;
        if (code < 3 || (code >= 7 && code <= 9)) {
            const Word value = takeWord(cursor);
            if (x < count) return value >> 24;
        } else if (code >= 4 && code <= 6) {
            if (x < count) return loadWord(cursor + x * sizeof(Word)) >> 24;
            cursor += count * sizeof(Word);
        } else if (x < count) {
            return 0;
        }
        x -= count;
        remaining -= count;
    }
    return 0;
}

Word pixelCoordinate(Int position, Int edge, double scale) {
    const auto hundredths = static_cast<Int>((Word(position) - Word(edge)) * 100u);
    const auto precise = static_cast<long double>(hundredths) / scale;
    if (!(precise >= 0 && precise < 0x1p63L)) return 0xffffffffu;
    return static_cast<Word>(static_cast<std::int64_t>(precise));
}

bool hit(const SpriteView& view, Int x, Int y) { // 0x10008D00
    if (x < view.left || y < view.top || x >= view.right || y >= view.bottom ||
        !view.pixels || !(view.scalePercent > 0) || !std::isfinite(view.scalePercent)) return false;
    const Word column = pixelCoordinate(x, view.left, view.scalePercent);
    const Word row = pixelCoordinate(y, view.top, view.scalePercent);
    if (column >= view.width || row >= view.height) return false;
    switch (view.format & 0x7f) {
        case 0x21: return view.pixels[(row * view.width + column) * sizeof(Word) + 3] != 0;
        case 0x25: return packedAlpha(view, column, row) != 0;
        default: return false;
    }
}

} // namespace

std::uint32_t viewAtPoint(const SpriteView* view, Int x, Int y) { // 0x1000456D
    if (!view) return 0;
    while (view->next) view = view->next;
    for (; view; view = view->previous)
        if (view->depth && hit(*view, x, y)) return view->id;
    return 0;
}

SpriteView* findView(SpriteView* view, Word id, Word selector) { // 0x100049C3
    for (; view; view = view->next) {
        if (view->id != id) continue;
        const Word candidate = view->selector;
        if (selector && (candidate >> 16) != (selector >> 16)) continue;
        if (!(candidate & 0xffff) || !(selector & 0xffff) || candidate == selector) return view;
    }
    return nullptr;
}

void checkPoint(SpriteView* first, Int width, Int height, Word id, Word selector,
                Int x, Int y, Word& result) { // 0x10005A42
    if (id & 0x80000000u) {
        if (x >= 0 && x < width && y >= 0 && y < height) result = 1;
    } else {
        const auto* view = findView(first, id, selector);
        result = view && hit(*view, x, y);
    }
}

void setAlphaMode(SpriteView& view, Word mode) { // 0x100059C2
    switch (mode) {
        case 0: view.format = (view.format & ~0x8000u) | 0x4000u; break;
        case 1: view.format &= ~0xc000u; break;
        case 2: view.format = (view.format & ~0x4000u) | 0x8000u; break;
    }
}

} // namespace nr2003::paintkit::spriteeng
