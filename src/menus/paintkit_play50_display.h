#pragma once

#include "paintkit_play50_dispatch.h"

namespace nr2003::paintkit::play50 {

class PlayViewDisplay {
public:
    std::int32_t receive(Dispatch* host, bool systemCursor, Packet* packet, Word* result);

    // Input's 0x1000B560 passes writable pointers to these coordinates.
    Word& cursorX() noexcept { return x_; }
    Word& cursorY() noexcept { return y_; }
    bool enabled() const noexcept { return enabled_; }
    bool hidden() const noexcept { return suppressed_; }
    Word cursorId() const noexcept { return resourceId_; }
    void updateCursor(Dispatch* host, bool systemCursor);

private:
    Word select(Dispatch*, bool systemCursor, Word resourceId, Word baselineX, Word baselineY);
    void move(Dispatch*, Word deltaX, Word deltaY);
    void resume(Dispatch*, bool systemCursor);
    void suppress(Dispatch*, bool systemCursor);
    void sendPosition(Dispatch*, Word baselineX, Word baselineY) const;

    Word resourceId_ = 0;
    Word baselineX_ = 0;
    Word baselineY_ = 0;
    Word x_ = 0;
    Word y_ = 0;
    bool enabled_ = true;
    bool suppressed_ = false;
};

} // namespace nr2003::paintkit::play50
