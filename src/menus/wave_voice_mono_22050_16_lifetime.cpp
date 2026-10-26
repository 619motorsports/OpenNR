#include "wave_voice_mono_22050_16.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::menus {

// Main 004F1650..004F165A publishes the mono table before PCM disposal.
__declspec(noinline) void __fastcall dispose_mono_22050_16_voice_004f1650(WaveVoice* voice) {
    static_cast<volatile WaveVoice*>(voice)->table = mono_22050_16_voice_table_006f3aa0;
    dispose_pcm_voice_004edbd0(voice);
}

// Main 004F1960..004F197F reads the delete flag after the disposal callback.
__declspec(noinline) WaveVoice* __fastcall destroy_mono_22050_16_voice_004f1960(WaveVoice* voice, void*, std::uint8_t) {
    dispose_mono_22050_16_voice_004f1650(voice);
    const auto* flag = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    if ((*flag & 1u) != 0) free_wave_voice_004f1730(voice, 0x2E);
    return voice;
}

}
#pragma runtime_checks("", restore)
