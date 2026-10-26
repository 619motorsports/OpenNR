#include "wave_voice_mono_22050.h"

namespace nr2003::menus {

// Main 004F1AA0..004F1AB8 returns the signed byte count unchanged.
__declspec(noinline) std::int32_t __fastcall mono_22050_voice_length_004f1aa0(WaveVoice* voice) {
    const volatile auto* state = voice;
    if (state->argument_2d != 0) return -1;
    const volatile auto* block = state->input.block;
    return block ? block->size : 0;
}

}
