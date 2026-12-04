#pragma once
#include "background_state_release.h"
namespace nr2003::core {
struct BackgroundStateAcquireView {
    BackgroundStateServicePrefix* __thiscall initialize_0059b690();
    void __thiscall set_snapshot_0059bd50(void*);
};
BackgroundStateServicePrefix* __cdecl acquire_background_state_service_0059b7a0();
}

namespace nr2003::server {
core::BackgroundStateServicePrefix* __cdecl acquire_background_state_service_0059b2b0();
}
