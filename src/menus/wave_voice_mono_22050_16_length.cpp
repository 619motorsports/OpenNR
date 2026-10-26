#include "wave_voice_mono_22050_16.h"

namespace nr2003::menus {

// Main 004F16E0..004F1702 halves the signed byte count toward zero.
__declspec(noinline) std::int32_t __fastcall mono_22050_16_voice_length_004f16e0(WaveVoice* voice) {
    const volatile auto* state = voice;
    if (state->argument_2d != 0) return -1;
    const volatile auto* block = state->input.block;
    return block ? block->size / 2 : 0;
}

}
