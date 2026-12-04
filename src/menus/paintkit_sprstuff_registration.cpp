#include "paintkit_sprstuff_registration.h"

namespace nr2003::paintkit::sprstuff {
namespace {

constexpr play50::Word commands[]{
    0x894f, 0x8950, 0x8951, 0x8952, 0x8953, 0x896c, 0x896d, 0x896e, 0x896f, 0x8970,
    0x8971, 0x8972, 0x8973, 0x88e5, 0x8962, 0x8974, 0x8975, 0x8976, 0x8977, 0x8978,
    0x8979,
};

} // namespace

const char* __thiscall SpriteStuffSubscriber::name() { // 0x1001edc0
    return "SpriteStuff";
}

bool __thiscall SpriteStuffSubscriber::initialize(play50::Dispatch* host) { // 0x1001ee30
    dispatch_ = host;
    for (const auto id : commands) {
        // Read the saved dispatch again after each callback.
        auto* current = dispatch_;
        current->vtable->subscribe(current, this, id, 0);
    }
    return true;
}

void __thiscall SpriteStuffSubscriber::uninitialize() { // 0x1001ef90
    for (const auto id : commands) {
        auto* current = dispatch_;
        current->vtable->unsubscribe(current, this, id, 0);
    }
}

bool initializeSubscriber(SpriteStuffSubscriber* receiver, play50::Dispatch* host) { // 0x10023570
    return receiver && receiver->initialize(host);
}

void deinitializeSubscriber(SpriteStuffSubscriber* receiver) { // 0x10023590
    if (receiver) {
        receiver->uninitialize();
    }
}

const char* subscriberName(SpriteStuffSubscriber* receiver) { // 0x100235a0
    return receiver ? receiver->name() : "SpriteEx DLL load failed";
}

} // namespace nr2003::paintkit::sprstuff
