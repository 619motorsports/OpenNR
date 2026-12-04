#pragma once

#include "paintkit_play50_dispatch.h"

namespace nr2003::paintkit::play50 {

class DispatchOwner;
Subscriber* createAnimationSubscriber(DispatchOwner& catalog);

} // namespace nr2003::paintkit::play50
