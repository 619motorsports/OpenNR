#include "audio_startup.h"
#include "../core/task_clock.h"

namespace nr2003::menus {

std::int32_t __cdecl set_audio_requested_mode_004ef760(std::int32_t value) {
    if (value < 0) value = 0;
    else if (value > 3) value = 3;
    audio_requested_mode_00a6c250 = value;
    return value;
}

std::int32_t __cdecl set_audio_channel_mode_004efd10(std::int32_t value) {
    if (value < 0) value = 0;
    else if (value > 2) value = 2;
    audio_channel_mode_00748434 = value;
    return value;
}

std::int32_t __cdecl reset_audio_channel_capacity_004efc60(std::int32_t value) {
    if (value < 0) {
        *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8) = 0;
        *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = 0;
        return 0;
    }
    if (value > 64) value = 64;
    *static_cast<volatile std::int32_t*>(&audio_voice_capacity_00a6c254) = value;
    *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8) = 0;
    return value;
}

std::int32_t __cdecl register_audio_channel_004ef940(std::int32_t requested, std::uint8_t flag,
    std::int32_t bytes, std::int32_t channels) {
    auto index = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
    if (index >= 256) return -1;
    auto* first = static_cast<volatile AudioChannelRecord*>(&audio_channels_00a68880[index]);
    first->requested_voices = requested;
    if (bytes == 12 && channels == 2) {
        const auto forced = *static_cast<volatile std::int32_t*>(&audio_buffer_override_00a6c258);
        if (forced > 1) {
            bytes = static_cast<std::int32_t>(static_cast<std::uint32_t>(forced) * 6);
            channels = forced;
        } else {
            const auto version = nr2003::core::windows_version_005cfeb2();
            index = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
            if (version == 3) { channels = 3; bytes = 18; }
        }
    }
    auto* record = static_cast<volatile AudioChannelRecord*>(&audio_channels_00a68880[index]);
    *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8) =
        static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
    record->buffer_bytes = bytes;
    record->sample_channels = channels;
    record->flag = flag;
    return index;
}

std::int32_t __cdecl register_audio_special_channel_004ef9e0(std::int32_t requested, std::uint8_t flag,
    std::int32_t bytes, std::int32_t channels) {
    const auto result = register_audio_channel_004ef940(requested, flag, bytes, channels);
    audio_special_channel_0074842c = result;
    return result;
}

}
