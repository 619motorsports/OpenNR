#include "paintkit_play50_display.h"

namespace nr2003::paintkit::play50 {
namespace {

bool cursorAccepted = true; // 0x100291B0 is a DLL-wide byte initialized to 1.

template <typename... Args>
Word send(Dispatch* host, Word id, Args... args) {
    constexpr Word count = sizeof...(Args);
    if constexpr (count == 0) {
        Packet packet{sizeof(Packet), id, 0};
        return host->vtable->send(host, &packet);
    } else {
        struct {
            Packet packet;
            Word arguments[count];
        } call{{sizeof(Packet) + count * sizeof(Word), id, count}, {static_cast<Word>(args)...}};
        return host->vtable->send(host, &call.packet);
    }
}

void writeOptional(Word address, Word value) {
    if (address != 0) *reinterpret_cast<Word*>(address) = value;
}

} // namespace

std::int32_t PlayViewDisplay::receive(Dispatch* host, bool systemCursor, Packet* packet, Word* result) {
    const auto* args = reinterpret_cast<const Word*>(packet + 1);
    switch (packet->id) {
    case 0x88be: // 0x1000DE0D
        *result = select(host, systemCursor, args[0], args[1], args[2]);
        return 1;
    case 0x88bf: // 0x1000DE43
        *result = resourceId_;
        return 1;
    case 0x88c0: // 0x1000E6B0
        if (!enabled_) {
            enabled_ = true;
            resume(host, systemCursor);
            updateCursor(host, systemCursor);
            send(host, 0x9151);
        }
        return 1;
    case 0x88c1: // 0x1000E710
        if (enabled_) {
            suppress(host, systemCursor);
            send(host, 0x9152);
            enabled_ = false;
        }
        return 1;
    case 0x88c2: // 0x1000DE96
        writeOptional(args[0], resourceId_);
        writeOptional(args[1], baselineX_);
        writeOptional(args[2], baselineY_);
        writeOptional(args[3], x_);
        writeOptional(args[4], y_);
        *result = !suppressed_;
        return 1;
    case 0x88cc: // 0x1000E07C
        writeOptional(args[0], x_);
        writeOptional(args[1], y_);
        return 1;
    case 0x8946: // 0x1000E530
        move(host, args[0], args[1]);
        return 1;
    default:
        return 0;
    }
}

Word PlayViewDisplay::select(Dispatch* host, bool systemCursor, Word resourceId, Word baselineX, Word baselineY) {
    // 0x1000E760 publishes the ID before sending but commits the baseline afterward.
    const Word previous = resourceId_;
    resourceId_ = resourceId;
    if (!suppressed_ && (previous != resourceId || baselineX_ != baselineX || baselineY_ != baselineY)) {
        if (previous != 0 && previous != resourceId) send(host, 0x88d1, previous, 1);
        else if (!systemCursor) send(host, 0xc3c5);

        if (resourceId_ != 0) sendPosition(host, baselineX, baselineY);
        else if (!systemCursor) send(host, 0xc3c4);
    }
    baselineX_ = baselineX;
    baselineY_ = baselineY;
    return previous;
}

void PlayViewDisplay::move(Dispatch* host, Word deltaX, Word deltaY) {
    // 0x1000E8D0 does not test the enable flag.
    if (deltaX == 0 && deltaY == 0) return;
    x_ += deltaX;
    y_ += deltaY;
    if (resourceId_ != 0 && !suppressed_) sendPosition(host, baselineX_, baselineY_);
}

void PlayViewDisplay::sendPosition(Dispatch* host, Word baselineX, Word baselineY) const {
    send(host, 0x88d0, resourceId_, 1, x_ - baselineX, y_ - baselineY, 0);
}

void PlayViewDisplay::resume(Dispatch* host, bool systemCursor) {
    // 0x1000E990
    if (!suppressed_) return;
    suppressed_ = false;
    if (resourceId_ != 0) sendPosition(host, baselineX_, baselineY_);
    else if (!systemCursor) send(host, 0xc3c4);
}

void PlayViewDisplay::updateCursor(Dispatch* host, bool systemCursor) {
    // 0x1000EA60
    Word originX = 0;
    Word originY = 0;
    send(host, 0x8944, reinterpret_cast<Word>(&originX), reinterpret_cast<Word>(&originY));
    const bool accepted = send(host, 0x8961, 0xfffffffe, 0, x_ - originX, y_ - originY) != 0;
    if (accepted != cursorAccepted) {
        cursorAccepted = accepted;
        if (accepted) {
            if (!systemCursor) send(host, 0xc3c5);
            resume(host, systemCursor);
        } else {
            suppress(host, systemCursor);
            if (!systemCursor) send(host, 0xc3c4);
        }
    } else if (enabled_ && accepted && !suppressed_ && resourceId_ != 0) {
        sendPosition(host, baselineX_, baselineY_);
    }
}

void PlayViewDisplay::suppress(Dispatch* host, bool systemCursor) {
    // 0x1000EC10
    if (suppressed_) return;
    suppressed_ = true;
    if (resourceId_ == 0) {
        if (!systemCursor) send(host, 0xc3c5);
        return;
    }
    Word originX = 0;
    Word originY = 0;
    send(host, 0x8944, reinterpret_cast<Word>(&originX), reinterpret_cast<Word>(&originY));
    const Word offsetY = send(host, 0xc3bc);
    const Word offsetX = send(host, 0xc3bb);
    send(host, 0x88d0, resourceId_, 1, originX + offsetX, originY + offsetY, 0);
}

} // namespace nr2003::paintkit::play50
