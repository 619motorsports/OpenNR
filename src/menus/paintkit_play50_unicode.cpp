#include "paintkit_play50_unicode.h"

#include <algorithm>
#include <cstring>
#include <utility>

namespace nr2003::paintkit::play50 {
namespace {

constexpr Word fontType = 0x31494655;  // UFI1
constexpr Word tableType = 0x4c425453; // STBL
constexpr Word defaultArgb = 0xff000000;
constexpr char fontSignature[] = "AMIF1.0";
constexpr Word fontHeaderSize = 13;
constexpr Word glyphHeaderSize = 12;

std::uint8_t byte(const std::byte* data) { return std::to_integer<std::uint8_t>(*data); }

std::uint16_t little16(const std::byte* data) {
    return static_cast<std::uint16_t>(byte(data) | (byte(data + 1) << 8));
}

Word little32(const std::byte* data) {
    return little16(data) | (Word{little16(data + 2)} << 16);
}

bool isFont(const std::byte* data, Word size) {
    return size >= fontHeaderSize && std::memcmp(data, fontSignature, sizeof(fontSignature)) == 0;
}

// Both font consumers release a successful borrow even if its format is wrong.
struct FontBorrow {
    Dispatch& host;
    Word id;
    const std::byte* data = host.vtable->borrow(&host, id, fontType);

    ~FontBorrow() {
        if (data) host.vtable->release(&host, id, fontType);
    }

    Word size() const { return host.vtable->resourceSize(&host, id, fontType); }
};

Word paletteIndex(Word half) {
    return (half & 0xffff) == 0x100 ? ~Word{0} : (half & 0xff);
}

Word packArgb(const Word* rgba) {
    return (rgba[3] << 24) | ((rgba[0] & 0xff) << 16) |
           ((rgba[1] & 0xff) << 8) | (rgba[2] & 0xff);
}

// 0x1000d6d0. Positions are relative to a single compressed row.
bool rasterRow(const std::byte* palette, unsigned paletteSize, const std::byte* commands,
               std::size_t size, unsigned left, unsigned right, std::uint8_t* destination,
               UnicodeFont::RasterLookup lookup) {
    unsigned x = 0;
    std::size_t offset = 0;
    while (x < right) {
        if (offset == size) return false;
        const auto command = byte(commands + offset++);
        unsigned count = 1;
        if (command & 0x80) {
            if (offset == size) return false;
            count = byte(commands + offset++);
            if (count == 0) count = right - x;
        }
        const auto end = std::min(x + count, right);
        const auto first = std::max(x, left);
        if (command == 0xff) {
            if (end - x > size - offset) return false;
            if (first < end) {
                std::memcpy(destination + (first - left), commands + offset + (first - x), end - first);
            }
            offset += end - x;
        } else {
            const unsigned index = command & 0x7f;
            if (index >= paletteSize) return false;
            auto value = byte(palette + index);
            if (lookup == UnicodeFont::RasterLookup::binaryCoverage && paletteSize == 2) {
                value = index == 0 ? 0 : 255;
            } else if (lookup == UnicodeFont::RasterLookup::directPair && (index == 1 || index == 2)) {
                value = static_cast<std::uint8_t>(index);
            }
            if (value != 0 && first < end) std::memset(destination + (first - left), value, end - first);
        }
        x = end;
    }
    return true;
}

} // namespace

bool UnicodeFont::load(const std::byte* data, Word size) {
    const auto count = little16(data + 8);
    if (count > (size - fontHeaderSize) / glyphHeaderSize) return false;
    height_ = byte(data + 10);
    rasterMode_ = static_cast<std::int8_t>(byte(data + 11));
    glyphs_.reserve(count);
    bitmaps_.reserve(size - fontHeaderSize - count * glyphHeaderSize);

    // Native font setup releases the resource after parsing. Own the raster
    // bytes that must remain usable after a mode-2 archive borrow is released.
    Word cursor = fontHeaderSize;
    for (unsigned i = 0; i < count; ++i) {
        if (size - cursor < glyphHeaderSize) return false;
        const auto* record = data + cursor;
        const Word bitmapSize = little32(record + 8);
        cursor += glyphHeaderSize;
        if (bitmapSize > size - cursor) return false;

        Glyph glyph;
        glyph.codeUnit = little16(record);
        glyph.width = byte(record + 2);
        glyph.height = byte(record + 3);
        glyph.leftBearing = static_cast<std::int8_t>(byte(record + 4));
        glyph.rightBearing = static_cast<std::int8_t>(byte(record + 5));
        glyph.baselineOffset = static_cast<std::int8_t>(byte(record + 6));
        glyph.bitmapOffset = static_cast<Word>(bitmaps_.size());
        glyph.bitmapSize = bitmapSize;
        auto& bucket = buckets_[glyph.codeUnit & 0xff];
        glyph.next = bucket;
        glyphs_.push_back(glyph);
        bucket = static_cast<std::uint16_t>(i + 1);
        bitmaps_.insert(bitmaps_.end(), data + cursor, data + cursor + bitmapSize);
        cursor += bitmapSize;
    }
    return true;
}

const UnicodeFont::Glyph* UnicodeFont::findGlyph(std::uint16_t codeUnit) const {
    for (auto entry = buckets_[codeUnit & 0xff]; entry != 0;) {
        const auto& glyph = glyphs_[entry - 1];
        if (glyph.codeUnit == codeUnit) return &glyph;
        entry = glyph.next;
    }
    return nullptr;
}

bool UnicodeFont::rasterize(const Glyph& glyph, unsigned left, unsigned top, unsigned width,
                            unsigned height, std::uint8_t* destination, std::size_t pitch,
                            RasterLookup lookup) const {
    if (left > glyph.width || width > glyph.width - left ||
        top > glyph.height || height > glyph.height - top) return false;
    if (width == 0 || height == 0) return true;
    if (pitch < width || glyph.bitmapSize < 3 || glyph.bitmapOffset > bitmaps_.size() ||
        glyph.bitmapSize > bitmaps_.size() - glyph.bitmapOffset) return false;

    const auto* bitmap = bitmaps_.data() + glyph.bitmapOffset;
    const unsigned paletteSize = byte(bitmap);
    const unsigned directory = paletteSize + 3;
    if (directory > glyph.bitmapSize) return false;
    const unsigned directoryBytes = little16(bitmap + paletteSize + 1);
    if (directoryBytes > glyph.bitmapSize - directory || directoryBytes < (glyph.height - 1u) * 2) return false;

    // A shorter table would make the native direct-pair patch overwrite its row directory.
    if (lookup == RasterLookup::directPair && paletteSize < 3) return false;

    std::size_t offset = directory + directoryBytes;
    for (unsigned y = 0; y < top + height; ++y) {
        const auto rowSize = (y * 2 + 2 <= directoryBytes)
            ? little16(bitmap + directory + y * 2) : glyph.bitmapSize - offset;
        if (rowSize > glyph.bitmapSize - offset) return false;
        if (y >= top && !rasterRow(bitmap + 1, paletteSize, bitmap + offset, rowSize, left,
                                  left + width, destination + (y - top) * pitch, lookup)) return false;
        offset += rowSize;
    }
    return true;
}

bool UnicodeTextState::setFont(std::size_t index, Word id) {
    auto& slot = slots_[index];
    if (slot.fontId_ == id) return true;
    slot.font_.reset();
    slot.fontId_ = 0;
    if (id == 0) return true;

    for (const auto& shared : slots_) {
        if (shared.fontId_ == id) {
            slot.font_ = shared.font_;
            slot.fontId_ = id;
            return true;
        }
    }

    const FontBorrow resource{host_, id};
    if (!resource.data) return false;
    const auto size = resource.size();
    if (!isFont(resource.data, size)) return false;
    auto font = std::make_shared<UnicodeFont>();
    if (!font->load(resource.data, size)) return false;
    slot.font_ = std::move(font);
    slot.fontId_ = id;
    return true;
}

bool UnicodeTextState::setTable(std::size_t index, Word id) {
    auto& slot = slots_[index];
    // The native object holds this borrow until replacement; its destructor
    // does not send a release for the final STBL bindings (archive owns them).
    if (slot.tableId_ != 0) host_.vtable->release(&host_, slot.tableId_, tableType);
    slot.table_ = host_.vtable->borrow(&host_, id, tableType);
    slot.tableId_ = slot.table_ ? id : 0;
    return slot.table_ != nullptr;
}

Word UnicodeTextState::queryHeight(Word id) const {
    if (id & 0x80000000) return 0;
    if (id == 0) id = slots_[0].fontId_;
    const FontBorrow resource{host_, id};
    if (!resource.data || !isFont(resource.data, resource.size())) return 0;
    return byte(resource.data + 10);
}

std::int32_t UnicodeTextState::receiveControl(const Packet* packet, Word* result) {
    const auto* args = reinterpret_cast<const Word*>(packet + 1);
    auto& current = slots_[0].style_;
    switch (packet->id) {
    case 0x88dd:
        alignment_ = args[0];
        wraps_ = args[1] == 0;
        return 1;
    case 0x927d:
        *result = setFont(0, args[0]);
        current.foregroundIndex = current.secondaryIndex = ~Word{0};
        current.foregroundArgb = current.secondaryArgb = defaultArgb;
        current.directColor = false;
        return 1;
    case 0x927e:
        *result = setTable(0, args[0]);
        return 1;
    case 0x9280:
        current.foregroundIndex = paletteIndex(args[0]);
        current.secondaryIndex = paletteIndex(args[0] >> 16);
        current.directColor = false;
        return 1;
    case 0x9281:
        *result = 0;
        if (args[0] < slots_.size()) {
            *result |= Word(setFont(args[0], args[1]));
            *result |= Word(setTable(args[0], args[2]));
            auto& style = slots_[args[0]].style_;
            style.foregroundIndex = paletteIndex(args[3]);
            style.secondaryIndex = paletteIndex(args[3] >> 16);
            style.layoutMode = args[4];
            style.directColor = false;
        }
        return 1;
    case 0x9282:
        current.layoutMode = args[0];
        return 1;
    case 0x9283:
        current.foregroundArgb = packArgb(args);
        current.secondaryArgb = packArgb(args + 4);
        current.directColor = true;
        return 1;
    case 0x9284:
        *result = 0;
        if (args[0] < slots_.size()) {
            *result |= Word(setFont(args[0], args[1]));
            auto& style = slots_[args[0]].style_;
            style.layoutMode = args[3];
            style.foregroundArgb = packArgb(args + 4);
            style.secondaryArgb = packArgb(args + 8);
            style.directColor = true;
        }
        return 1;
    case 0x9285:
        *result = queryHeight(args[0]);
        return 1;
    default:
        return 0;
    }
}

} // namespace nr2003::paintkit::play50
