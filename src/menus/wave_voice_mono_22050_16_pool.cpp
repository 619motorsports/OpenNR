#include "wave_voice_mono_22050_16.h"

namespace nr2003::menus {

// Main 004F1710..004F1726 retains the shared pool's reserved last link.
__declspec(noinline) WaveVoice* __cdecl allocate_wave_voice_004f1710(std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* first = static_cast<WaveVoice*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    auto* next = *reinterpret_cast<void* const volatile*>(first);
    pool->first = next;
    return first;
}

// Main 004F1730..004F1741 publishes the new tail before its previous link.
__declspec(noinline) void __cdecl free_wave_voice_004f1730(WaveVoice* voice, std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* last = pool->last;
    pool->last = voice;
    *reinterpret_cast<WaveVoice* volatile*>(last) = voice;
}

}
