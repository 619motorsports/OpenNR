#include "wave_compressed_playback.h"
#include "core/x87_integer.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003::menus {

std::uint32_t __fastcall read_compressed_voice_004f1120(
    WaveVoice* voice, void*, void* output, std::uint32_t frames, std::uint32_t) {
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    return state ? read_compressed_decoder_004f0f10(state, nullptr, output, frames) >> 1 : 0;
}

std::uint32_t __fastcall skip_compressed_voice_004f1140(WaveVoice* voice, void*, std::uint32_t count) {
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    if (!state) return 0;
    auto position = state->output_bytes + count;
    if (voice->argument_2d) position %= state->pcm_total_low;
    else if (position >= state->pcm_total_low) {
        position = state->pcm_total_low;
        count = state->pcm_total_low - state->output_bytes;
    }
    seek_compressed_decoder_004f0ed0(state, nullptr, position);
    return count;
}

// 004F11A0 multiplies by the fraction without a float store.
void __fastcall seek_compressed_voice_004f11a0(WaveVoice* voice, void*, float fraction) {
    auto* const state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    if (!state) return;
    const auto last_frame = static_cast<const volatile CompressedWaveState*>(state)->pcm_total_low - 1;
    auto sample = static_cast<long double>(last_frame);
    __asm__ volatile("fmuls %1" : "+t"(sample) : "m"(fraction));
    const auto frame = static_cast<std::uint32_t>(core::binding_truncate_integer(sample));
    seek_compressed_decoder_004f0ed0(state, nullptr, frame);
}

}
