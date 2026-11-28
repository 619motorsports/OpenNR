#include "audio_backend_three.h"

namespace nr2003::menus {

void __fastcall commit_backend_three_listener_004f46f0(AudioBackend*) {
    auto* listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_three_listener_00acc9e0);
    if (listener) listener->CommitDeferredSettings();
}

void __fastcall update_backend_three_listener_004f4570(AudioBackend*, void*, void* handle) {
    update_backend_listener(handle, backend_three_listener_00acc9e0, backend_three_primary_00acc9dc,
        listener_mode_00748430, listener_snapshot_00f9ddbc, audio_volume_00748504, backend_three_volume_applied_0074850c);
}

}
