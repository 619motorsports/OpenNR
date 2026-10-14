#include "wave_compressed_lifetime.h"

namespace nr2003::menus {

WaveBuffer* __fastcall initialize_empty_wave_buffer_004f1250(WaveBuffer* input) {
    input->block = nullptr;
    return input;
}

WaveVoice* __fastcall initialize_compressed_voice_004f0fa0(
    WaveVoice* voice, void*, float scale, std::int32_t argument, CompressedWaveState* state) {
    WaveBuffer input;
    initialize_empty_wave_buffer_004f1250(&input);
    initialize_pcm_voice_004edb70(voice, nullptr, scale, input, argument);
    voice->table = const_cast<void**>(compressed_voice_table_006f3a38);
    voice->unknown_20 = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(state));
    return voice;
}

void __fastcall dispose_compressed_voice_004f0fd0(WaveVoice* voice) {
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    voice->table = const_cast<void**>(compressed_voice_table_006f3a38);
    if (state) {
        auto* block = state->input.block;
        if (block && --block->references == 0) mem_free_005cfccc(block);
        state->input.block = nullptr;
        free_compressed_state_004f0da0(state, 0x2ED);
        voice->unknown_20 = 0;
    }
    dispose_pcm_voice_004edbd0(voice);
}

WaveVoice* __fastcall destroy_compressed_voice_004f1230(WaveVoice* voice, void*, std::uint8_t flags) {
    dispose_compressed_voice_004f0fd0(voice);
    if (flags & 1) free_wave_voice_004f1100(voice, 0x2E);
    return voice;
}

}
