#include "audio_channel_reconcile.h"

namespace nr2003::menus {

void __cdecl trim_audio_channel_buffers_004efbb0(std::uint8_t include_special) {
    auto count = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
    if (count <= 0) return;
    std::int32_t index = 0;
    auto* record = static_cast<volatile AudioChannelRecord*>(audio_channels_00a68880);
    do {
        const auto special = *static_cast<volatile std::int32_t*>(&audio_special_channel_0074842c);
        if (index != special || include_special) {
            auto active = record->active.count;
            auto target = record->target_voices;
            if (static_cast<std::int32_t>(active) > target) {
                auto* list = const_cast<AudioChannelList*>(&record->active);
                auto* sentinel = reinterpret_cast<AudioChannelNode*>(list);
                do {
                    auto* current = static_cast<AudioChannelNode*>(record->active.previous);
                    if (current != sentinel) {
                        auto* node = static_cast<volatile AudioChannelNode*>(current);
                        auto* buffer = node->payload;
                        if (buffer) {
                            auto** table = *static_cast<void** const volatile*>(buffer);
                            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                            reinterpret_cast<Destroy>(table[0])(buffer, nullptr, 1);
                        }
                        if (current != sentinel) {
                            const auto remaining = record->active.count;
                            if (remaining) {
                                auto* next = node->next;
                                auto* previous = node->previous;
                                static_cast<volatile AudioChannelNode*>(next)->previous = previous;
                                auto* reloaded_previous = node->previous;
                                auto* reloaded_next = node->next;
                                static_cast<volatile AudioChannelNode*>(reloaded_previous)->next = reloaded_next;
                                auto* pool = static_cast<volatile AudioChannelNodePool*>(record->active.pool);
                                node->previous = nullptr;
                                node->next = nullptr;
                                auto* head = pool->head;
                                record->active.count = remaining - 1;
                                node->next = head;
                                pool->head = current;
                            }
                        }
                    }
                    active = record->active.count;
                    target = record->target_voices;
                } while (static_cast<std::int32_t>(active) > target);
            }
        }
        count = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
        ++record;
    } while (index < count);
}

}
