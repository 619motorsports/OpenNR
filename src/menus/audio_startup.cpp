#include "audio_startup.h"
#include "audio_buffer_layout.h"

namespace nr2003::menus {

// Main 00443FC0. Applies audio device, channel, and volume options.
void __cdecl apply_audio_options_00443fc0() {
    apply_audio_device_00557210(map_audio_device_00443f90(audio_option_device_00443d40()));
    apply_audio_mode_00557270(audio_option_mode_00443d80());
    configure_audio_channels_005572c0(audio_option_voices_00443e70());
    const float percent_scale = *reinterpret_cast<const float*>(&audio_percent_scale_006ea4a4);
    const float volume = static_cast<float>(
        static_cast<double>(audio_option_volume_00443dc0()) *
        static_cast<double>(percent_scale));
    apply_audio_volume_00557340(volume);
    switch (audio_option_flags_00443f30()) {
    case 0: apply_audio_flag_00453200(0); apply_audio_flag_004531f0(0); break;
    case 1: apply_audio_flag_00453200(0); apply_audio_flag_004531f0(1); break;
    case 2: apply_audio_flag_00453200(1); apply_audio_flag_004531f0(0); break;
    case 3: apply_audio_flag_00453200(1); apply_audio_flag_004531f0(1); break;
    }
    for (auto& gain : audio_channel_gain_00a57330) gain = 0.0f;
    audio_channel_gain_00a57330[0] = 1.0f;
    for (std::int32_t channel = 0; channel < 7; ++channel) {
        audio_channel_gain_00a57330[channel] = static_cast<float>(
            static_cast<double>(audio_option_channel_volume_00443e10(channel)) *
            static_cast<double>(percent_scale) *
            audio_relative_volumes_0072d88c[channel]);
    }
    audio_channel_gain_00a57330[63] = static_cast<float>(
        static_cast<double>(audio_option_channel_volume_00443e10(8)) *
        static_cast<double>(percent_scale));
    set_audio_selection_00453210(audio_option_selection_00443ed0());
}

}
