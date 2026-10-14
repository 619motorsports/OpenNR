#include "audio_root.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __cdecl finalize_audio_root_pool_004f3330() {}

std::int32_t __cdecl register_audio_root_pool_exit_004f3320() {
    return nr2003::core::register_exit_006c4f40(finalize_audio_root_pool_004f3330);
}

std::int32_t __cdecl start_audio_root_pool_004f32c0() {
    initialize_audio_root_pool_004f32d0();
    return register_audio_root_pool_exit_004f3320();
}

void __cdecl start_audio_root_pool_binding_004f3340() {
    bind_audio_root_pool_004f3350();
}

}
