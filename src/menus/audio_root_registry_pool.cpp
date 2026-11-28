#include "audio_root_registry.h"
#include "audio_list_lifetime.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

AudioRootNode* __fastcall allocate_audio_root_node_004effa0(AudioRootNode** head, void*,
    std::uint32_t, std::uint32_t, const char*) {
    auto* result = *static_cast<AudioRootNode* volatile*>(head);
    if (result) *static_cast<AudioRootNode* volatile*>(head) = static_cast<volatile AudioRootNode*>(result)->next;
    return result;
}

void __cdecl initialize_audio_root_lists_004ee3b0() {
    initialize_audio_lists<core::register_exit_006c4f40, finalize_audio_root_nodes_004f00b0>(
        audio_root_lists_00a6bf88, audio_root_node_pool_00fa5cc0, audio_root_nodes_once_00fa5cac);
}

}
