#pragma once

#include "paintkit_play50_dispatch.h"

#include <array>
#include <memory>
#include <vector>

namespace nr2003::paintkit::play50 {

class UnicodeFont {
public:
    struct Glyph {
        std::uint16_t codeUnit;
        std::uint8_t width;
        std::uint8_t height;
        std::int8_t leftBearing;
        std::int8_t rightBearing;
        std::int8_t baselineOffset;

    private:
        friend class UnicodeFont;
        Word bitmapOffset;
        Word bitmapSize;
        std::uint16_t next;
    };

    Word height() const { return height_; }
    std::int8_t rasterMode() const { return rasterMode_; }
    const Glyph* findGlyph(std::uint16_t codeUnit) const;

    enum class RasterLookup { font, binaryCoverage, directPair };

    // Draw indices into a caller-provided clipped rectangle. Transparent indexed
    // runs leave the destination untouched; literal runs copy their bytes as-is.
    bool rasterize(const Glyph& glyph, unsigned left, unsigned top, unsigned width,
                   unsigned height, std::uint8_t* destination, std::size_t pitch,
                   RasterLookup lookup = RasterLookup::font) const;

private:
    friend class UnicodeTextState;
    bool load(const std::byte* data, Word size);

    Word height_ = 0;
    std::int8_t rasterMode_ = 0;
    std::array<std::uint16_t, 256> buckets_{};
    std::vector<Glyph> glyphs_;
    std::vector<std::byte> bitmaps_;
};

// Font and style state shared by the control and drawing routes.
class UnicodeTextState {
public:
    struct Style {
        Word foregroundIndex = ~Word{0};
        Word secondaryIndex = ~Word{0};
        Word layoutMode = 1;
        Word foregroundArgb = 0xff000000;
        Word secondaryArgb = 0xff000000;
        bool directColor = true;
    };

    struct Slot {
        const UnicodeFont* font() const { return font_.get(); }
        Word fontId() const { return fontId_; }
        const std::byte* table() const { return table_; }
        Word tableId() const { return tableId_; }
        const Style& style() const { return style_; }

    private:
        friend class UnicodeTextState;
        std::shared_ptr<const UnicodeFont> font_;
        Word fontId_ = 0;
        const std::byte* table_ = nullptr;
        Word tableId_ = 0;
        Style style_;
    };

    explicit UnicodeTextState(Dispatch& host) : host_(host) {}
    UnicodeTextState(const UnicodeTextState&) = delete;
    UnicodeTextState& operator=(const UnicodeTextState&) = delete;

    std::int32_t receiveControl(const Packet* packet, Word* result);
    const Slot& slot(std::size_t index) const { return slots_[index]; }
    Word alignment() const { return alignment_; }
    bool wraps() const { return wraps_; }

private:
    bool setFont(std::size_t slot, Word id);
    bool setTable(std::size_t slot, Word id);
    Word queryHeight(Word id) const;

    Dispatch& host_;
    std::array<Slot, 64> slots_;
    Word alignment_ = 0;
    bool wraps_ = true;
};

Subscriber* createUnicodeTextSubscriber();

} // namespace nr2003::paintkit::play50
