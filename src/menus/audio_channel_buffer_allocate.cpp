#include "audio_channel_reconcile.h"
#include "audio_root_registry.h"
#include "audio_backend_dispatch.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

AudioChannelNode* __fastcall allocate_audio_channel_node_004effc0(AudioChannelNode** head, void*,
    std::uint32_t, std::uint32_t, const char*) {
    auto* result = *static_cast<AudioChannelNode* volatile*>(head);
    if (result) *static_cast<AudioChannelNode* volatile*>(head) = static_cast<volatile AudioChannelNode*>(result)->next;
    return result;
}

void __cdecl allocate_audio_channel_buffer_004efaa0() {
    using nr::physics::track_zero_006ea454;
    const auto count = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
    if (count <= 0) return;
    std::int32_t index = 0;
    auto* record = static_cast<volatile AudioChannelRecord*>(audio_channels_00a68880);
    for (;;) {
        const auto active = record->active.count;
        const auto target = record->target_voices;
        if (static_cast<std::int32_t>(active) < target) break;
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
        ++record;
        if (index >= count) return;
    }
    const auto special = *static_cast<volatile std::int32_t*>(&audio_special_channel_0074842c);
    const auto spatial = static_cast<std::uint8_t>(index != special);
    std::uint32_t read_ahead;
    // The keep branch reloads raw bits after the native x87 comparison.
    __asm {
        fld dword ptr [audio_forced_read_ahead_00748438]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp read_ahead_copy
        mov read_ahead, 0
        jmp read_ahead_ready
    read_ahead_copy:
        mov eax, [audio_forced_read_ahead_00748438]
        mov read_ahead, eax
    read_ahead_ready:
    }
    auto* backend = *static_cast<AudioBackend* volatile*>(&audio_backend_00a6c244);
    const auto channels = static_cast<std::uint32_t>(record->sample_channels);
    auto** table = static_cast<volatile AudioBackend*>(backend)->table;
    const auto bytes = static_cast<std::uint32_t>(record->buffer_bytes);
    const auto flag = record->flag;
    const auto flag_word = (bytes & 0xffffff00u) | flag;
    const auto mode = *static_cast<volatile std::int32_t*>(&listener_mode_00748430);
    using Create = void* (__fastcall*)(AudioBackend*, void*, std::uint32_t, std::uint32_t,
        std::uint32_t, std::uint32_t, std::uint32_t, std::uint8_t);
    auto* buffer = reinterpret_cast<Create>(table[1])(backend, nullptr,
        static_cast<std::uint32_t>(mode), flag_word, bytes, channels, read_ahead, spatial);
    if (buffer && *static_cast<volatile std::uint8_t*>(&audio_mark_first_buffer_0074842a)) {
        auto** buffer_table = *static_cast<void** const volatile*>(buffer);
        *static_cast<volatile std::uint8_t*>(&audio_mark_first_buffer_0074842a) = 0;
        using Mark = void (__fastcall*)(void*);
        reinterpret_cast<Mark>(buffer_table[7])(buffer);
    }
    auto* pool = static_cast<AudioChannelNodePool*>(record->active.pool);
    auto* tail = static_cast<AudioChannelNode*>(record->active.previous);
    auto* node = allocate_audio_channel_node_004effc0(&pool->head, nullptr, 12, 1, audio_root_node_label_00740780);
    if (node) {
        auto* next = static_cast<volatile AudioChannelNode*>(tail)->next;
        auto* state = static_cast<volatile AudioChannelNode*>(node);
        state->next = nullptr;
        state->previous = nullptr;
        state->payload = buffer;
        state->previous = tail;
        state->next = next;
        static_cast<volatile AudioChannelNode*>(next)->previous = node;
        static_cast<volatile AudioChannelNode*>(tail)->next = node;
        record->active.count = record->active.count + 1;
    }
}

}
