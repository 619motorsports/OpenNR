#include "audio_channel_reconcile.h"
#if defined(NR2003_SERVER_AUDIO)
#include "audio_buffer_layout.h"
#else
#include "audio_root_registry.h"
#include "audio_backend_dispatch.h"
#include "../physics/track_coordinates.h"
#endif

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

using menus::AudioBackend;
using menus::AudioBuffer;
using menus::AudioChannelNode;
using menus::AudioChannelNodePool;
using menus::AudioChannelRecord;

AudioChannelNode* __fastcall allocate_audio_channel_node_004efad0(
#else
namespace nr2003::menus {

AudioChannelNode* __fastcall allocate_audio_channel_node_004effc0(
#endif
    AudioChannelNode** head, void*, std::uint32_t, std::uint32_t, const char*) {
    auto* result = *static_cast<AudioChannelNode* volatile*>(head);
    if (result) *static_cast<AudioChannelNode* volatile*>(head) = static_cast<volatile AudioChannelNode*>(result)->next;
    return result;
}

namespace {

#if defined(NR2003_SERVER_AUDIO)
using ChannelBuffer = AudioBuffer;
const float audio_channel_zero_006e9454 = 0.0f;
constexpr char audio_channel_node_label_0073f7e8[] = "List node.";
#else
using ChannelBuffer = void;
using nr::physics::track_zero_006ea454;
#endif

void allocate_audio_channel_buffer(volatile AudioChannelRecord* record, std::int32_t count,
    const volatile std::int32_t& special, const volatile float& forcedReadAhead,
    AudioBackend* const volatile& liveBackend, const volatile std::int32_t& mode, volatile std::uint8_t& markFirst) {
    if (count <= 0) return;
    std::int32_t index = 0;
    for (;;) {
        const auto active = record->active.count;
        const auto target = record->target_voices;
        if (static_cast<std::int32_t>(active) < target) break;
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
        ++record;
        if (index >= count) return;
    }
    const auto spatial = static_cast<std::uint8_t>(index != special);
    unsigned short status;
    auto* const readAhead = &forcedReadAhead;
    __asm {
        mov eax, readAhead
        fld dword ptr [eax]
#if defined(NR2003_SERVER_AUDIO)
        fcomp dword ptr [audio_channel_zero_006e9454]
#else
        fcomp dword ptr [track_zero_006ea454]
#endif
        fnstsw status
    }
    std::uint32_t read_ahead = 0;
    if ((status & 0x0500u) == 0x0100u) {
        const auto* bits = reinterpret_cast<const volatile std::uint32_t*>(readAhead);
        read_ahead = *bits;
    }
    auto* backend = liveBackend;
    const auto channels = static_cast<std::uint32_t>(record->sample_channels);
    auto** table = static_cast<volatile AudioBackend*>(backend)->table;
    const auto bytes = static_cast<std::uint32_t>(record->buffer_bytes);
    const auto flag = record->flag;
    const auto flag_word = (bytes & 0xffffff00u) | flag;
    // Backend +04 creates the buffer; buffer +1C runs its first-use readiness callback.
    using Create = ChannelBuffer* (__fastcall*)(AudioBackend*, void*, std::uint32_t, std::uint32_t,
        std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    auto* buffer = reinterpret_cast<Create>(table[1])(backend, nullptr,
        static_cast<std::uint32_t>(mode), flag_word, bytes, channels, read_ahead, spatial);
    if (buffer && markFirst) {
        auto** buffer_table = *reinterpret_cast<void** const volatile*>(buffer);
        markFirst = 0;
        using Ready = std::uint8_t (__fastcall*)(ChannelBuffer*);
        reinterpret_cast<Ready>(buffer_table[7])(buffer);
    }
    auto* pool = static_cast<AudioChannelNodePool*>(record->active.pool);
    auto* tail = static_cast<AudioChannelNode*>(record->active.previous);
#if defined(NR2003_SERVER_AUDIO)
    auto* node = allocate_audio_channel_node_004efad0(&pool->head, nullptr, 12, 1, audio_channel_node_label_0073f7e8);
#else
    auto* node = allocate_audio_channel_node_004effc0(&pool->head, nullptr, 12, 1, audio_root_node_label_00740780);
#endif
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

#if defined(NR2003_SERVER_AUDIO)
// Server 004EF68C calls 004EFAD0 even when the backend returns a null buffer.
void __cdecl allocate_audio_channel_buffer_004ef5b0() {
    allocate_audio_channel_buffer(audio_channels_00a678f0,
        static_cast<const volatile std::int32_t&>(audio_channel_count_00a6b268),
        audio_special_channel_00747494, audio_forced_read_ahead_007474a0,
        audio_backend_00a6b2b4, listener_mode_00747498, audio_mark_first_buffer_00747492);
}
#else
// Main 004EFB7C calls its own free-list leaf 004EFFC0.
void __cdecl allocate_audio_channel_buffer_004efaa0() {
    allocate_audio_channel_buffer(audio_channels_00a68880,
        static_cast<const volatile std::int32_t&>(audio_channel_count_00a6c1f8),
        audio_special_channel_0074842c, audio_forced_read_ahead_00748438,
        audio_backend_00a6c244, listener_mode_00748430, audio_mark_first_buffer_0074842a);
}
#endif

}
