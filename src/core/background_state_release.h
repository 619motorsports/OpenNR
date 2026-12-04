#pragma once

namespace nr2003::core {
struct BackgroundStateServicePrefix;
extern BackgroundStateServicePrefix* background_state_service_00daceb0[];
struct BackgroundStateReleaseView { void __thiscall release_contents_0059b6d0(); };
void __cdecl memory_free_005cfccc(void*);
void __cdecl release_background_state_service_0059b7e0();
}

namespace nr2003::server {
struct BackgroundStateReleaseView { void __thiscall release_contents_0059b1e0(); };
void __cdecl second_service_pool_exit_0059cfc0();
}
