#include "paintkit_play50_unicode_layout.h"
#include "paintkit_spriteeng_leases.h"

#include <algorithm>
#include <cstring>
#include <memory>
#include <new>
#include <optional>
#include <string_view>
#include <cstdlib>

namespace nr2003::paintkit::play50 {
namespace {

using Coord = std::int32_t;
using Text = std::u16string_view;
using Glyph = UnicodeFont::Glyph;

Coord signedWord(Word value) { return static_cast<Coord>(value); }
Coord add(Coord a, Coord b) { return signedWord(Word(a) + Word(b)); }
Coord sub(Coord a, Coord b) { return signedWord(Word(a) - Word(b)); }

using WorkingStyle = UnicodeLayoutStyle;

// 1000FA70 overlays; absent font, palette indices and mode do not clear the
// working values. STBL is copied by native but never consulted on this path.
void applySlot(const UnicodeTextState& state, long slotIndex, WorkingStyle& working) {
    if (slotIndex < 0 || slotIndex >= 64) return;
    const auto& slot = state.slot(static_cast<std::size_t>(slotIndex));
    const auto& style = slot.style();
    if (slot.font()) working.font = slot.font();
    if (style.foregroundIndex != ~Word{0}) working.style.foregroundIndex = style.foregroundIndex;
    if (style.secondaryIndex != ~Word{0}) working.style.secondaryIndex = style.secondaryIndex;
    if (style.layoutMode) working.style.layoutMode = style.layoutMode;
    working.style.foregroundArgb = style.foregroundArgb;
    working.style.secondaryArgb = style.secondaryArgb;
    working.style.directColor = style.directColor;
}

bool isFont(char16_t c) { return c == u'F' || c == u'f'; }
bool isDirection(char16_t c) { return c == u'D' || c == u'd'; }
bool isHighlight(char16_t c) { return c == u'H' || c == u'h'; }

// 10010DE2 and 100110DE count the consumed bytes against the shrinking
// remainder. The caller then consumes one more unit, normally the delimiter.
long fontNumber(Text text, std::size_t& cursor) {
    char number[10];
    std::size_t copied = 0;
    ++cursor;
    while (cursor < text.size() && copied < 9 && copied < text.size() - cursor &&
           text[cursor] != u'\\') {
        number[copied++] = static_cast<char>(text[cursor++] & 0xff);
    }
    number[copied] = '\0';
    return std::strtol(number, nullptr, 10);
}

bool seekBackslash(Text text, std::size_t& cursor) {
    do { ++cursor; } while (cursor < text.size() && text[cursor] != u'\\');
    return cursor < text.size();
}

Coord height(const UnicodeFont& font) { return signedWord(font.height()); }
Coord inkWidth(const Glyph& glyph) { return glyph.width + glyph.leftBearing; }
Coord advance(const Glyph& glyph) { return inkWidth(glyph) + glyph.rightBearing; }

struct Line {
    std::size_t replayEnd;
    std::size_t scanEnd;
    Coord width;
    Coord inkBottom;
    bool zeroWidth = false;
    bool outsideText = false;
};

// 10010C54..10010F3C. Replay starts with the original style, not the scan's
// final overlay. The excluded overflow glyph can still raise the ink bottom.
Line scanLine(const UnicodeTextState& state, Text text, std::size_t cursor, Coord limit,
              const WorkingStyle& startStyle, bool& escaped) {
    Line wordBreak{cursor, cursor, 0, 0};
    WorkingStyle working = startStyle;
    Coord width = 0;
    Coord bottom = 0;
    const Glyph* glyph = nullptr;
    char16_t previous = u' ';
    bool overflow = false;
    while (cursor < text.size()) {
        const char16_t unit = text[cursor];
        if (unit == u'\n') {
            ++cursor;
            continue;
        }
        if (unit == u'\r') return {cursor, cursor + 1, width, bottom};
        const char16_t preceding = previous;
        previous = unit;
        if (!escaped && unit == u'\\') {
            escaped = true;
        } else if (escaped && isFont(unit)) {
            const auto number = fontNumber(text, cursor);
            applySlot(state, number, working);
            escaped = false;
        } else if (escaped && (isDirection(unit) || isHighlight(unit))) {
            if (!seekBackslash(text, cursor)) return {cursor, cursor, 0, 0, false, true};
            escaped = false;
        } else {
            escaped = false;
            if (unit == u' ' && preceding != u' ') wordBreak = {cursor, cursor, width, bottom};
            if (working.font) {
                glyph = working.font->findGlyph(unit);
                if (glyph) {
                    width = add(width, inkWidth(*glyph));
                    bottom = std::max(bottom, add(height(*working.font), glyph->baselineOffset));
                    overflow = unit != u' ' && width > limit;
                    width = add(width, glyph->rightBearing);
                    if (overflow) {
                        if (unit == u'\\') --cursor;
                        break;
                    }
                }
            }
        }
        ++cursor;
    }
    if (!overflow) return {cursor, cursor, width, bottom};
    if (state.wraps() && wordBreak.width != 0) {
        wordBreak.scanEnd = cursor;
        return wordBreak;
    }
    width = sub(width, advance(*glyph));
    return {cursor, cursor, width, bottom, width == 0};
}

Coord alignedX(const UnicodeTextState& state, UnicodeTextBounds bounds, Coord width) {
    if (state.alignment() == 0) return bounds.left;
    const Coord rightStart = sub(bounds.right, width);
    if (state.alignment() == 2) return rightStart;
    return add(bounds.left, sub(rightStart, bounds.left) / 2);
}

void store(Coord* output, Coord value) {
    if (output) *output = value;
}


bool hasCaret(const UnicodeTextLayoutOutputs& out, std::size_t index) {
    return index == out.caretIndex && (out.caretLeft || out.caretTop || out.caretRight || out.caretBottom);
}

void writeCaret(const UnicodeTextLayoutOutputs& out, Coord left, Coord top, Coord right, Coord bottom) {
    store(out.caretLeft, left);
    store(out.caretTop, top);
    store(out.caretRight, right);
    store(out.caretBottom, bottom);
}

// 100111CA: look for the next direction prefix, not the next slash, then
// reverse the whole intervening span (including any other markup in it).
bool reverseDirection(char16_t* text, std::size_t length, std::size_t start) {
    std::size_t end = start;
    while (end < length) {
        if (text[end] == u'\\') {
            if (end + 1 == length) return false;
            if (isDirection(text[end + 1])) break;
        }
        ++end;
    }
    if (end > start) std::reverse(text + start, text + end);
    return true;
}

bool isLineSpace(char16_t unit) { return unit == u' ' || unit == u'\r' || unit == u'\n'; }

} // namespace

void initializeUnicodeLayoutOutputs(const UnicodeTextLayoutOutputs& out) {
    store(out.lastWidth, -1);
    store(out.maxWidth, -1);
    store(out.hitIndex, -1);
    store(out.caretLeft, 1);
    store(out.caretTop, 1);
    store(out.caretRight, -1);
    store(out.caretBottom, -1);
}

UnicodeTextLayoutResult layoutUnicodeText(const UnicodeTextState& state, UnicodeLayoutStyle& working,
                                          char16_t* units, std::size_t length, UnicodeTextBounds bounds,
                                          const UnicodeTextLayoutOutputs& out,
                                          const UnicodeGlyphSurface* surface) {
    const Text text = length ? Text{units, length} : Text{};
    Coord lineTop = bounds.top;
    Coord candidateBottom = 0;
    Coord maxWidth = 0;
    std::size_t cursor = 0;
    bool escaped = false;
    bool highlight = false;
    auto drawFailure = UnicodeGlyphDrawStatus::composited;
    const auto result = [&](Coord value, UnicodeTextLayoutExit exit) {
        return UnicodeTextLayoutResult{value, exit, drawFailure, maxWidth};
    };
    while (cursor < text.size()) {
        const auto line = scanLine(state, text, cursor, sub(bounds.right, bounds.left), working, escaped);
        if (line.outsideText) return result(0, UnicodeTextLayoutExit::outsideText);
        if (line.zeroWidth) return result(sub(lineTop, bounds.top), UnicodeTextLayoutExit::zeroWidth);
        candidateBottom = add(lineTop, line.inkBottom);
        if (candidateBottom > bounds.bottom) break;

        Coord pen = alignedX(state, bounds, line.width);
        const Coord startX = pen;
        Coord maxFontHeight = 0;
        const Glyph* glyph = nullptr;
        escaped = false;
        bool reversed = false;
        // 10010F96..100113E3. H selects the empty descriptor, so a glyph
        // advances the pen but cannot change pixels. H persists across lines.
        while (cursor < line.replayEnd && cursor < text.size()) {
            const char16_t unit = text[cursor];
            if (unit == u'\n') {
                ++cursor;
                continue;
            }
            if (!escaped && unit == u'\\') {
                escaped = true;
            } else if (escaped && isFont(unit)) {
                const auto number = fontNumber(text, cursor);
                applySlot(state, number, working);
                escaped = false;
            } else if (escaped && (isDirection(unit) || isHighlight(unit) || unit == u'\\')) {
                if (isDirection(unit)) {
                    // Unlike the scan, the replay's skip loop is bounded.
                    if (!seekBackslash(text, cursor)) return result(0, UnicodeTextLayoutExit::outsideText);
                    if (!reversed && !reverseDirection(units, length, cursor + 1))
                        return result(0, UnicodeTextLayoutExit::outsideText);
                    reversed = !reversed;
                } else {
                    if (cursor + 1 >= text.size()) return result(0, UnicodeTextLayoutExit::outsideText);
                    highlight = text[cursor + 1] != u'0';
                    if (unit != u'\\' && !seekBackslash(text, cursor))
                        return result(0, UnicodeTextLayoutExit::outsideText);
                }
                escaped = false;
            } else {
                escaped = false;
                if (working.font) {
                    const Coord fontHeight = height(*working.font);
                    maxFontHeight = std::max(maxFontHeight, fontHeight);
                    const Coord baseline = add(lineTop, fontHeight);
                    const Coord left = pen;
                    glyph = working.font->findGlyph(unit);
                    if (glyph) {
                        if (surface && !highlight) {
                            const auto draw = compositeUnicodeGlyph(*working.font, *glyph, working.style,
                                                                    *surface, pen, baseline);
                            if (drawFailure == UnicodeGlyphDrawStatus::composited &&
                                draw.status != UnicodeGlyphDrawStatus::composited &&
                                draw.status != UnicodeGlyphDrawStatus::clippedOut) drawFailure = draw.status;
                            pen = add(pen, draw.advance);
                        } else {
                            pen = add(pen, advance(*glyph));
                        }
                    }
                    if (out.hitIndex && out.hitX >= left && out.hitX < pen &&
                        out.hitY >= lineTop && out.hitY < baseline) {
                        *out.hitIndex = signedWord(static_cast<Word>(cursor));
                        return result(0, UnicodeTextLayoutExit::hit);
                    }
                    if (hasCaret(out, cursor)) {
                        writeCaret(out, left, lineTop, pen, baseline);
                        return result(0, UnicodeTextLayoutExit::caret);
                    }
                }
            }
            ++cursor;
        }

        // 10011408: drop only whitespace up to the scan pointer, and offer a
        // zero-width caret at the last pen without advancing it.
        while (cursor < line.scanEnd && cursor < text.size() && isLineSpace(text[cursor])) {
            if (hasCaret(out, cursor)) {
                if (out.caretBottom && !working.font) {
                    writeCaret(out, pen, lineTop, pen, -1);
                    return result(0, UnicodeTextLayoutExit::outsideText);
                }
                writeCaret(out, pen, lineTop, pen, working.font ? add(lineTop, height(*working.font)) : lineTop);
                return result(0, UnicodeTextLayoutExit::caret);
            }
            ++cursor;
        }
        if (maxFontHeight == 0 && working.font) maxFontHeight = height(*working.font);
        lineTop = add(lineTop, maxFontHeight);
        if (out.hitIndex && lineTop > out.hitY) {
            *out.hitIndex = signedWord(static_cast<Word>(cursor) - 1);
            return result(0, UnicodeTextLayoutExit::hit);
        }
        Coord width = add(sub(pen, startX), 1);
        if (glyph) width = sub(width, glyph->rightBearing);
        store(out.lastWidth, width);
        maxWidth = std::max(maxWidth, width);
        if (!state.wraps()) break;
    }
    return result(sub(candidateBottom, bounds.top), UnicodeTextLayoutExit::finished);
}

namespace {

template<class... Args>
Word sendTextPacket(Dispatch& host, Word id, Args... args) {
    struct {
        Packet header;
        Word words[sizeof...(args)];
    } packet{{12 + sizeof...(args) * sizeof(Word), id, sizeof...(args)}, {static_cast<Word>(args)...}};
    return host.vtable->send(&host, &packet.header);
}

class UnicodePixelLease {
public:
    UnicodePixelLease(Dispatch& host, Word sprite) : host_(host), sprite_(sprite) {}
    UnicodePixelLease(const UnicodePixelLease&) = delete;
    UnicodePixelLease& operator=(const UnicodePixelLease&) = delete;

    void acquire() {
        spriteeng::BitmapAcquirePacket request;
        request.id = sprite_;
        request.selector = 0;
        request.request = 0x10001;
        request.reply = &reply_;
        if (!host_.vtable->send(&host_, &request.header)) reply_.view = {};
    }

    ~UnicodePixelLease() {
        const auto& view = reply_.view;
        if (!view.pixels) return;
        if (view.flags & 0x20000u) {
            spriteeng::BitmapFreePacket request;
            request.pixels = view.pixels;
            host_.vtable->send(&host_, &request.header);
        } else {
            spriteeng::BitmapReleasePacket request;
            request.id = sprite_;
            request.selector = 0;
            request.update = 0;
            host_.vtable->send(&host_, &request.header);
        }
    }

    UnicodeGlyphSurface surface() const {
        const auto& view = reply_.view;
        return {reinterpret_cast<std::byte*>(view.pixels), signedWord(view.width), signedWord(view.height)};
    }

private:
    Dispatch& host_;
    Word sprite_;
    sprstuff::PixelReply reply_{};
};

class UnicodeTextSubscriber final : public Subscriber {
public:
    const char* __thiscall name() override { return "UnicodeTextOut"; } // 0x1000AF50

    bool __thiscall initialize(Dispatch* host) override { // 0x1000AE30
        host_ = host;
        state_.emplace(*host);
        host_->vtable->subscribe(host_, this, 0x927c, 0x9282);
        host_->vtable->subscribe(host_, this, 0x88dd, 0);
        for (Word id = 0x9283; id <= 0x9288; ++id) host_->vtable->subscribe(host_, this, id, 0);
        return true;
    }

    void __thiscall uninitialize() override { // 0x1000AEC0
        host_->vtable->unsubscribe(host_, this, 0x927c, 0x9282);
        host_->vtable->unsubscribe(host_, this, 0x88dd, 0);
        for (Word id = 0x9283; id <= 0x9288; ++id) host_->vtable->unsubscribe(host_, this, id, 0);
    }

    std::int32_t __thiscall receive(Packet* packet, Word* result) override { // 0x1000F380
        const auto* a = reinterpret_cast<const Word*>(packet + 1);
        UnicodeTextLayoutOutputs out;
        switch (packet->id) {
        case 0x927c: break;
        case 0x9286:
            out.lastWidth = reinterpret_cast<Coord*>(a[6]);
            out.maxWidth = reinterpret_cast<Coord*>(a[7]);
            break;
        case 0x9287:
            out.hitX = signedWord(a[6]);
            out.hitY = signedWord(a[7]);
            out.hitIndex = reinterpret_cast<Coord*>(a[8]);
            break;
        case 0x9288:
            out.caretIndex = a[6];
            out.caretLeft = reinterpret_cast<Coord*>(a[7]);
            out.caretTop = reinterpret_cast<Coord*>(a[8]);
            out.caretRight = reinterpret_cast<Coord*>(a[9]);
            out.caretBottom = reinterpret_cast<Coord*>(a[10]);
            break;
        default:
            return state_->receiveControl(packet, result);
        }
        *result = Word(draw(a[0], a[1], {signedWord(a[2]), signedWord(a[3]), signedWord(a[4]), signedWord(a[5])}, out));
        return 1;
    }

private:
    Coord draw(Word sprite, Word string, UnicodeTextBounds bounds, const UnicodeTextLayoutOutputs& out) { // 0x100105A0
        initializeUnicodeLayoutOutputs(out);
        const auto& primary = state_->slot(0);
        style_ = {primary.font(), primary.style()};
        UnicodePixelLease lease(*host_, sprite);
        Word record = 0;
        if (sprite != 0) {
            record = sendTextPacket(*host_, 0x8947, sprite, 0);
            if (record) {
                lease.acquire();
                if (style_.style.layoutMode == 2 && (bounds.left != bounds.right || bounds.top != bounds.bottom)) {
                    const auto width = lease.surface().width;
                    const auto left = bounds.left;
                    bounds.left = sub(width, bounds.right);
                    bounds.right = sub(width, left);
                }
            } else {
                const auto height = draw(0, string, bounds, {});
                bounds.bottom = add(bounds.top, height);
                if (height) {
                    const auto width = sub(bounds.right, bounds.left);
                    record = sendTextPacket(*host_, 0x894e, sprite, width, height, 0, 0, 0, 0);
                    if (record) {
                        sendTextPacket(*host_, 0x88d0, sprite, 0, bounds.left, bounds.top, 0);
                        bounds = {0, 0, width, height};
                    }
                    else bounds.right = width;
                }
                if (record && style_.font)
                    sendTextPacket(*host_, 0x895c, sprite, 0, style_.font->rasterMode() > 2 ? 0 : 1);
                lease.acquire();
            }
        }

        const auto surface = lease.surface();
        if (!bounds.left && !bounds.top && !bounds.right && !bounds.bottom) {
            if (record) bounds = {0, 0, surface.width, surface.height};
        } else if (record) {
            bounds.left = std::max<Coord>(0, bounds.left);
            bounds.top = std::max<Coord>(0, bounds.top);
            bounds.right = std::min(bounds.right, surface.width);
            bounds.bottom = std::min(bounds.bottom, surface.height);
            if (bounds.left >= bounds.right || bounds.top >= bounds.bottom) return 0;
        } else {
            bounds.top = 0;
            bounds.bottom = 32768;
        }

        const auto length = sendTextPacket(*host_, 0x9ca7, string);
        auto units = std::unique_ptr<char16_t[]>(signedWord(length) > 0 ? new (std::nothrow) char16_t[length] : nullptr);
        const auto* data = reinterpret_cast<const char16_t*>(sendTextPacket(*host_, 0x9ca5, string));
        if (length && (!units || !data)) return 0;
        if (length) std::memcpy(units.get(), data, length * sizeof(char16_t));
        const auto layout = layoutUnicodeText(*state_, style_, units.get(), length, bounds, out,
                                              surface.pixels ? &surface : nullptr);
        if (layout.exit == UnicodeTextLayoutExit::finished) {
            if (record) sendTextPacket(*host_, 0x8948, sprite, 0, bounds.left, bounds.top, bounds.right, bounds.bottom);
            units.reset();
            store(out.maxWidth, layout.maxWidth);
        }
        return layout.result;
    }

    Dispatch* host_ = nullptr;
    std::optional<UnicodeTextState> state_;
    WorkingStyle style_{};
};

} // namespace

Subscriber* createUnicodeTextSubscriber() {
    return new (std::nothrow) UnicodeTextSubscriber;
}

} // namespace nr2003::paintkit::play50
