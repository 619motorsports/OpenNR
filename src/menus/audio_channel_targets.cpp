#include "audio_channel_reconcile.h"

namespace nr2003::menus {

void __cdecl distribute_audio_channel_targets_004efa10() {
    const auto count = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
    const auto capacity = *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254);
    if (count > capacity) {
        static_cast<volatile AudioChannelRecord*>(audio_channels_00a68880)->target_voices = capacity;
        if (count > 1) {
            auto* record = static_cast<volatile AudioChannelRecord*>(audio_channels_00a68880 + 1);
            auto remaining = static_cast<std::uint32_t>(count) - 1;
            do { record->target_voices = 0; ++record; } while (--remaining);
        }
        return;
    }
    std::uint32_t used = 0;
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
    if (last >= 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(audio_channels_00a68880) +
            static_cast<std::uint32_t>(last) * sizeof(AudioChannelRecord);
        auto remaining = static_cast<std::uint32_t>(last) + 1;
        do {
            auto* record = reinterpret_cast<volatile AudioChannelRecord*>(cursor);
            auto target = record->requested_voices;
            if (target < 1) target = 1;
            const auto total = static_cast<std::int32_t>(static_cast<std::uint32_t>(target) + used);
            if (total > capacity) target = static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity) - used);
            record->target_voices = target;
            used += static_cast<std::uint32_t>(target);
            cursor -= sizeof(AudioChannelRecord);
        } while (--remaining);
    }
    if (static_cast<std::int32_t>(used) < capacity) {
        auto* first = static_cast<volatile AudioChannelRecord*>(audio_channels_00a68880);
        const auto target = first->target_voices;
        first->target_voices = static_cast<std::int32_t>(static_cast<std::uint32_t>(target) +
            (static_cast<std::uint32_t>(capacity) - used));
    }
}

}
