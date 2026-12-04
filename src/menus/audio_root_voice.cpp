#include "audio_root.h"
#include "audio_buffer_layout.h"
#include "../physics/track_coordinates.h"

namespace nr2003 {
namespace {

void update_audio_root_voice(menus::AudioRoot* root, void** input, const float* gains) {
    using nr::physics::track_one_006e97d8;
    auto* bytes = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    const float gain = *reinterpret_cast<volatile std::uint8_t*>(bytes + 0x153) != 0
        ? static_cast<volatile menus::AudioRoot*>(root)->gain
        : track_one_006e97d8;
    *reinterpret_cast<volatile float*>(bytes + 0x3c) = gain;
    const auto channel = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 0x24);
    const float base = *reinterpret_cast<const volatile float*>(bytes + 0x20);
    *reinterpret_cast<volatile float*>(bytes + 0x2c) = static_cast<float>(
        static_cast<double>(gains[channel]) * static_cast<double>(gain) * static_cast<double>(base));
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 0x40) = 0x3f800000;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 0x44) = 0;
}

}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {
void __fastcall update_audio_root_voice_004f34e0(AudioRoot* root, void*, void** input) {
    update_audio_root_voice(root, input, audio_channel_gain_00a57330);
}
}

#else
namespace server {
extern unsigned char server_zero_state_00760000[0x84f000];

// Server 004F2FF0..004F3032 uses its own gain table.
void __fastcall update_audio_root_voice_004f2ff0(menus::AudioRoot* root, void*, void** input) {
    update_audio_root_voice(root, input,
        reinterpret_cast<const float*>(server_zero_state_00760000 + (0x00a563a0 - 0x00760000)));
}
}
#endif
}
