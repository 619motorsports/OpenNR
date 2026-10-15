#include "audio_root_registry.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

AudioRootNode* __fastcall allocate_audio_root_node_004effa0(AudioRootNode** head, void*,
    std::uint32_t, std::uint32_t, const char*) {
    auto* result = *static_cast<AudioRootNode* volatile*>(head);
    if (result) *static_cast<AudioRootNode* volatile*>(head) = static_cast<volatile AudioRootNode*>(result)->next;
    return result;
}

void __cdecl initialize_audio_root_lists_004ee3b0() {
    for (std::uint32_t index = 0; index < 3; ++index) {
        const auto once = *static_cast<volatile std::uint8_t*>(&audio_root_nodes_once_00fa5cac);
        auto* list = static_cast<volatile AudioRootList*>(audio_root_lists_00a6bf88 + index);
        auto* sentinel = reinterpret_cast<AudioRootNode*>(audio_root_lists_00a6bf88 + index);
        list->next = sentinel;
        list->previous = sentinel;
        list->count = 0;
        if (!(once & 1)) {
            *static_cast<volatile std::uint8_t*>(&audio_root_nodes_once_00fa5cac) = once | 1;
            auto* pool = static_cast<volatile AudioRootNodePool*>(&audio_root_node_pool_00fa5cc0);
            pool->begin = audio_root_node_pool_00fa5cc0.nodes;
            pool->bytes = 0x60;
            pool->stride = 12;
            auto* cursor = reinterpret_cast<std::uint8_t*>(audio_root_node_pool_00fa5cc0.nodes);
            auto* end = reinterpret_cast<std::uint8_t*>(&audio_root_node_pool_00fa5cc0.head);
            std::uint32_t stride = 12;
            do {
                *reinterpret_cast<AudioRootNode* volatile*>(cursor) = reinterpret_cast<AudioRootNode*>(cursor + stride);
                stride = pool->stride;
                cursor += stride;
            } while (cursor < end);
            cursor -= stride;
            *reinterpret_cast<AudioRootNode* volatile*>(cursor) = nullptr;
            pool->head = pool->begin;
            nr2003::core::register_exit_006c4f40(finalize_audio_root_nodes_004f00b0);
        }
        list->pool = &audio_root_node_pool_00fa5cc0;
    }
}

}
