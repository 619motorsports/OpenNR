#include "../platform/msvc_alias.h"
#include "paintkit_play50_buttons.h"

#include <cstdint>
#include <cstring>
#include <map>
#include <new>
#include <utility>
#include <vector>

namespace nr2003::paintkit::play50 {
namespace {

constexpr Word buttonResource = 0x4e545542; // BUTN
constexpr Word subscriptions[] = {0x88ff, 0x88c3, 0x88c4, 3, 0x15, 0x16,
                                  0x9150, 0x9151, 0x9152, 0x9153, 0x9154};

struct Point {
    std::int32_t x = 0;
    std::int32_t y = 0;
};

std::int32_t signedWord(Word value) {
    std::int32_t result;
    std::memcpy(&result, &value, sizeof(result));
    return result;
}

std::uint16_t readHalf(const std::byte* at) {
    std::uint16_t value;
    std::memcpy(&value, at, sizeof(value));
    return value;
}

std::int32_t readCoordinate(const std::byte* at) {
    std::int16_t value;
    std::memcpy(&value, at, sizeof(value));
    return value;
}

Point readPoint(const std::byte* at) {
    return {readCoordinate(at), readCoordinate(at + 2)};
}

// 0x10004060: count crossings to the right, including the intersection itself
// and the upper (larger y) endpoint, but not horizontal edges or the lower endpoint.
bool insidePolygon(const Point* vertices, std::size_t count, Point point) {
    bool inside = false;
    for (std::size_t i = 0, j = count - 1; i < count; j = i++) {
        Point lower = vertices[j];
        Point upper = vertices[i];
        if (lower.y > upper.y) {
            lower = vertices[i];
            upper = vertices[j];
        }
        if (point.y <= lower.y || point.y > upper.y) continue;
        const auto height = upper.y - lower.y;
        const auto intersection = std::int64_t(lower.x) * height +
                                  std::int64_t(upper.x - lower.x) * (point.y - lower.y);
        if (intersection >= std::int64_t(point.x) * height) inside = !inside;
    }
    return inside;
}

struct Button {
    Word id = 0;
    std::uint16_t kind = 0;
    bool enabled = false;
    Point rectangle[4]{};
    Point center{};
    Point radius{};
    Word radiusX2 = 0;
    Word radiusY2 = 0;
    std::vector<Point> polygon;
    std::vector<std::uint16_t> views;

    bool includesView(Word view) const {
        for (const auto candidate : views) {
            if (candidate == view) return true;
        }
        return false;
    }

    bool hits(Point point, Word view) const {
        if (!enabled) return false;
        switch (kind) {
        case 0: return insidePolygon(rectangle, 4, point);
        case 1: {
            // 0x100042a0: x86 imul/add truncate and the final comparisons are signed.
            const Word dx = Word(point.x) - Word(center.x);
            const Word dy = Word(point.y) - Word(center.y);
            const auto absX = signedWord(dx) < 0 ? 0u - dx : dx;
            const auto absY = signedWord(dy) < 0 ? 0u - dy : dy;
            return signedWord(absX) <= radius.x && signedWord(absY) <= radius.y &&
                   signedWord(radiusY2 * dx * dx + radiusX2 * dy * dy) <=
                       signedWord(radiusX2 * radiusY2);
        }
        case 3: return insidePolygon(polygon.data(), polygon.size(), point);
        case 4: return view != 0 && includesView(view);
        default: return false;
        }
    }
};

class ButtonManager final : public Subscriber {
public:
    const char* __thiscall name() override { return "Button Manager"; }

    bool __thiscall initialize(Dispatch* dispatch) override { // 0x10003930
        dispatch_ = dispatch;
        for (const auto id : subscriptions) dispatch_->vtable->subscribe(dispatch_, this, id, 0);
        return true;
    }

    void __thiscall uninitialize() override { // 0x100039f0
        for (const auto id : subscriptions) dispatch_->vtable->unsubscribe(dispatch_, this, id, 0);
    }

    std::int32_t __thiscall receive(Packet* packet, Word* result) override { // 0x10003510
        const auto* args = reinterpret_cast<const Word*>(packet + 1);
        switch (packet->id) {
        case 0x15:
            if (args[1] == buttonResource) {
                const auto* data = dispatch_->vtable->borrow(dispatch_, args[0], buttonResource);
                *result = data && load(args[0], data);
            }
            return 0;
        case 0x16:
            if (args[1] == buttonResource) {
                hovered_ = 0;
                for (auto it = buttons_.begin(); it != buttons_.end(); ++it) {
                    if (it->second.id != args[0]) continue;
                    buttons_.erase(it);
                    break;
                }
            }
            return 0;
        case 0x88c3:
        case 0x88c4:
            for (auto& entry : buttons_) {
                if (entry.second.id == args[0]) entry.second.enabled = packet->id == 0x88c3;
            }
            move(cursorX_, cursorY_);
            break;
        case 0x88ff:
            *result = hit(args[0], args[1]);
            break;
        case 0x9150:
            move(args[0], args[1]);
            break;
        case 0x9151:
            hovered_ = 0;
            tracking_ = true;
            move(cursorX_, cursorY_);
            break;
        case 3:
            move(cursorX_, cursorY_);
            break;
        case 0x9152: {
            const auto previous = hovered_;
            hovered_ = 0;
            tracking_ = false;
            if (previous) send(0xf, previous);
            break;
        }
        case 0x9153:
            *result = 0;
            if (args[0]) {
                // Native returns the first enabled kind-4 nonmember, or the last
                // enumerated record if none breaks the loop (even if disabled).
                for (const auto& entry : buttons_) {
                    const auto& button = entry.second;
                    *result = button.id;
                    if (button.enabled && button.kind == 4 && !button.includesView(args[0])) break;
                }
            }
            break;
        case 0x9154:
            for (auto it = buttons_.begin(); it != buttons_.end(); ++it) {
                if (it->second.id != args[0]) continue;
                auto node = buttons_.extract(it);
                node.key() = args[1] & 0xffff;
                buttons_.insert(std::move(node));
                break;
            }
            break;
        default:
            break;
        }
        return 1;
    }

private:
    // 0x10003c50 consumes packed little-endian BUTN data from the resource provider.
    bool load(Word id, const std::byte* data) {
        const auto typeFlags = readHalf(data);
        const std::uint16_t kind = typeFlags & 0x0fff;
        // Dispatch's generic borrow is const-qualified, but stock BUTN storage
        // is copy-on-write and the decoder strips flags from the shared bytes.
        std::memcpy(const_cast<std::byte*>(data), &kind, sizeof(kind));

        Button button;
        button.id = id;
        button.enabled = (typeFlags & 0x8000) != 0;
        button.kind = kind;
        switch (kind) {
        case 0: {
            const auto first = readPoint(data + 0x10);
            const auto last = readPoint(data + 0x14);
            button.rectangle[0] = first;
            button.rectangle[1] = {last.x, first.y};
            button.rectangle[2] = last;
            button.rectangle[3] = {first.x, last.y};
            break;
        }
        case 1: {
            const auto first = readPoint(data + 0x10);
            const auto last = readPoint(data + 0x14);
            button.center = {(first.x + last.x) / 2, (first.y + last.y) / 2};
            const auto halfWidth = (last.x - first.x) / 2;
            const auto halfHeight = (last.y - first.y) / 2;
            button.radius = {halfWidth < 0 ? -halfWidth : halfWidth,
                             halfHeight < 0 ? -halfHeight : halfHeight};
            button.radiusX2 = Word(button.radius.x) * Word(button.radius.x);
            button.radiusY2 = Word(button.radius.y) * Word(button.radius.y);
            break;
        }
        case 3: {
            const auto count = readHalf(data + 0xe);
            if (count < 3) return false;
            button.polygon.reserve(count);
            for (unsigned i = 0; i < count; ++i) button.polygon.push_back(readPoint(data + 0x10 + 4 * i));
            break;
        }
        case 4: {
            const auto count = readHalf(data + 0xe);
            if (!count) return false;
            button.views.reserve(count);
            for (unsigned i = 0; i < count; ++i) button.views.push_back(readHalf(data + 0x10 + 2 * i));
            break;
        }
        default:
            break;
        }
        // The native tree is a multimap and appends after equal priorities.
        buttons_.emplace(readHalf(data + 2), std::move(button));
        return true;
    }

    template<class... Args>
    Word send(Word id, Args... args) {
        struct Message {
            Packet header;
            Word arguments[sizeof...(Args)];
        } message{{sizeof(Message), id, sizeof...(Args)}, {args...}};
        NR_ASSERT_LAYOUT_32((sizeof(Message) == 0xc + 4 * sizeof...(Args)), "");
        return dispatch_->vtable->send(dispatch_, &message.header);
    }

    Word hit(Word x, Word y) {
        const auto view = send(0x8945, x, y);
        const Point point{signedWord(x), signedWord(y)};
        for (const auto& entry : buttons_) {
            if (entry.second.hits(point, view)) return entry.second.id;
        }
        return 0;
    }

    void move(Word x, Word y) { // 0x10004470
        if (tracking_) {
            const auto next = hit(x, y);
            if (next != hovered_) {
                const auto previous = hovered_;
                hovered_ = next;
                if (previous) send(0xf, previous);
                if (next) send(0xe, next);
                send(0x10, next, x, y);
            } else if (x != cursorX_ || y != cursorY_) {
                send(0x10, next, x, y);
            }
        }
        cursorX_ = x;
        cursorY_ = y;
    }

    Dispatch* dispatch_ = nullptr;
    std::multimap<Word, Button> buttons_;
    Word hovered_ = 0;
    Word cursorX_ = 0;
    Word cursorY_ = 0;
    bool tracking_ = true;
};

} // namespace

Subscriber* createButtonManagerSubscriber() {
    return new (std::nothrow) ButtonManager;
}

} // namespace nr2003::paintkit::play50
