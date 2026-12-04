#include "audio_channel_reconcile.h"

namespace nr2003::menus {

namespace {

void distribute_audio_channel_targets(volatile AudioChannelRecord* channels, std::int32_t count, std::int32_t capacity) {
    if (count > capacity) {
        channels->target_voices = capacity;
        if (count > 1) {
            auto* record = channels + 1;
            auto remaining = static_cast<std::uint32_t>(count) - 1;
            do { record->target_voices = 0; ++record; } while (--remaining);
        }
        return;
    }
    std::uint32_t used = 0;
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
    if (last >= 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(channels) +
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
    // Zero channels still leave any unused capacity in the first record.
    if (static_cast<std::int32_t>(used) < capacity) {
        auto* first = channels;
        const auto target = first->target_voices;
        first->target_voices = static_cast<std::int32_t>(static_cast<std::uint32_t>(target) +
            (static_cast<std::uint32_t>(capacity) - used));
    }
}

}

#if !defined(NR2003_SERVER_AUDIO)
void __cdecl distribute_audio_channel_targets_004efa10() {
    const auto count = static_cast<const volatile std::int32_t&>(audio_channel_count_00a6c1f8);
    distribute_audio_channel_targets(audio_channels_00a68880, count,
        static_cast<const volatile std::int32_t&>(audio_voice_capacity_00a6c254));
}
#endif

}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

void __cdecl distribute_audio_channel_targets_004ef520() {
    const auto count = static_cast<const volatile std::int32_t&>(audio_channel_count_00a6b268);
    menus::distribute_audio_channel_targets(audio_channels_00a678f0, count,
        static_cast<const volatile std::int32_t&>(audio_voice_capacity_00a6b2c4));
}

}
#endif
