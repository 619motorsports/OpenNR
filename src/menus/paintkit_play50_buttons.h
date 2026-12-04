#pragma once

#include "paintkit_play50_dispatch.h"

namespace nr2003::paintkit::play50 {

// Requires a dispatch with writable BUTN borrows and synchronous view/event delivery.
Subscriber* createButtonManagerSubscriber();

} // namespace nr2003::paintkit::play50
