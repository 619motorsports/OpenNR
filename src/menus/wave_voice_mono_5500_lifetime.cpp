#include "wave_voice_mono_5500.h"

namespace nr2003::menus {

void __fastcall dispose_mono_5500_voice_004f1d10(WaveVoice* voice) {
    voice->table = const_cast<void**>(mono_5500_voice_table_006f3b08);
    dispose_pcm_voice_004edbd0(voice);
}

WaveVoice* __fastcall clone_mono_5500_voice_004f1d20(WaveVoice* voice) {
    auto* copy = allocate_wave_voice_004f1da0(0x2E);
    if (!copy) return nullptr;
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
    copy->table = const_cast<void**>(mono_5500_voice_table_006f3b08);
    return copy;
}

WaveVoice* __fastcall destroy_mono_5500_voice_004f2090(WaveVoice* voice, void*, std::uint8_t flags) {
    dispose_mono_5500_voice_004f1d10(voice);
    if (flags & 1) free_wave_voice_004f1dc0(voice, 0x2E);
    return voice;
}

}
