#include "../platform/msvc_alias.h"
#include "../runtime/rts.h"
#include "../physics/rts_custom_memory.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
NR_ASSERT_LAYOUT_32((sizeof(RtsTaskPredicate) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(RtsActionRequest) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(nr::physics::RtsMemoryPredicate) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(nr::physics::RtsMemoryDispatch) == 4), "");

// rts.dll 0x10014690, 16 bytes. The casts retain the native pointer bits.
RtsTaskPredicate __cdecl replaceInServerFct(RtsTaskPredicate function) {
    const auto next = static_cast<RtsTaskPredicate volatile&>(function);
    auto& slot = static_cast<nr::physics::RtsMemoryPredicate volatile&>(nr::physics::rts_memory_unavailable_1002bb94);
    const auto previous = slot;
    slot = reinterpret_cast<nr::physics::RtsMemoryPredicate>(next);
    return reinterpret_cast<RtsTaskPredicate>(previous);
}

// rts.dll 0x100146A0, 16 bytes.
RtsTaskPredicate __cdecl replaceInBackgroundFct(RtsTaskPredicate function) {
    const auto next = static_cast<RtsTaskPredicate volatile&>(function);
    auto& slot = static_cast<nr::physics::RtsMemoryPredicate volatile&>(nr::physics::rts_memory_dispatch_enabled_1002bb98);
    const auto previous = slot;
    slot = reinterpret_cast<nr::physics::RtsMemoryPredicate>(next);
    return reinterpret_cast<RtsTaskPredicate>(previous);
}

// rts.dll 0x100146B0, 16 bytes.
RtsTaskPredicate __cdecl replaceInForegroundFct(RtsTaskPredicate function) {
    const auto next = static_cast<RtsTaskPredicate volatile&>(function);
    auto& slot = static_cast<nr::physics::RtsMemoryPredicate volatile&>(nr::physics::rts_memory_direct_enabled_1002bb9c);
    const auto previous = slot;
    slot = reinterpret_cast<nr::physics::RtsMemoryPredicate>(next);
    return reinterpret_cast<RtsTaskPredicate>(previous);
}

// rts.dll 0x100146C0, 16 bytes.
RtsActionRequest __cdecl replaceBgRequestFGActionFct(RtsActionRequest function) {
    const auto next = static_cast<RtsActionRequest volatile&>(function);
    auto& slot = static_cast<nr::physics::RtsMemoryDispatch volatile&>(nr::physics::rts_memory_dispatch_1002bba0);
    const auto previous = slot;
    slot = reinterpret_cast<nr::physics::RtsMemoryDispatch>(next);
    return reinterpret_cast<RtsActionRequest>(previous);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
