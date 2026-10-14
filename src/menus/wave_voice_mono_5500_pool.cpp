#include "wave_voice_mono_5500.h"

namespace nr2003::menus {

WaveVoice* __cdecl allocate_wave_voice_004f1da0(std::uint32_t) {
    auto* voice = wave_voice_pool_00a57430->first;
    if (voice == wave_voice_pool_00a57430->last) return nullptr;
    wave_voice_pool_00a57430->first = *static_cast<void**>(voice);
    return static_cast<WaveVoice*>(voice);
}

void __cdecl free_wave_voice_004f1dc0(WaveVoice* voice, std::uint32_t) {
    auto* last = wave_voice_pool_00a57430->last;
    wave_voice_pool_00a57430->last = voice;
    *static_cast<void**>(last) = voice;
}

}
