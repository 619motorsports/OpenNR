#include "../platform/msvc_alias.h"
#include "worker_stop_event.h"

#include <cstddef>

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(BOOL) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(nr2003::menus::EventHandleView, event) == 0x0c), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
// Main 006562D0..006562DA. Preserve the actual imported event boundary.
BOOL __thiscall EventHandleView::signal_stop_006562d0() {
    const HANDLE handle = event;
    return ::SetEvent(handle);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
