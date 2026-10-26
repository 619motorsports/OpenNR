#include "wave_voice_mono_22050.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::menus {

// Main 004F19D0..004F19DA publishes the mono table before PCM disposal.
__declspec(noinline) void __fastcall dispose_mono_22050_voice_004f19d0(WaveVoice* voice) {
    static_cast<volatile WaveVoice*>(voice)->table = mono_22050_voice_table_006f3ad4;
    dispose_pcm_voice_004edbd0(voice);
}

// Main 004F1CA0..004F1CBF reads the delete flag after the disposal callback.
__declspec(noinline) WaveVoice* __fastcall destroy_mono_22050_voice_004f1ca0(WaveVoice* voice, void*, std::uint8_t) {
    dispose_mono_22050_voice_004f19d0(voice);
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) free_wave_voice_004f1a80(voice, 0x2E);
    return voice;
}

}
#pragma runtime_checks("", restore)
