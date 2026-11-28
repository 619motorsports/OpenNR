#include "audio_registration_state.h"
#include "audio_root_registry.h"
#include "audio_list_lifetime.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

// NR2003.exe 004F00C0 is the complete native one-byte RET.
void __cdecl finalize_audio_registration_nodes_004f00c0() {}

void __cdecl initialize_audio_registration_lists_004ee270() {
    initialize_audio_lists<core::register_exit_006c4f40, finalize_audio_registration_nodes_004f00c0>(
        audio_registration_lists_00a6bfb8, audio_registration_node_pool_00fa5d40, audio_registration_nodes_once_00fa5d30);
}

void __cdecl dispose_audio_registration_lists_004ee320() {
    dispose_audio_lists<AudioRegistrationNodePool, &AudioChannelNode::payload, release_audio_reference_004c0e30>(
        audio_registration_lists_00a6bfb8);
}

std::int32_t __cdecl register_audio_registration_lists_exit_004ee310() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_registration_lists_004ee320);
}

std::int32_t __cdecl start_audio_registration_lists_004ee260() {
    initialize_audio_registration_lists_004ee270();
    return register_audio_registration_lists_exit_004ee310();
}

}
