#include "sound_dispatch_voice.h"

namespace nr2003::menus {

WaveVoice* __cdecl allocate_callback_voice_004f31f0(std::uint32_t) {
    return pop_wave_pool_item<WaveVoice>(*static_cast<WaveVoicePool* volatile&>(wave_voice_pool_00a57430));
}

void __cdecl free_callback_voice_004f3210(WaveVoice* voice, std::uint32_t) {
    return_wave_pool_item(*static_cast<WaveVoicePool* volatile&>(wave_voice_pool_00a57430), voice);
}

}
