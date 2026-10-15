#include "audio_channel_lifetime.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {

void __fastcall initialize_audio_channel_queue_004f00e0(AudioChannelNodeQueue* storage) {
    auto* queue = static_cast<volatile AudioChannelNodeQueue*>(storage);
    auto* begin = queue->begin;
    const auto end = reinterpret_cast<std::uintptr_t>(begin) + queue->bytes;
    auto cursor = reinterpret_cast<std::uintptr_t>(begin);
    if (cursor < end) {
        const auto stride = queue->stride;
        do {
            const auto next = cursor + stride;
            *reinterpret_cast<AudioChannelNode* volatile*>(cursor) = reinterpret_cast<AudioChannelNode*>(next);
            cursor = next;
        } while (cursor < end);
    }
    const auto stride = queue->stride;
    queue->head = begin;
    auto* last = reinterpret_cast<AudioChannelNode*>(cursor - stride);
    queue->tail = last;
    static_cast<volatile AudioChannelNode*>(last)->next = nullptr;
}

void __cdecl initialize_audio_channel_lists_004ee4f0() {
    for (std::uint32_t index = 0; index < 256; ++index) {
        auto* record = static_cast<volatile AudioChannelRecord*>(audio_channels_00a68880 + index);
        const auto once = *static_cast<volatile std::uint8_t*>(&audio_channel_nodes_once_00fa2959);
        auto* active = reinterpret_cast<AudioChannelNode*>(&audio_channels_00a68880[index].active);
        record->active.next = active;
        record->active.previous = active;
        record->active.count = 0;
        if (!(once & 1)) {
            *static_cast<volatile std::uint8_t*>(&audio_channel_nodes_once_00fa2959) = once | 1;
            auto* pool = static_cast<volatile AudioChannelNodePool*>(&audio_channel_node_pool_00fa2960);
            pool->begin = audio_channel_node_pool_00fa2960.nodes;
            pool->bytes = 0x300;
            pool->stride = 12;
            auto cursor = reinterpret_cast<std::uintptr_t>(audio_channel_node_pool_00fa2960.nodes);
            const auto end = reinterpret_cast<std::uintptr_t>(&audio_channel_node_pool_00fa2960.head);
            std::uint32_t stride = 12;
            do {
                *reinterpret_cast<AudioChannelNode* volatile*>(cursor) = reinterpret_cast<AudioChannelNode*>(cursor + stride);
                stride = pool->stride;
                cursor += stride;
            } while (cursor < end);
            cursor -= stride;
            *reinterpret_cast<AudioChannelNode* volatile*>(cursor) = nullptr;
            pool->head = pool->begin;
            nr2003::core::register_exit_006c4f40(finalize_audio_channel_nodes_004f00a0);
        }
        auto* pending = reinterpret_cast<AudioChannelNode*>(&audio_channels_00a68880[index].pending);
        record->active.pool = &audio_channel_node_pool_00fa2960;
        record->pending.previous = pending;
        record->pending.count = 0;
        record->pending.next = pending;
        const auto queue_once = *static_cast<volatile std::uint8_t*>(&audio_channel_queue_once_00fa2c70);
        if (!(queue_once & 1)) {
            auto* queue = static_cast<volatile AudioChannelNodeQueue*>(&audio_channel_queue_pool_00fa2c80.queue);
            queue->begin = audio_channel_queue_pool_00fa2c80.nodes;
            *static_cast<volatile std::uint8_t*>(&audio_channel_queue_once_00fa2c70) = queue_once | 1;
            queue->bytes = 0x3018;
            queue->stride = 12;
            initialize_audio_channel_queue_004f00e0(&audio_channel_queue_pool_00fa2c80.queue);
            nr2003::core::register_exit_006c4f40(finalize_audio_channel_queue_004f00d0);
        }
        record->pending.pool = &audio_channel_queue_pool_00fa2c80;
        record->field_30 = 0;
    }
}

}
