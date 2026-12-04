#include "audio_channel_reconcile.h"

namespace nr2003::menus {

namespace {

void trim_audio_channel_buffers(volatile AudioChannelRecord* record, const volatile std::int32_t& channelCount,
    const volatile std::int32_t& special, std::uint8_t include_special) {
    auto count = channelCount;
    if (count <= 0) return;
    std::int32_t index = 0;
    do {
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
                            // The stock virtual call carries the table in EDX and flag 1 on the stack.
                            reinterpret_cast<Destroy>(table[0])(buffer, table, 1);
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
        count = channelCount;
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
        ++record;
    } while (index < count);
}

}

#if !defined(NR2003_SERVER_AUDIO)
void __cdecl trim_audio_channel_buffers_004efbb0(std::uint8_t include_special) {
    trim_audio_channel_buffers(audio_channels_00a68880, audio_channel_count_00a6c1f8,
        audio_special_channel_0074842c, include_special);
}
#endif

}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

void __cdecl trim_audio_channel_buffers_004ef6c0(std::uint8_t include_special) {
    menus::trim_audio_channel_buffers(audio_channels_00a678f0, audio_channel_count_00a6b268,
        audio_special_channel_00747494, include_special);
}

}
#endif
