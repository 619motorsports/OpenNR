#include "audio_channel_reconcile.h"

namespace nr2003::menus {

namespace {

template<auto Distribute, auto Allocate, auto Trim>
void reconcile_audio_channel_buffers(const volatile AudioChannelRecord* record, std::int32_t count,
    AudioBackend* const volatile& backend, volatile std::int32_t& liveCapacity, std::uint8_t include_special) {
    std::uint32_t total = 0;
    if (count > 0) {
        auto remaining = static_cast<std::uint32_t>(count);
        do { total += record->active.count; ++record; } while (--remaining);
    }
    std::int32_t capacity;
    if (!backend) {
        liveCapacity = 0;
        capacity = 0;
    } else {
        capacity = liveCapacity;
    }
    if (static_cast<std::int32_t>(total) < capacity) {
        Distribute();
        do {
            Allocate();
            capacity = liveCapacity;
            ++total;
        } while (static_cast<std::int32_t>(total) < capacity);
    } else if (static_cast<std::int32_t>(total) > capacity) {
        Distribute();
        Trim(include_special);
    }
}

}

#if !defined(NR2003_SERVER_AUDIO)
void __cdecl reconcile_audio_channel_buffers_004efc90(std::uint8_t include_special) {
    reconcile_audio_channel_buffers<distribute_audio_channel_targets_004efa10,
        allocate_audio_channel_buffer_004efaa0, trim_audio_channel_buffers_004efbb0>(audio_channels_00a68880,
        static_cast<const volatile std::int32_t&>(audio_channel_count_00a6c1f8),
        audio_backend_00a6c244, audio_voice_capacity_00a6c254, include_special);
}
#endif

}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

void __cdecl reconcile_audio_channel_buffers_004ef7a0(std::uint8_t include_special) {
    menus::reconcile_audio_channel_buffers<distribute_audio_channel_targets_004ef520,
        allocate_audio_channel_buffer_004ef5b0, trim_audio_channel_buffers_004ef6c0>(audio_channels_00a678f0,
        static_cast<const volatile std::int32_t&>(audio_channel_count_00a6b268),
        audio_backend_00a6b2b4, audio_voice_capacity_00a6b2c4, include_special);
}

}
#endif
