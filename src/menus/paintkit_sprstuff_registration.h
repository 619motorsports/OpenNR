#pragma once

#include "paintkit_play50_dispatch.h"

namespace nr2003::paintkit::sprstuff {

class SpriteStuffSubscriber : public play50::Subscriber {
public:
    SpriteStuffSubscriber(const SpriteStuffSubscriber&) = delete;
    SpriteStuffSubscriber& operator=(const SpriteStuffSubscriber&) = delete;

    const char* __thiscall name() final;
    bool __thiscall initialize(play50::Dispatch* host) final;
    void __thiscall uninitialize() final;

protected:
    SpriteStuffSubscriber() = default;
    play50::Dispatch* const& dispatch() const noexcept { return dispatch_; }

private:
    play50::Dispatch* dispatch_ = nullptr;
};

// The caller owns the receiver and keeps the dispatch alive from initialize through teardown.
// A nonnull receiver needs a live dispatch and must initialize before teardown.
bool initializeSubscriber(SpriteStuffSubscriber* receiver, play50::Dispatch* host);
void deinitializeSubscriber(SpriteStuffSubscriber* receiver);
const char* subscriberName(SpriteStuffSubscriber* receiver);

} // namespace nr2003::paintkit::sprstuff
