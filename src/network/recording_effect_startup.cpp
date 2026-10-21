#include "recording_ambient.h"
#include "recording_effect_queue.h"
#include "core/crt_startup.h"

namespace nr2003::network {
// NR2003.exe 005AE330, ten bytes. The exit service receives the actual empty callback.
void __cdecl start_scene_effect_storage_005ae330() {
    initialize_scene_effect_pool_005ae340();
    register_scene_effect_exit_005ae390();
}
// NR2003.exe 005AE390, twelve bytes. Preserve the native registration result.
std::int32_t __cdecl register_scene_effect_exit_005ae390() {
    return core::register_exit_006c4f40(finalize_scene_effect_storage_005ae3a0);
}
// NR2003.exe 005AE3A0 is the original one-byte RET callback.
void __cdecl finalize_scene_effect_storage_005ae3a0() {}
}
