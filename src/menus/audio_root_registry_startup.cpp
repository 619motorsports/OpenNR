#include "audio_root_registry.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

// NR2003.exe 004F00B0 contains only RET (one byte).
void __cdecl finalize_audio_root_nodes_004f00b0() {}

std::int32_t __cdecl register_audio_root_lists_exit_004ee450() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_root_lists_004ee460);
}

std::int32_t __cdecl start_audio_root_lists_004ee3a0() {
    initialize_audio_root_lists_004ee3b0();
    return register_audio_root_lists_exit_004ee450();
}

}
