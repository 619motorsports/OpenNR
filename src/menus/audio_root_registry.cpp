#include "audio_root_registry.h"

namespace nr2003::menus {

void __cdecl register_audio_root_004eeac0(AudioRoot* const* input, std::uint32_t index) {
    const std::uint32_t offset = index << 4;
    auto* list = reinterpret_cast<volatile AudioRootList*>(
        reinterpret_cast<std::uint8_t*>(audio_root_lists_00a6bf88) + offset);
    auto* pool = list->pool;
    auto* tail = list->previous;
    auto* node = allocate_audio_root_node_004effa0(&pool->head, nullptr, 12, 1, audio_root_node_label_00740780);
    if (node) {
        auto* state = static_cast<volatile AudioRootNode*>(node);
        state->next = nullptr;
        state->previous = nullptr;
        initialize_audio_root_reference_004f0060(&node->root, nullptr, input);
        auto* next = static_cast<volatile AudioRootNode*>(tail)->next;
        state->previous = tail;
        state->next = next;
        static_cast<volatile AudioRootNode*>(tail)->next = node;
        static_cast<volatile AudioRootNode*>(next)->previous = node;
        list->count = list->count + 1;
    }
}

void __cdecl dispose_audio_root_lists_004ee460() {
    for (std::uint32_t index = 3; index != 0; --index) {
        auto* list = static_cast<volatile AudioRootList*>(audio_root_lists_00a6bf88 + index - 1);
        auto* sentinel = reinterpret_cast<AudioRootNode*>(audio_root_lists_00a6bf88 + index - 1);
        auto* current = list->previous;
        while (current != sentinel) {
            auto* previous = current;
            if (list->count) {
                auto* node = static_cast<volatile AudioRootNode*>(current);
                previous = node->previous;
                auto* next = node->next;
                static_cast<volatile AudioRootNode*>(next)->previous = previous;
                auto* reloaded_previous = node->previous;
                auto* reloaded_next = node->next;
                static_cast<volatile AudioRootNode*>(reloaded_previous)->next = reloaded_next;
                node->previous = nullptr;
                node->next = nullptr;
                auto* root = node->root;
                if (root) release_audio_reference_004c0e30(root);
                auto* pool = list->pool;
                auto* head = static_cast<volatile AudioRootNodePool*>(pool)->head;
                node->next = head;
                static_cast<volatile AudioRootNodePool*>(pool)->head = current;
                list->count = list->count - 1;
            }
            current = previous;
        }
    }
}

}
