#include "audio_backend_one.h"

namespace nr2003::menus {

void __fastcall commit_backend_one_listener_004f4f70(AudioBackend*) {
    auto* listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_one_listener_00acca10);
    if (listener) listener->CommitDeferredSettings();
}

void __fastcall update_backend_one_listener_004f4df0(AudioBackend*, void*, void* handle) {
    update_backend_listener(handle, backend_one_listener_00acca10, backend_one_primary_00acca0c,
        listener_mode_00748430, listener_snapshot_00f9ddbc, audio_volume_00748504, backend_one_volume_applied_00748510);
}

}
