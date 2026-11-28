#include "wave_compressed_playback.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr2003::menus {

std::int32_t __fastcall compressed_voice_length_004f10c0(WaveVoice* voice) {
    if (voice->argument_2d) return -1;
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    return state ? static_cast<std::int32_t>(state->pcm_total_low) : 0;
}

// 004F11E0 returns the extended quotient in ST0 under the native float symbol.
long double __fastcall compressed_voice_position_x87(WaveVoice*)
    __asm__("?compressed_voice_position_004f11e0@menus@nr2003@@YIMPAUWaveVoice@12@@Z");

long double __fastcall compressed_voice_position_x87(WaveVoice* voice) {
    const auto* const state = reinterpret_cast<const volatile CompressedWaveState*>(voice->unknown_20);
    if (!state) return 0.0L;
    auto bytes = static_cast<long double>(state->output_bytes);
    const auto denominator = static_cast<std::int32_t>(state->pcm_total_low * 2u - 2u);
    __asm__ volatile("fidivl %1" : "+t"(bytes) : "m"(denominator));
    return bytes;
}

}
