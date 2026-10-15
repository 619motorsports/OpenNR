#include "audio_channel_lifetime.h"

namespace nr2003::menus {

AudioChannelNode* __fastcall previous_audio_channel_node_004efd90(AudioChannelNode* storage) {
    return static_cast<volatile AudioChannelNode*>(storage)->previous;
}

void __fastcall release_audio_channel_reference_004f0040(void** input) {
    auto* reference = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    if (reference) {
        auto* count = reinterpret_cast<volatile std::uint32_t*>(reference + 4);
        const auto remaining = *count - 1;
        *count = remaining;
        if (!remaining) {
            auto** table = *reinterpret_cast<void** const volatile*>(reference);
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            reinterpret_cast<Destroy>(table[0])(reference, nullptr, 1);
        }
    }
}

void __fastcall return_audio_channel_node_004eff70(AudioChannelNodeQueue* storage, void*, AudioChannelNode* node) {
    auto* queue = static_cast<volatile AudioChannelNodeQueue*>(storage);
    auto* tail = queue->tail;
    queue->tail = node;
    static_cast<volatile AudioChannelNode*>(tail)->next = node;
}

void __cdecl dispose_audio_channel_lists_004ee600() {
    for (std::uint32_t index = 256; index != 0; --index) {
        auto* record = audio_channels_00a68880 + index - 1;
        auto* pending = static_cast<volatile AudioChannelList*>(&record->pending);
        auto* sentinel = reinterpret_cast<AudioChannelNode*>(&record->pending);
        auto* current = static_cast<AudioChannelNode*>(pending->previous);
        while (current != sentinel) {
            auto* previous = current;
            if (pending->count) {
                previous = previous_audio_channel_node_004efd90(current);
                auto* node = static_cast<volatile AudioChannelNode*>(current);
                auto* next = node->next;
                auto* back = node->previous;
                node->previous = nullptr;
                static_cast<volatile AudioChannelNode*>(next)->previous = back;
                node->next = nullptr;
                static_cast<volatile AudioChannelNode*>(back)->next = next;
                release_audio_channel_reference_004f0040(&current->payload);
                auto* pool = static_cast<AudioChannelQueuePool*>(pending->pool);
                return_audio_channel_node_004eff70(&pool->queue, nullptr, current);
                pending->count = pending->count - 1;
            }
            current = previous;
        }
        auto* active = static_cast<volatile AudioChannelList*>(&record->active);
        sentinel = reinterpret_cast<AudioChannelNode*>(&record->active);
        current = static_cast<AudioChannelNode*>(active->previous);
        while (current != sentinel) {
            auto* previous = current;
            const auto count = active->count;
            if (count) {
                auto* node = static_cast<volatile AudioChannelNode*>(current);
                previous = node->previous;
                auto* next = node->next;
                static_cast<volatile AudioChannelNode*>(next)->previous = previous;
                auto* reloaded_previous = node->previous;
                auto* reloaded_next = node->next;
                static_cast<volatile AudioChannelNode*>(reloaded_previous)->next = reloaded_next;
                auto* pool = static_cast<volatile AudioChannelNodePool*>(active->pool);
                node->previous = nullptr;
                node->next = nullptr;
                auto* head = pool->head;
                active->count = count - 1;
                node->next = head;
                pool->head = current;
            }
            current = previous;
        }
    }
}

}
