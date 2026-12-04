#include "worker_join.h"

#include <cstddef>

static_assert(sizeof(void*) == 4 && sizeof(DWORD) == 4);
static_assert(offsetof(nr2003::menus::WorkerHandleView, thread) == 0x14);

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
// Main 006592D0..006592DC. Preserve the actual imported wait boundary.
DWORD __thiscall WorkerHandleView::join_006592d0() {
    const HANDLE handle = thread;
    return ::WaitForSingleObject(handle, INFINITE);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
