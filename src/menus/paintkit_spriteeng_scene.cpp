#include "paintkit_spriteeng_leases.h"

#include "paintkit_play50_dispatch.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <new>

namespace nr2003::paintkit::spriteeng {
namespace {

using Int = std::int32_t;
using Word = std::uint32_t;
using Byte = std::uint8_t;

Word spritePalette[256]{}; // 0x100282C8

Byte* surfacePixel(SpriteSurface32 surface, Int x, Int y) {
    return surface.pixels + (static_cast<Word>(y) - static_cast<Word>(surface.origin.y)) * surface.pitch +
           (static_cast<Word>(x) - static_cast<Word>(surface.origin.x)) * sizeof(Word);
}

void fillBackground(SpriteSurface32 surface, BitmapDamage rect, Word color) { // 0x10002560
    if (rect.left >= rect.right || rect.top >= rect.bottom) return;
    const Word rowBytes = (static_cast<Word>(rect.right) - static_cast<Word>(rect.left)) * sizeof(Word);
    for (Int y = rect.top; y < rect.bottom; ++y) {
        auto* output = surfacePixel(surface, rect.left, y);
        for (Word offset = 0; offset < rowBytes; offset += sizeof(Word))
            std::memcpy(output + offset, &color, sizeof color);
    }
}

bool contains(BitmapDamage outer, BitmapDamage inner) {
    return outer.left <= inner.left && outer.top <= inner.top &&
           outer.right >= inner.right && outer.bottom >= inner.bottom;
}

bool mergeDamage(std::vector<BitmapDamage>& ready, BitmapDamage& next) {
    for (auto it = ready.begin(); it != ready.end();) {
        auto& prior = *it;
        if (contains(prior, next)) return false;
        if (contains(next, prior)) {
            it = ready.erase(it);
            continue;
        }
        if (next.left == prior.left && next.right == prior.right &&
            next.top <= prior.bottom && next.bottom >= prior.top) {
            next.top = (std::min)(next.top, prior.top);
            next.bottom = (std::max)(next.bottom, prior.bottom);
            it = ready.erase(it);
            continue;
        }

        if (next.top < prior.bottom && next.bottom > prior.top) {
            const bool extendsAbove = next.top < prior.top;
            const bool extendsBelow = next.bottom > prior.bottom;
            if (extendsAbove != extendsBelow) {
                if (next.left >= prior.left && next.right <= prior.right) {
                    if (extendsBelow) next.top = prior.bottom;
                    else next.bottom = prior.top;
                    ++it;
                    continue;
                }
                if (prior.left >= next.left && prior.right <= next.right) {
                    if (prior.bottom > next.bottom) {
                        prior.top = next.bottom;
                        ++it;
                        continue;
                    }
                    if (prior.top < next.top) {
                        prior.bottom = next.top;
                        ++it;
                        continue;
                    }
                }
            }
            if (next.right >= prior.left && next.left <= prior.right) {
                const Int top = (std::max)(next.top, prior.top);
                const Int bottom = (std::min)(next.bottom, prior.bottom);
                const BitmapDamage band{(std::min)(next.left, prior.left), top,
                                        (std::max)(next.right, prior.right), bottom};
                auto upper = next.top < prior.top ? next : prior;
                upper.bottom = top;
                const bool lowerExists = next.bottom != prior.bottom;
                auto lower = next.bottom > prior.bottom ? next : prior;
                lower.top = bottom;
                ready.erase(it);
                if (upper.top != upper.bottom) {
                    const BitmapDamage bands[]{upper, band};
                    ready.insert(ready.begin(), bands, bands + 2);
                } else {
                    ready.insert(ready.begin(), band);
                }
                next = lower;
                return lowerExists;
            }
        }
        ++it;
    }
    ready.push_back(next);
    return false;
}

SpriteLeaseRecord* recordOf(SpriteView* view) {
    return static_cast<SpriteLeaseRecord*>(view);
}

void unlink(SpriteLeaseState& state, SpriteLeaseRecord& record) {
    if (record.previous) record.previous->next = record.next;
    else state.first = recordOf(record.next);
    if (record.next) record.next->previous = record.previous;
}

void insertByDepth(SpriteLeaseState& state, SpriteLeaseRecord& record) { // 0x10007EE0
    SpriteView* after = state.first;
    SpriteView* before = nullptr;
    while (after && recordOf(after)->depth >= record.depth) {
        before = after;
        after = after->next;
    }
    record.previous = before;
    record.next = after;
    if (before) before->next = &record;
    else state.first = &record;
    if (after) after->previous = &record;
}

BitmapDamage bounds(const SpriteView& view) {
    return {view.left, view.top, view.right, view.bottom};
}

void setBounds(SpriteView& view, BitmapDamage rect) {
    view.left = rect.left;
    view.top = rect.top;
    view.right = rect.right;
    view.bottom = rect.bottom;
}

bool sameBounds(const SpriteView& view, BitmapDamage rect) {
    return view.left == rect.left && view.top == rect.top &&
           view.right == rect.right && view.bottom == rect.bottom;
}

void insertBackground(SpriteLeaseState& state, BitmapDamage rect) {
    auto* background = new SpriteLeaseRecord;
    background->depth = 0xffff;
    background->format = 0x8021;
    background->pixels = state.backingPixels;
    background->width = static_cast<Word>(rect.right) - static_cast<Word>(rect.left);
    background->height = static_cast<Word>(rect.bottom) - static_cast<Word>(rect.top);
    background->scalePercent = 100.0;
    background->lastDrawn = rect;
    setBounds(*background, rect);
    insertByDepth(state, *background);
}

void queueExposure(SpriteLeaseState& state, BitmapDamage rect) { // 0x100064D0
    if (!state.first || state.first->id != 0) {
        insertBackground(state, rect);
        state.first->dirty = false;
    }
    state.first->pendingDamage.push_back(rect);
}

Int addPixels(Int position, std::int64_t delta) {
    return static_cast<Int>(static_cast<Word>(position) + static_cast<Word>(delta));
}

bool reuseScale(double percent) { return percent == 0.0 || std::isnan(percent); }

} // namespace

bool placeBitmap(SpriteLeaseState& state, Word id, Word selector, std::uint16_t depth,
                 SpritePosition anchor, SpritePosition position, double percent) { // 0x10006710
    if (id == 0) return false;
    auto* record = recordOf(findView(state.first, id, selector));
    const bool existing = record != nullptr;
    bool wasDirty = false;
    if (existing) {
        wasDirty = record->dirty;
        record->selector = selector;
        if (record->depth != depth) {
            record->depth = depth;
            record->dirty = true;
            unlink(state, *record);
            insertByDepth(state, *record);
        }
    } else {
        if (!state.dispatch) return true;
        record = loadSpriteRecord(*state.dispatch, id, selector, depth);
        if (!record) return true;
        insertByDepth(state, *record);
    }

    if (reuseScale(percent)) percent = record->scalePercent;
    BitmapDamage rect;
    if (percent == 100.0) {
        rect = {position.x, position.y, addPixels(position.x, record->width),
                addPixels(position.y, record->height)};
        record->inverseScale = 1.0;
        record->sampleOffsetX = record->sampleOffsetY = 0.0;
    } else {
        percent = std::clamp(percent, 1.0, 5000.0);
        const double ratio = percent * 0.01;
        const double x = (1.0 - ratio) * anchor.x;
        const double y = (1.0 - ratio) * anchor.y;
        const double left = std::ceil(x), top = std::ceil(y);
        const double right = std::floor((record->width - 0.01) * ratio + x);
        const double bottom = std::floor((record->height - 0.01) * ratio + y);
        rect = {addPixels(position.x, static_cast<std::int64_t>(left)),
                addPixels(position.y, static_cast<std::int64_t>(top)),
                addPixels(position.x, static_cast<std::int64_t>(right) + 1),
                addPixels(position.y, static_cast<std::int64_t>(bottom) + 1)};
        record->inverseScale = 1.0 / ratio;
        record->sampleOffsetX = (left - x) * record->inverseScale;
        record->sampleOffsetY = (top - y) * record->inverseScale;
    }
    record->scalePercent = percent;
    if (existing && !sameBounds(*record, rect)) {
        record->dirty = true;
        if (!wasDirty) queueExposure(state, bounds(*record));
    }
    setBounds(*record, rect);
    return !existing;
}

bool scaleBitmap(SpriteLeaseState& state, Word id, Word selector, double percent) { // 0x10006A80
    if (id == 0) return false;
    if (reuseScale(percent)) return true;
    auto* record = recordOf(findView(state.first, id, selector));
    if (!record) return false;

    record->selector = selector;
    record->scalePercent = std::clamp(percent, 1.0, 5000.0);
    const double ratio = record->scalePercent * 0.01;
    const Int right = addPixels(record->left, static_cast<std::int64_t>(std::floor((record->width - 0.1) * ratio)) + 1);
    const Int bottom = addPixels(record->top, static_cast<std::int64_t>(std::floor((record->height - 0.1) * ratio)) + 1);
    if (right != record->right || bottom != record->bottom) {
        if (!record->dirty) queueExposure(state, bounds(*record));
        record->dirty = true;
        record->right = right;
        record->bottom = bottom;
        record->inverseScale = 1.0 / ratio;
        record->sampleOffsetX = record->sampleOffsetY = 0.0;
    }
    return true;
}

void setBackgroundIndex(SpriteLeaseState& state, Word index) { // 0x100046C6
    state.backgroundIndex = static_cast<Byte>(index);
    state.backgroundUsesArgb = false;
}

void setBackgroundArgb(SpriteLeaseState& state, Word red, Word green,
                       Word blue, Word alpha) { // 0x100046D8
    state.backgroundArgb = (alpha << 24) | ((red & 0xff) << 16) | ((green & 0xff) << 8) | (blue & 0xff);
    state.backgroundUsesArgb = true;
}

bool setSpritePalette(const Byte* rgb, Word first, Word count) { // 0x10005B02
    if (!rgb || first > 256 || count > 256 - first) return false;
    for (Word i = first; i < first + count; ++i, rgb += 3)
        spritePalette[i] = 0xff000000 | (static_cast<Word>(rgb[0]) << 16) | (static_cast<Word>(rgb[1]) << 8) | rgb[2];
    spritePalette[0] &= 0x00ffffff;
    spritePalette[255] &= 0x00ffffff;
    return true;
}

bool drawBitmapBackground(const SpriteLeaseState& state, SpriteSurface32 surface,
                          BitmapDamage clip) { // 0x10009460
    if (!surface.pixels || surface.width > surface.pitch / sizeof(Word)) return false;
    using Edge = std::int64_t;
    clip.left = (std::max)(clip.left, surface.origin.x);
    clip.top = (std::max)(clip.top, surface.origin.y);
    clip.right = static_cast<Int>((std::min<Edge>)(clip.right, Edge{surface.origin.x} + surface.width));
    clip.bottom = static_cast<Int>((std::min<Edge>)(clip.bottom, Edge{surface.origin.y} + surface.height));
    if (clip.left >= clip.right || clip.top >= clip.bottom) return true;
    const Word color = state.backgroundUsesArgb ? state.backgroundArgb : spritePalette[state.backgroundIndex] | 0xff000000;
    BitmapDamage copy{
        (std::max)(clip.left, 0), (std::max)(clip.top, 0),
        static_cast<Int>((std::min<Edge>)(clip.right, state.backingWidth)),
        static_cast<Int>((std::min<Edge>)(clip.bottom, state.backingHeight))};
    if (!state.backingPixels || copy.left >= copy.right || copy.top >= copy.bottom) {
        fillBackground(surface, clip, color);
        return true;
    }

    const Word stride = state.backingWidth * sizeof(Word);
    const Word rowBytes = static_cast<Word>(copy.right - copy.left) * sizeof(Word);
    for (Int y = copy.top; y < copy.bottom; ++y) {
        const Byte* row = state.backingPixels + static_cast<Word>(y) * stride + copy.left * sizeof(Word);
        std::memcpy(surfacePixel(surface, copy.left, y), row, rowBytes);
    }
    fillBackground(surface, {clip.left, clip.top, clip.right, copy.top}, color);
    fillBackground(surface, {clip.left, copy.top, copy.left, copy.bottom}, color);
    fillBackground(surface, {copy.right, copy.top, clip.right, copy.bottom}, color);
    fillBackground(surface, {clip.left, copy.bottom, clip.right, clip.bottom}, color);
    return true;
}

void coalesceSpriteDamage(std::vector<BitmapDamage>& destination,
                          std::vector<BitmapDamage>& source) { // 0x10006E00
    for (auto next : source)
        while (mergeDamage(destination, next)) {}
    source.clear();
}

void removeBitmaps(SpriteLeaseState& state, Word id, Word selector) { // 0x10006BF0
    const Word group = selector >> 16;
    for (auto* record = state.first; record;) {
        auto* next = recordOf(record->next);
        if (record->id != 0 && (id == 0 || record->id == id) &&
            (selector == 0 || selector == record->selector ||
             (group == 0 && record->selector == 0 && record->id == id) ||
             ((selector & 0xffff) == 0 && group == (record->selector >> 16)))) {
            const auto oldBounds = bounds(*record);
            if (state.first->id != 0) { // 0x10007C8E: reuse a record for the backing surface.
                record->id = 0;
                record->depth = 0xffff;
                record->dirty = false;
                record->format = 0x8021;
                record->adoptStorage(nullptr, state.backingWidth * state.backingHeight * sizeof(Word));
                record->pixels = state.backingPixels;
                unlink(state, *record);
                insertByDepth(state, *record);
                state.first->pendingDamage.push_back(oldBounds);
            } else {
                auto& background = *state.first;
                background.exposedDamage.push_back(oldBounds);
                coalesceSpriteDamage(background.pendingDamage, background.exposedDamage);
                unlink(state, *record);
                delete record;
            }
        }
        record = next;
    }
}

namespace {

bool nonempty(BitmapDamage rect) {
    return rect.left < rect.right && rect.top < rect.bottom;
}

BitmapDamage intersect(BitmapDamage a, BitmapDamage b) {
    return {(std::max)(a.left, b.left), (std::max)(a.top, b.top),
            (std::min)(a.right, b.right), (std::min)(a.bottom, b.bottom)};
}

BitmapDamage translate(BitmapDamage rect, std::int64_t x, std::int64_t y) {
    return {addPixels(rect.left, x), addPixels(rect.top, y),
            addPixels(rect.right, x), addPixels(rect.bottom, y)};
}

BitmapDamage viewport(const SpriteLeaseState& state) {
    const auto origin = state.displayOrigin;
    return {origin.x, origin.y, addPixels(origin.x, state.displayWidth),
            addPixels(origin.y, state.displayHeight)};
}

Word sendDisplay(play50::Dispatch& dispatch, Word event) {
    play50::Packet packet{0x0c, event, 0};
    return dispatch.vtable->send(&dispatch, &packet);
}

void releaseBacking(SpriteLeaseState& state) {
    if (state.ownsBacking) {
        BitmapFreePacket packet;
        packet.pixels = state.backingPixels;
        freeBitmap(packet);
    }
    state.backingPixels = nullptr;
    state.ownsBacking = false;
}

class BackingLease {
public:
    BackingLease(play50::Dispatch* dispatch, Word id, Word request = 1) : dispatch_(dispatch), id_(id) {
        if (!dispatch_ || (!id_ && request == 1)) return;
        BitmapAcquirePacket packet;
        packet.id = id_;
        packet.selector = 0;
        packet.request = request;
        packet.reply = &reply_;
        if (!dispatch_->vtable->send(dispatch_, &packet.header)) reply_ = {};
    }
    ~BackingLease() noexcept(false) { // 0x100060A0
        if (!reply_.view.pixels) return;
        if (reply_.view.flags & 0x20000) {
            BitmapFreePacket packet;
            packet.pixels = reply_.view.pixels;
            dispatch_->vtable->send(dispatch_, &packet.header);
        } else {
            BitmapReleasePacket packet;
            packet.id = id_;
            packet.selector = packet.update = 0;
            dispatch_->vtable->send(dispatch_, &packet.header);
        }
    }
    const sprstuff::PixelView& pixels() const { return reply_.view; }

private:
    play50::Dispatch* dispatch_;
    Word id_;
    sprstuff::PixelReply reply_{};
};

void redrawBehind(SpriteLeaseRecord* record, BitmapDamage region) { // 0x10007930
    for (; record; record = recordOf(record->previous)) {
        const auto affected = record->id == 0 ? region : intersect(region, bounds(*record));
        if (nonempty(affected)) record->pendingDamage.push_back(affected);
    }
}

bool isSpecialSurface(const SpriteLeaseRecord& record) { return (record.format & 0x7f) == 6; }

void seedRedraw(SpriteLeaseState& state, BitmapDamage view) {
    for (auto* record = state.first; record; record = recordOf(record->next)) {
        if (record->dirty || (isSpecialSurface(*record) && !record->pendingDamage.empty())) {
            record->pendingDamage.clear();
            const auto clipped = intersect(bounds(*record), view);
            if (nonempty(clipped)) {
                queueExposure(state, clipped);
                record->pendingDamage.push_back(clipped);
                record->dirty = true;
            }
        } else {
            for (auto& rect : record->pendingDamage)
                rect = translate(rect, record->left, record->top);
        }
    }
}

void propagateRedraw(SpriteLeaseState& state, BitmapDamage view) {
    for (auto* back = state.first; back; back = recordOf(back->next)) {
        for (auto* front = recordOf(back->next); front; front = recordOf(front->next)) {
            for (std::size_t i = 0; i < back->pendingDamage.size(); ++i) {
                const bool wasLast = i + 1 == back->pendingDamage.size();
                const auto overlap = intersect(back->pendingDamage[i], bounds(*front));
                if (!nonempty(overlap)) continue;
                if (isSpecialSurface(*front)) {
                    if (front->dirty) continue;
                    const auto clipped = intersect(bounds(*front), view);
                    if (!nonempty(clipped)) continue;
                    front->exposedDamage.push_back(clipped);
                    front->dirty = true;
                    redrawBehind(recordOf(front->previous), clipped);
                    if (state.first->id != 0) queueExposure(state, clipped);
                    if (wasLast) break;
                } else {
                    if (!front->dirty) front->exposedDamage.push_back(overlap);
                    redrawBehind(recordOf(back->previous), overlap);
                    if (state.first->id != 0) queueExposure(state, overlap);
                }
            }
        }
    }
}

void composeSpriteFrame(SpriteLeaseState& state, Byte* pixels) { // 0x100071C0
    const auto view = viewport(state);
    const SpriteSurface32 surface{pixels, state.displayWidth, state.displayHeight,
                                  state.displayPitch, state.displayOrigin};
    seedRedraw(state, view);
    propagateRedraw(state, view);
    for (auto* record = state.first; record; record = recordOf(record->next)) {
        auto& pending = record->pendingDamage;
        auto& exposed = record->exposedDamage;
        pending.insert(pending.end(), exposed.begin(), exposed.end());
        exposed.clear();
        coalesceSpriteDamage(exposed, pending);
    }
    for (auto* record = state.first; record; record = recordOf(record->next)) {
        auto& regions = record->exposedDamage;
        if (regions.empty()) continue;
        for (const auto& region : regions) {
            const auto clipped = intersect(region, view);
            if (!nonempty(clipped)) continue;
            if (record->id == 0) drawBitmapBackground(state, surface, clipped);
            else if (!isSpecialSurface(*record)) drawSpriteBitmap(*record, surface, clipped);
            record->lastDrawn = translate(clipped, -std::int64_t{view.left}, -std::int64_t{view.top});
            state.pendingDisplayDamage.push_back(record->lastDrawn);
        }
        record->dirty = false;
        regions.clear();
    }
}

} // namespace

void invalidateSpriteRect(SpriteLeaseState& state, BitmapDamage region) { // 0x1000476C
    if (!(region.left || region.top || region.right || region.bottom))
        queueExposure(state, viewport(state));
    else if (nonempty(region))
        queueExposure(state, region);
}

Word presentSpriteFrame(SpriteLeaseState& state) { // 0x10006C60
    if (!state.dispatch) return 0;
    auto& dispatch = *state.dispatch;
    const auto send = [&](Word event) { return sendDisplay(dispatch, event); };
    if (auto* pixels = reinterpret_cast<Byte*>(send(0xc3b8))) {
        composeSpriteFrame(state, pixels);
        send(0xc3b9);
    }
    auto& reported = state.frameDamage;
    coalesceSpriteDamage(reported, state.pendingDisplayDamage);
    if (!reported.empty()) {
        send(0xc3bf);
        for (const auto& rect : reported) {
            struct {
                play50::Packet header;
                BitmapDamage region;
            } update{{0x1c, 0xc3ba, 4}, rect};
            dispatch.vtable->send(&dispatch, &update.header);
        }
        send(0xc3c0);
    }
    const auto count = static_cast<Word>(reported.size());
    reported.clear();
    return count;
}

void initializeSpriteDisplay(SpriteLeaseState& state, play50::Dispatch& dispatch) { // 0x10003B60
    if (!state.first) insertBackground(state, {});
    state.dispatch = &dispatch;
    state.displayWidth = sendDisplay(dispatch, 0xc3bb);
    state.displayHeight = sendDisplay(dispatch, 0xc3bc);
    state.displayPitch = sendDisplay(dispatch, 0xc3bd);
    state.displayFormat = sendDisplay(dispatch, 0xc3be);
}

bool selectSpriteBacking(SpriteLeaseState& state, Word bitmapId) { // 0x10005D30 / 0x100063C4
    BackingLease lease(state.dispatch, bitmapId);
    const auto& bitmap = lease.pixels();
    state.displayOrigin = {};
    Word width = 0, height = 0;
    if (bitmap.pixels) {
        width = bitmap.width;
        height = bitmap.height;
        const auto count = static_cast<std::uint64_t>(width) * height;
        const auto limit = (0xffffffffu - 16) / sizeof(Word);
        if (count > limit) return false;
        const auto oldCount = static_cast<std::uint64_t>(state.backingWidth) * state.backingHeight;
        if (!state.ownsBacking || count != oldCount) {
            auto* buffer = allocateSpritePixels(static_cast<Word>(count * sizeof(Word)));
            if (!buffer) return false;
            releaseBacking(state);
            state.backingPixels = buffer;
            state.ownsBacking = true;
        }
        if (state.backingPixels != bitmap.pixels)
            std::memcpy(state.backingPixels, bitmap.pixels, static_cast<Word>(count * sizeof(Word)));
    } else {
        releaseBacking(state);
    }
    state.backingWidth = width;
    state.backingHeight = height;
    if (!state.first) insertBackground(state, {});
    setBounds(*state.first, {0, 0, static_cast<Int>(width), static_cast<Int>(height)});
    if (bitmap.pixels) {
        state.first->width = width;
        state.first->height = height;
    }
    for (auto* record = state.first; record; record = recordOf(record->next))
        if (record->id == 0) record->pixels = state.backingPixels;
    queueExposure(state, viewport(state));
    return bitmap.pixels != nullptr;
}

void destroySpriteScene(SpriteLeaseState& state) { // 0x10003890
    while (state.first) {
        auto* next = recordOf(state.first->next);
        delete state.first;
        state.first = next;
    }
    releaseBacking(state);
    state = SpriteLeaseState{};
}

void moveBitmap(SpriteLeaseState& state, Word id, Word selector, SpritePosition delta,
                Word depthDelta, Word percent) { // 0x10004352 / 0x100043F8
    if (id == 0) return;
    if (auto* record = recordOf(findView(state.first, id, selector))) {
        record->selector = selector;
        if (depthDelta) {
            record->depth = static_cast<std::uint16_t>(record->depth + depthDelta);
            record->dirty = true;
            unlink(state, *record);
            insertByDepth(state, *record);
        }
        if (delta.x || delta.y) {
            record->dirty = true;
            const auto old = bounds(*record);
            queueExposure(state, old);
            setBounds(*record, translate(old, delta.x, delta.y));
        }
    }
    if (percent) scaleBitmap(state, id, selector, percent);
}

void setSpriteDisplayOrigin(SpriteLeaseState& state, SpritePosition position) { // 0x1000480D
    const auto old = state.displayOrigin;
    if (old.x != position.x || old.y != position.y) {
        state.displayOrigin = position;
        invalidateSpriteRect(state, {});
    }
    if (!state.dispatch) return;
    auto& dispatch = *state.dispatch;
    struct {
        play50::Packet header;
        SpritePosition delta;
    } packet{{0x14, 0x8946, 2},
        {addPixels(position.x, -std::int64_t{old.x}), addPixels(position.y, -std::int64_t{old.y})}};
    dispatch.vtable->send(&dispatch, &packet.header);
}

void querySpriteDisplayOrigin(const SpriteLeaseState& state, Int* x, Int* y) { // 0x1000454C
    if (x) *x = state.displayOrigin.x;
    if (y) *y = state.displayOrigin.y;
}

void invalidateBitmapRect(SpriteLeaseState& state, Word id, Word selector,
                          BitmapDamage region) { // 0x10004A11
    if (id == 0xfffffffe) {
        state.pendingDisplayDamage.push_back(region);
    } else if (id == 0 || id == 0xffffffff) {
        invalidateSpriteRect(state, translate(region, state.displayOrigin.x, state.displayOrigin.y));
    } else if (const auto* record = findView(state.first, id, selector)) {
        const auto edge = [&](Int value, Int origin) {
            const double position = static_cast<Word>(value) * record->scalePercent * 0.01 + origin;
            return addPixels(0, static_cast<std::int64_t>(position));
        };
        invalidateSpriteRect(state, {edge(region.left, record->left), edge(region.top, record->top),
                                     edge(region.right, addPixels(record->left, 1)),
                                     edge(region.bottom, addPixels(record->top, 1))});
    }
}

namespace {

SpriteLeaseRecord* firstSpriteById(const SpriteLeaseState& state, Word id) {
    auto* record = state.first;
    while (record && record->id != id) record = recordOf(record->next);
    return record;
}

Word pixelBytes(Word width, Word height) {
    const auto count = static_cast<std::uint64_t>(width) * height;
    constexpr Word limit = ((std::numeric_limits<Word>::max)() - 16) / sizeof(Word);
    return count <= limit ? static_cast<Word>(count * sizeof(Word)) : (std::numeric_limits<Word>::max)();
}

SpriteLeaseRecord* insertBitmapStorage(SpriteLeaseState& state, Word id, Word selector,
                                       std::uint16_t depth, BitmapDamage rect, Word format,
                                       Byte* pixels, Word bytes) { // 0x10007AC0
    auto* record = new (std::nothrow) SpriteLeaseRecord;
    if (!record) {
        BitmapFreePacket packet;
        packet.pixels = pixels;
        freeBitmap(packet);
        return nullptr;
    }
    record->adoptStorage(pixels, bytes);
    record->id = id;
    record->selector = selector;
    record->depth = depth;
    record->format = format;
    record->width = static_cast<Word>(rect.right) - static_cast<Word>(rect.left);
    record->height = static_cast<Word>(rect.bottom) - static_cast<Word>(rect.top);
    setBounds(*record, rect);
    record->lastDrawn = rect;
    record->scalePercent = 100.0;
    record->dirty = true;
    insertByDepth(state, *record);
    return record;
}

} // namespace

const Word* spritePaletteColors() { return spritePalette; }
Word spritePaletteColor(Byte index) { return spritePalette[index]; }

SpriteLeaseRecord* createSolidSprite(SpriteLeaseState& state, Word id, Word flags,
                                    Word width, Word height, Byte colorIndex) { // 0x10006620
    if (!id) return nullptr;
    const Word bytes = pixelBytes(width, height);
    auto* pixels = allocateSpritePixels(bytes);
    if (!pixels) return nullptr;
    const auto paletteColor = spritePalette[colorIndex];
    const auto color = (flags & 0x3000) == 0x2000 ? (paletteColor & 0xff) << 24 : paletteColor;
    std::fill_n(reinterpret_cast<Word*>(pixels), bytes / sizeof(Word), color);
    return insertBitmapStorage(state, id, 0, 0, {0, 0, static_cast<Int>(width), static_cast<Int>(height)},
                               0x4021, pixels, bytes);
}

namespace {

Word tableWord(const Byte* source) {
    Word value;
    std::memcpy(&value, source, sizeof value);
    return value;
}

void markTableUsers(SpriteLeaseState& state, Word slot) {
    for (auto* record = state.first; record; record = recordOf(record->next))
        if ((record->format & 0x3000) == 0x2000 && ((record->format >> 8) & 0xf) == slot)
            record->dirty = true;
}

} // namespace

void setSpriteTable(SpriteLeaseState& state, Word slot, const Byte* bytes, Word size) { // 0x10008B60
    if (slot >= 16) return;
    auto& table = state.spriteTables[slot];
    std::vector<Byte>().swap(table);
    if (!bytes) return;
    if (size >= 8 && tableWord(bytes) == 0x314c4254) {
        const Word payload = tableWord(bytes + 4);
        if (payload <= size - 8) table.assign(bytes, bytes + 8 + payload);
    }
    markTableUsers(state, slot);
}

void setSpriteTableResource(SpriteLeaseState& state, Word slot, Word resourceId) { // 0x1000489E
    if (slot >= 16) return;
    if (!resourceId) {
        setSpriteTable(state, slot, nullptr, 0);
    } else if (state.dispatch) {
        auto& dispatch = *state.dispatch;
        constexpr Word type = 0x4c425453; // STBL
        const auto* bytes = dispatch.vtable->borrow(&dispatch, resourceId, type);
        const Word size = bytes ? dispatch.vtable->resourceSize(&dispatch, resourceId, type) : 0;
        setSpriteTable(state, slot, reinterpret_cast<const Byte*>(bytes), size);
        dispatch.vtable->release(&dispatch, resourceId, type);
    }
}

bool remapSpriteTable(SpriteLeaseState& state, Word slot, const Byte* lookup, Word size) { // 0x10008C00
    if (slot >= 16 || !lookup || size < 512) return false;
    auto& table = state.spriteTables[slot];
    if (table.size() < 12) return false;
    const Word rows = 1u << (tableWord(table.data() + 8) & 31);
    if (rows > (table.size() - 12) / 256) return false;
    auto* const pixels = table.data() + 12;
    for (std::size_t i = table.size() - 12; i-- > 0;) pixels[i] = lookup[pixels[i]];

    Byte row[256];
    for (Word y = 0; y < rows; ++y) {
        auto* const source = pixels + y * 256;
        for (Word x = 0; x < 256; ++x) row[x] = source[lookup[256 + x]];
        std::memcpy(source, row, sizeof row);
    }
    markTableUsers(state, slot);
    return true;
}

void applySpriteTable(SpriteLeaseState& state, Word id, Word slot) { // 0x1000A3D0
    auto* record = firstSpriteById(state, id);
    if (!record || !record->storage() || slot >= 16) return;
    const auto& table = state.spriteTables[slot];
    if (table.size() < 12) return;
    const Word offset = (0x100u << (tableWord(table.data() + 8) & 31)) - 0xf4;
    if (offset > table.size() || table.size() - offset < 256) return;
    const Byte* const lookup = table.data() + offset;
    Byte* pixels = record->storage();
    std::uint64_t count;
    switch (record->format & 0x7f) {
        case 0:
            count = static_cast<std::uint64_t>(record->width) * record->height;
            if (count > record->storageBytes()) return;
            break;
        case 4:
            if (!record->storageBytes()) return;
            count = *pixels++;
            if (count >= record->storageBytes()) return;
            break;
        default: return;
    }
    for (Word i = 0; i < count; ++i) pixels[i] = lookup[pixels[i]];
}

namespace {

Int truncateCoordinate(double value) {
    if (value >= 2147483648.0 || value < -2147483648.0 || std::isnan(value))
        return (std::numeric_limits<Int>::min)();
    return static_cast<Int>(value);
}

void resizeSprite(SpriteLeaseState& state, SpriteLeaseRecord& record, SpritePosition origin,
                  Word width, Word height) { // 0x1000B790
    if (!origin.x && !origin.y && record.width == width && record.height == height) return;
    const bool packed = (record.format & 0x7f) == 0x25;
    expandSpriteStorage(state, record);
    if (packed && (record.format & 0x7f) != 0x21 && record.storage()) return;
    const Word bytes = pixelBytes(width, height);
    Byte* const pixels = allocateSpritePixels(bytes);
    if (!pixels) return;

    const auto sx = (std::max)(std::int64_t{0}, static_cast<std::int64_t>(origin.x));
    const auto sy = (std::max)(std::int64_t{0}, static_cast<std::int64_t>(origin.y));
    const auto dx = (std::max)(std::int64_t{0}, -std::int64_t{origin.x});
    const auto dy = (std::max)(std::int64_t{0}, -std::int64_t{origin.y});
    const auto cols = (std::min)(std::int64_t{width} - dx, std::int64_t{record.width} - sx);
    const auto rows = (std::min)(std::int64_t{height} - dy, std::int64_t{record.height} - sy);
    if (cols > 0 && rows > 0 && record.storage() &&
        pixelBytes(record.width, record.height) <= record.storageBytes()) {
        const Word pitch = width * sizeof(Word);
        const Word prefix = static_cast<Word>(dx) * sizeof(Word);
        const Word copy = static_cast<Word>(cols) * sizeof(Word);
        const Word first = static_cast<Word>(dy) * pitch;
        std::memset(pixels, 0, first);
        auto* to = pixels + first;
        const auto* from = record.storage() + (static_cast<Word>(sy) * record.width + static_cast<Word>(sx)) * 4;
        for (Word y = 0; y < rows; ++y) {
            std::memset(to, 0, prefix);
            std::memcpy(to + prefix, from, copy);
            std::memset(to + prefix + copy, 0, pitch - prefix - copy);
            to += pitch;
            if (y + 1 < rows) from += record.width * sizeof(Word);
        }
        std::memset(to, 0, bytes - static_cast<Word>(to - pixels));
    } else {
        std::memset(pixels, 0, bytes);
    }

    const double factor = record.scalePercent * 0.01;
    record.right = truncateCoordinate(record.right - static_cast<Int>(record.width - width) * factor);
    record.bottom = truncateCoordinate(record.bottom - static_cast<Int>(record.height - height) * factor);
    record.width = width;
    record.height = height;
    record.dirty = true;
    record.adoptStorage(pixels, bytes);
    record.streamBytes = bytes / sizeof(Word);
    if (packed) packSpriteStorage(state, record);
}

struct ColorMask {
    Word bits = 0, value = 0;

    void set(Int channel, unsigned shift) {
        if (channel < 0) return;
        bits |= 0xffu << shift;
        value |= static_cast<Word>(static_cast<Byte>(channel)) << shift;
    }

    void write(Byte* pixels, Word bytes) const {
        auto* out = reinterpret_cast<Word*>(pixels);
        const Word count = bytes / sizeof(Word);
        if (bits == 0xffffffffu) std::fill_n(out, count, value);
        else if (bits != 0) for (Word i = 0; i < count; ++i) out[i] = (out[i] & ~bits) | value;
    }
};

} // namespace

SpriteLeaseRecord* setSpriteColor(SpriteLeaseState& state, Word id, Word width, Word height,
                                 Int red, Int green, Int blue, Int alpha) { // 0x1000B980
    if (!id || static_cast<Int>(width) < 0 || static_cast<Int>(height) < 0) return nullptr;
    ColorMask color;
    color.set(blue, 0);
    color.set(green, 8);
    color.set(red, 16);
    color.set(alpha, 24);
    if (auto* record = firstSpriteById(state, id)) {
        expandSpriteStorage(state, *record);
        invalidateSpriteRect(state, bounds(*record));
        bool changed = record->width != width || record->height != height;
        if (changed) resizeSprite(state, *record, {}, width, height);
        const Word bytes = pixelBytes(record->width, record->height);
        if (color.bits && record->storage() && bytes <= record->storageBytes()) {
            color.write(record->storage(), bytes);
            changed = true;
        }
        if (changed) markSpriteDirty(state, id, 0);
        return record;
    }
    const Word bytes = pixelBytes(width, height);
    auto* pixels = allocateSpritePixels(bytes);
    if (!pixels) return nullptr;
    // The stock allocator leaves unspecified channels uninitialized.
    std::fill_n(reinterpret_cast<Word*>(pixels), bytes / sizeof(Word), color.value);
    return insertBitmapStorage(state, id, 0, 0, {-2000, 0, static_cast<Int>(width) - 2000, static_cast<Int>(height)},
                               0x4021, pixels, bytes);
}

bool cropSprite(SpriteLeaseState& state, Word id, SpritePosition origin, Word width, Word height) { // 0x10005565
    auto* record = firstSpriteById(state, id);
    if (!record) return false;
    if (origin.x || origin.y || record->width != width || record->height != height) {
        const auto edge = [&](Int start, Word length) {
            return truncateCoordinate(static_cast<Int>(length - 1) * record->scalePercent * 0.01 + addPixels(start, 1));
        };
        invalidateSpriteRect(state, {record->left, record->top, edge(record->left, record->width),
                                    edge(record->top, record->height)});
        resizeSprite(state, *record, origin, width, height);
    }
    return true;
}

SpriteLeaseRecord* copySpriteRegion(SpriteLeaseState& state, Word destination, Word source,
                                  SpritePosition origin, Word width, Word height) { // 0x1000C410
    if (!destination) return nullptr;
    auto* record = firstSpriteById(state, destination);
    if (source == destination && record) {
        resizeSprite(state, *record, origin, width, height);
        return record;
    }
    bool haveSource = false;
    {
        BackingLease lease(state.dispatch, source, 3);
        const auto& pixels = lease.pixels();
        haveSource = pixels.pixels != nullptr;
        if (haveSource && !(width || height || origin.x || origin.y)) {
            width = pixels.width;
            height = pixels.height;
        }
    }
    if (!haveSource) return setSpriteColor(state, destination, width, height, 0, 0, 0, 0);
    record = firstSpriteById(state, destination);
    if (!record) record = setSpriteColor(state, destination, width, height, 0, 0, 0, 0);
    if (!record) return nullptr;
    invalidateSpriteRect(state, bounds(*record));
    resizeSprite(state, *record, {}, width, height);
    struct {
        play50::Packet header;
        Word destination, source, x, y, width, height;
        SpritePosition sourceOrigin;
        Word sourceWidth, sourceHeight, flags, operation, reserved;
    } packet{{0x40, 0x896e, 13}, destination, source, 0, 0, width, height, origin,
             width, height, 0x101111, 2, 0};
    state.dispatch->vtable->send(state.dispatch, &packet.header);
    markSpriteDirty(state, destination, 0);
    return record;
}

Word describeSprites(const SpriteLeaseState& state, Int id, SpriteDescription* output,
                     Int capacityDwords, Word selectorThreshold) { // 0x1000C840
    const Int capacity = static_cast<Int>(static_cast<Word>(capacityDwords) * 4) /
                         static_cast<Int>(sizeof(SpriteDescription));
    Word count = 0;
    for (auto* record = state.first; record; record = recordOf(record->next)) {
        if (!(((id == 0 || record->id == static_cast<Word>(id)) && record->selector >= selectorThreshold) ||
              (id < 0 && record->selector == selectorThreshold))) continue;
        if (output && capacity > 0 && count < static_cast<Word>(capacity)) {
            const auto alpha = record->format & 0xc000;
            output[count] = {record->id, record->selector, record->left, record->top, record->depth,
                static_cast<Int>(static_cast<Word>(record->right) - static_cast<Word>(record->left)),
                static_cast<Int>(static_cast<Word>(record->bottom) - static_cast<Word>(record->top)),
                truncateCoordinate(record->scalePercent), record->width, record->height,
                ((record->format & 0x7f) == 0x25 ? 1u : 0u) | (alpha == 0 ? 0x10u : alpha == 0x8000 ? 0x20u : 0u) |
                (static_cast<Int>(record->leaseCount) > 0 ? 0x100u : 0u)};
        }
        ++count;
    }
    return count;
}

namespace {

constexpr Word spriteFileMagic = 0x54525053; // SPRT
constexpr Word maxFileOffset = (std::numeric_limits<Int>::max)();

Word spriteFileTransfer(play50::Dispatch& host, Word command, Word name, Word offset,
                        const void* buffer, Word bytes) { // 0x1000B260 / 0x1000B2F0
    // FileTool takes offset before buffer, unlike SpriteEng's stock send.
    struct {
        play50::Packet header;
        Word name, offset;
        const void* data;
        Word count;
    } packet{{0x1c, command, 4}, name, offset, buffer, bytes};
    return host.vtable->send(&host, &packet.header);
}

} // namespace

Word readSpriteFile(SpriteLeaseState& state, Word name, Word offset, Word replacementId) { // 0x1000B2A0
    if (!state.dispatch) return 0;
    auto& host = *state.dispatch;
    struct {
        play50::Packet header;
        Word name;
    } sizePacket{{0x10, 0x91c1, 1}, name};
    const Word size = host.vtable->send(&host, &sizePacket.header);
    Word fields[9];
    if (size > maxFileOffset || offset > size || size - offset < sizeof fields) return 0;
    for (Word i = 0; i < 9; ++i) {
        if (spriteFileTransfer(host, 0x91ca, name, offset, fields + i, 4) != 4 ||
            (i == 0 && fields[0] != spriteFileMagic)) return 0;
        offset += 4;
    }
    const Word bytes = size - offset;
    const Word width = fields[7], height = fields[8];
    const Word kind = fields[3] & 0x7f;
    if (width > maxFileOffset || height > maxFileOffset || (kind == 0x21 && pixelBytes(width, height) > bytes))
        return 0;
    auto* pixels = allocateSpritePixels(bytes);
    if (!pixels) return 0;
    if (spriteFileTransfer(host, 0x91ca, name, offset, pixels, bytes) != bytes ||
        (kind == 0x25 && !validSpritePackedStorage(pixels, bytes, width, height))) {
        BitmapFreePacket release;
        release.pixels = pixels;
        freeBitmap(release);
        return 0;
    }
    const Word id = replacementId && replacementId <= 0xffff ? replacementId : fields[1];
    const BitmapDamage rect{static_cast<Int>(fields[5]), static_cast<Int>(fields[6]),
                            static_cast<Int>(fields[5] + width), static_cast<Int>(fields[6] + height)};
    return insertBitmapStorage(state, id, fields[2], static_cast<std::uint16_t>(fields[4]),
                               rect, fields[3], pixels, bytes) ? id : 0;
}

bool writeSpriteFile(SpriteLeaseState& state, Word name, Word id, Word offset, Word* nextOffset) { // 0x1000AF60
    const auto* record = firstSpriteById(state, id);
    if (!record || !state.dispatch) return false;
    auto& host = *state.dispatch;
    const Word fields[]{spriteFileMagic, id, record->selector, record->format, record->depth,
        static_cast<Word>(record->left), static_cast<Word>(record->top), record->width, record->height};
    const Word bytes = record->streamBytes ? record->streamBytes : pixelBytes(record->width, record->height);
    if (offset > maxFileOffset - sizeof fields || bytes > maxFileOffset - sizeof fields - offset) return false;
    const Byte* pixels = record->pixels;
    const Word available = record->id == 0 && pixels && pixels == state.backingPixels
        ? pixelBytes(state.backingWidth, state.backingHeight) : record->storageBytes();
    std::unique_ptr<Byte[]> padded;
    if (bytes > available) {
        padded.reset(new (std::nothrow) Byte[bytes]);
        if (!padded) return false;
        if (available) std::memcpy(padded.get(), pixels, available);
        std::memset(padded.get() + available, 0, bytes - available);
        pixels = padded.get();
    }
    for (const auto& value : fields) {
        spriteFileTransfer(host, 0x91c9, name, offset, &value, 4);
        offset += 4;
    }
    spriteFileTransfer(host, 0x91c9, name, offset, pixels, bytes);
    if (nextOffset) *nextOffset = offset + bytes;
    return true;
}

} // namespace nr2003::paintkit::spriteeng
