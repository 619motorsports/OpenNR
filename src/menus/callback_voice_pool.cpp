#include "sound_dispatch_voice.h"

namespace nr2003::menus {

WaveVoice* __cdecl allocate_callback_voice_004f31f0(std::uint32_t) {
    auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* first = static_cast<volatile WaveVoicePool*>(pool)->first;
    auto* last = static_cast<volatile WaveVoicePool*>(pool)->last;
    if (first == last) return nullptr;
    auto* next = *reinterpret_cast<void* volatile*>(first);
    static_cast<volatile WaveVoicePool*>(pool)->first = next;
    return static_cast<WaveVoice*>(first);
}

void __cdecl free_callback_voice_004f3210(WaveVoice* voice, std::uint32_t) {
    auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* last = static_cast<volatile WaveVoicePool*>(pool)->last;
    static_cast<volatile WaveVoicePool*>(pool)->last = voice;
    *reinterpret_cast<WaveVoice* volatile*>(last) = voice;
}

}
