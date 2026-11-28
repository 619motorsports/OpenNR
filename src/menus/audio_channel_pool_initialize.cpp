#include "audio_list_lifetime.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __fastcall initialize_audio_channel_queue_004f00e0(AudioChannelNodeQueue* storage) {
    initialize_audio_node_queue(*storage);
}

void __cdecl initialize_audio_channel_lists_004ee4f0() {
    initialize_audio_channel_lists<core::register_exit_006c4f40, finalize_audio_channel_nodes_004f00a0,
        finalize_audio_channel_queue_004f00d0>(audio_channels_00a68880, audio_channel_node_pool_00fa2960,
        audio_channel_nodes_once_00fa2959, audio_channel_queue_pool_00fa2c80, audio_channel_queue_once_00fa2c70);
}

}
