#include "wave_compressed_lifetime.h"

namespace nr2003::menus {

CompressedWaveState* __fastcall compressed_voice_state_004ed680(WaveVoice* voice) {
    return reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
}

void __fastcall rebuild_compressed_voice_state_004ed690(WaveVoice* voice, void*, WaveVoice* source) {
    if (!compressed_voice_state_004ed680(source)) return;
    std::uint32_t rate = 0;
    std::uint32_t channels = 0;
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    if (state) {
        auto* block = state->input.block;
        if (block && --block->references == 0) mem_free_005cfccc(block);
        state->input.block = nullptr;
        free_compressed_state_004f0da0(state, 0x2ED);
    }
    state = allocate_compressed_state_004f0d80(0x2ED);
    if (state) state = initialize_compressed_state_004f0d60(state);
    voice->unknown_20 = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(state));
    if (!state) return;
    WaveBuffer input{compressed_voice_state_004ed680(source)->input.block};
    if (input.block) ++input.block->references;
    read_compressed_wave_004edd70(&input, state, reinterpret_cast<std::uint16_t*>(&channels), &rate);
    auto* block = input.block;
    if (block && --block->references == 0) mem_free_005cfccc(block);
}

WaveVoice* __fastcall clone_compressed_voice_004f1020(WaveVoice* voice) {
    auto* copy = allocate_wave_voice_004f10e0(0x2E);
    if (copy) {
        const float scale = voice->scale;
        copy->argument_04 = voice->argument_04;
        copy->root_scale = voice->root_scale;
        auto* block = voice->input.block;
        copy->scale = scale;
        copy->table = wave_voice_table_006f3938;
        copy->input.block = block;
        if (block) ++block->references;
        copy->data = voice->data;
        copy->cursor = voice->cursor;
        copy->unknown_1c = voice->unknown_1c;
        copy->unknown_20 = voice->unknown_20;
        copy->unknown_24 = voice->unknown_24;
        copy->unknown_28 = voice->unknown_28;
        copy->unknown_29 = voice->unknown_29;
        copy->unknown_2b = voice->unknown_2b;
        copy->argument_2d = voice->argument_2d;
        copy->table = const_cast<void**>(compressed_voice_table_006f3a38);
    }
    // Preserve the original unchecked store even when allocation returns null.
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(copy) + 0x20) = 0;
    rebuild_compressed_voice_state_004ed690(copy, nullptr, voice);
    return copy;
}

}
