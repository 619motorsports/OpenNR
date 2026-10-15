#include "audio_registration_state.h"
#include "audio_root_registry.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

// NR2003.exe 004F00C0 is the complete native one-byte RET.
void __cdecl finalize_audio_registration_nodes_004f00c0() {}

void __cdecl initialize_audio_registration_lists_004ee270() {
    for (std::uint32_t index = 0; index < 3; ++index) {
        const auto once = *static_cast<volatile std::uint8_t*>(&audio_registration_nodes_once_00fa5d30);
        auto* storage = &audio_registration_lists_00a6bfb8[index];
        auto* list = static_cast<volatile AudioChannelList*>(storage);
        list->next = storage;
        list->previous = storage;
        list->count = 0;
        if (!(once & 1)) {
            *static_cast<volatile std::uint8_t*>(&audio_registration_nodes_once_00fa5d30) = once | 1;
            auto* pool = static_cast<volatile AudioRegistrationNodePool*>(&audio_registration_node_pool_00fa5d40);
            pool->begin = audio_registration_node_pool_00fa5d40.nodes;
            pool->bytes = 0x3000;
            pool->stride = 12;
            auto cursor = reinterpret_cast<std::uintptr_t>(audio_registration_node_pool_00fa5d40.nodes);
            const auto end = reinterpret_cast<std::uintptr_t>(&audio_registration_node_pool_00fa5d40.head);
            std::uint32_t stride = 12;
            do {
                *reinterpret_cast<AudioChannelNode* volatile*>(cursor) = reinterpret_cast<AudioChannelNode*>(cursor + stride);
                stride = pool->stride;
                cursor += stride;
            } while (cursor < end);
            cursor -= stride;
            *reinterpret_cast<AudioChannelNode* volatile*>(cursor) = nullptr;
            pool->head = pool->begin;
            nr2003::core::register_exit_006c4f40(finalize_audio_registration_nodes_004f00c0);
        }
        list->pool = &audio_registration_node_pool_00fa5d40;
    }
}

void __cdecl dispose_audio_registration_lists_004ee320() {
    for (std::uint32_t index = 3; index != 0; --index) {
        auto* storage = &audio_registration_lists_00a6bfb8[index - 1];
        auto* list = static_cast<volatile AudioChannelList*>(storage);
        auto* sentinel = reinterpret_cast<AudioChannelNode*>(storage);
        auto* node = static_cast<AudioChannelNode*>(list->previous);
        while (node != sentinel) {
            auto* previous = node;
            if (node != sentinel && list->count != 0) {
                auto* fields = static_cast<volatile AudioChannelNode*>(node);
                previous = fields->previous;
                auto* next = fields->next;
                static_cast<volatile AudioChannelNode*>(next)->previous = previous;
                auto* preceding = fields->previous;
                next = fields->next;
                static_cast<volatile AudioChannelNode*>(preceding)->next = next;
                fields->previous = nullptr;
                fields->next = nullptr;
                auto* value = fields->payload;
                if (value) release_audio_reference_004c0e30(value);
                auto* head = reinterpret_cast<AudioChannelNode* volatile*>(static_cast<std::uint8_t*>(list->pool) + 0x3000);
                auto* first = *head;
                fields->next = first;
                *head = node;
                list->count = list->count - 1;
            }
            node = previous;
        }
    }
}

std::int32_t __cdecl register_audio_registration_lists_exit_004ee310() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_registration_lists_004ee320);
}

std::int32_t __cdecl start_audio_registration_lists_004ee260() {
    initialize_audio_registration_lists_004ee270();
    return register_audio_registration_lists_exit_004ee310();
}

}
