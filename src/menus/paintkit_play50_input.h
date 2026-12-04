#pragma once

#include "paintkit_play50_dispatch.h"

namespace nr2003::paintkit::play50 {

// Bind the live PlayView and display state. Do not supply cached copies.
class PlayViewInputServices {
public:
    virtual ~PlayViewInputServices() = default;
    virtual Dispatch& inputDispatch() = 0;          // PlayView +0x204
    virtual bool displayEnabled() const = 0;        // +0x154
    virtual bool pumpEnabled() const = 0;           // +0x160
    virtual bool inputSuppressedUntilFrame() const = 0; // +0x15c
    virtual bool cursorHidden() const = 0;          // +0x158
    virtual Word cursorResourceId() const = 0;      // +0x164
    virtual Word& cursorX() = 0;                    // +0x170
    virtual Word& cursorY() = 0;                    // +0x174
    virtual void updateCursor() = 0;                // 0x1000ea60
};

// Keep services and its cursor storage alive until the loader deletes the child.
Subscriber* createInputSubscriber(PlayViewInputServices& services);

} // namespace nr2003::paintkit::play50
