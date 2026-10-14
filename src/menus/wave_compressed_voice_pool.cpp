#include "wave_compressed_lifetime.h"

#include <cstring>

namespace nr2003::menus {

WaveVoice* __cdecl allocate_wave_voice_004f10e0(std::uint32_t) {
    auto* first = static_cast<WaveVoice*>(wave_voice_pool_00a57430->first);
    if (first == wave_voice_pool_00a57430->last) return nullptr;
    wave_voice_pool_00a57430->first = first->table;
    return first;
}

void __cdecl free_wave_voice_004f1100(WaveVoice* voice, std::uint32_t) {
    auto* last = wave_voice_pool_00a57430->last;
    wave_voice_pool_00a57430->last = voice;
    std::memcpy(last, &voice, sizeof(voice));
}

}
