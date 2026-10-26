#include "wave_voice.h"

namespace nr2003::menus {

WaveVoicePool* wave_voice_pool_00a57430 = nullptr;

// Main 004F2190..004F21A6 reserves the last link as the empty sentinel.
__declspec(noinline) WaveVoice* __cdecl allocate_wave_voice_004f2190(std::uint32_t) {
    volatile auto* pool = *static_cast<WaveVoicePool* volatile*>(&wave_voice_pool_00a57430);
    auto* first = static_cast<WaveVoice*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    auto* next = *reinterpret_cast<void* const volatile*>(first);
    pool->first = next;
    return first;
}

}
