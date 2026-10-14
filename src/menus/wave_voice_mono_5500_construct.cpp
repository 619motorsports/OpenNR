#include "wave_voice_mono_5500.h"

namespace nr2003::menus {

WaveVoice* __fastcall initialize_wave_voice_004f1cc0(
    WaveVoice* voice, void*, float scale, WaveBuffer input, std::int32_t argument) {
    WaveBuffer copy;
    copy_wave_buffer_004ee120(&copy, nullptr, &input);
    initialize_pcm_voice_004edb70(voice, nullptr, scale, copy, argument);
    voice->table = const_cast<void**>(mono_5500_voice_table_006f3b08);
    if (input.block && --input.block->references == 0) mem_free_005cfccc(input.block);
    return voice;
}

}
