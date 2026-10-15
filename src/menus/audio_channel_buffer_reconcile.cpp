#include "audio_channel_reconcile.h"

namespace nr2003::menus {

void __cdecl reconcile_audio_channel_buffers_004efc90(std::uint8_t include_special) {
    const auto count = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
    std::uint32_t total = 0;
    if (count > 0) {
        auto* record = static_cast<volatile AudioChannelRecord*>(audio_channels_00a68880);
        auto remaining = static_cast<std::uint32_t>(count);
        do { total += record->active.count; ++record; } while (--remaining);
    }
    std::int32_t capacity;
    if (!*static_cast<AudioBackend* volatile*>(&audio_backend_00a6c244)) {
        *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = 0;
        capacity = 0;
    } else {
        capacity = *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254);
    }
    if (static_cast<std::int32_t>(total) < capacity) {
        distribute_audio_channel_targets_004efa10();
        do {
            allocate_audio_channel_buffer_004efaa0();
            capacity = *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254);
            ++total;
        } while (static_cast<std::int32_t>(total) < capacity);
    } else if (static_cast<std::int32_t>(total) > capacity) {
        distribute_audio_channel_targets_004efa10();
        trim_audio_channel_buffers_004efbb0(include_special);
    }
}

}
