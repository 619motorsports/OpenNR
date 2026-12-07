#include "../platform/msvc_alias.h"
#include "paintkit_play50_input.h"

#include <new>

namespace nr2003::paintkit::play50 {
namespace {

constexpr Word firstInput = 0xc41b;
constexpr Word lastInput = 0xc422;
constexpr Word viewportOrigin = 0x8944;
constexpr Word viewAtPoint = 0x8945;
constexpr Word buttonAtPoint = 0x88ff;
constexpr Word cursorMoved = 0x9150;
constexpr Word present = 0x891c;
constexpr Word afterInput = 0x9d09;

struct TwoWordPacket {
    Packet header;
    Word first;
    Word second;
};
NR_ASSERT_LAYOUT_32((sizeof(TwoWordPacket) == 0x14), "");

Word send(PlayViewInputServices& services, Word id, Word first, Word second) {
    TwoWordPacket packet{{sizeof(TwoWordPacket), id, 2}, first, second};
    auto& host = services.inputDispatch();
    return host.vtable->send(&host, &packet.header);
}

void send(PlayViewInputServices& services, Word id) {
    Packet packet{sizeof(Packet), id, 0};
    auto& host = services.inputDispatch();
    host.vtable->send(&host, &packet);
}

void readOrigin(PlayViewInputServices& services, Word& x, Word& y) {
    send(services, viewportOrigin, reinterpret_cast<Word>(&x), reinterpret_cast<Word>(&y));
}

// 0x1000b0a0, 0x1000b300, 0x1000b1d0, 0x1000b430
void sendButton(PlayViewInputServices& services, Word id, Word x, Word y) {
    if (!services.displayEnabled() || !services.pumpEnabled() || services.inputSuppressedUntilFrame()) return;

    Word originX = 0;
    Word originY = 0;
    readOrigin(services, originX, originY);
    x += originX;
    y += originY;
    const Word view = send(services, viewAtPoint, x, y);
    const Word button = send(services, buttonAtPoint, x, y);
    send(services, id, button, view);
}

// 0x1000b560
void moveCursor(PlayViewInputServices& services, Word dx, Word dy) {
    Word& x = services.cursorX();
    Word& y = services.cursorY();
    const Word oldY = y;
    const Word oldX = x;
    readOrigin(services, x, y);
    x += dx;
    y += dy;

    if (services.displayEnabled() && services.pumpEnabled()) {
        send(services, cursorMoved, x, y);
        if (services.cursorResourceId() && (x != oldX || y != oldY) && !services.cursorHidden()) {
            services.updateCursor();
            send(services, present);
        }
    }
    send(services, afterInput);
}

// 0x1000b700, 0x1000b6a0, 0x1000b760
void sendKey(PlayViewInputServices& services, Word id, Word key, Word data) {
    if (services.pumpEnabled() && !services.inputSuppressedUntilFrame()) send(services, id, key, data);
}

// 0x100245c8
class InputSubscriber final : public Subscriber {
public:
    explicit InputSubscriber(PlayViewInputServices& services) : services_(services) {}

    const char* __thiscall name() override { return "InputSubscriber"; } // 0x1000b060

    bool __thiscall initialize(Dispatch* host) override { // 0x1000b020
        registrationHost_ = host;
        host->vtable->subscribe(host, this, firstInput, lastInput);
        return true;
    }

    void __thiscall uninitialize() override { // 0x1000b040
        auto* host = registrationHost_;
        host->vtable->unsubscribe(host, this, firstInput, lastInput);
    }

    std::int32_t __thiscall receive(Packet* packet, Word*) override { // 0x10005a20
        const Word id = packet->id;
        if (id < firstInput || id > lastInput) return 0;

        const auto* args = reinterpret_cast<const Word*>(packet + 1);
        const Word first = args[0];
        const Word second = args[1];
        if (id < 0xc41f) {
            sendButton(services_, id - firstInput + 0x0a, first, second);
        } else if (id == 0xc41f) {
            moveCursor(services_, first, second);
        } else {
            constexpr Word forwardedIds[] = {6, 5, 7}; // 0xc420..0xc422
            sendKey(services_, forwardedIds[id - 0xc420], first, second);
        }
        return 0;
    }

private:
    PlayViewInputServices& services_;
    Dispatch* registrationHost_ = nullptr;
};

} // namespace

Subscriber* createInputSubscriber(PlayViewInputServices& services) {
    return new (std::nothrow) InputSubscriber(services);
}

} // namespace nr2003::paintkit::play50
