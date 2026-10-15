#include "audio_channel_lifetime.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

// NR2003.exe 004F00A0 and 004F00D0 each contain only one RET byte.
void __cdecl finalize_audio_channel_nodes_004f00a0() {}
void __cdecl finalize_audio_channel_queue_004f00d0() {}

std::int32_t __cdecl register_audio_channel_lists_exit_004ee5f0() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_channel_lists_004ee600);
}

std::int32_t __cdecl start_audio_channel_lists_004ee4e0() {
    initialize_audio_channel_lists_004ee4f0();
    return register_audio_channel_lists_exit_004ee5f0();
}

}
