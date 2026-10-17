#include "background_state_release.h"

static_assert(sizeof(void*) == 4);

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// Main 0059B7E0..0059B806. Clear the actual slot only after both native calls.
void __cdecl release_background_state_service_0059b7e0() {
    auto* captured = *static_cast<BackgroundStateServicePrefix* volatile*>(background_state_service_00daceb0);
    if (captured != nullptr) {
        reinterpret_cast<BackgroundStateReleaseView*>(captured)->release_contents_0059b6d0();
        memory_free_005cfccc(captured);
        *static_cast<BackgroundStateServicePrefix* volatile*>(background_state_service_00daceb0) = nullptr;
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
