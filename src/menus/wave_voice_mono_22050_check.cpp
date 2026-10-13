#include "wave_voice_mono_22050.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_wave_voice_mono_22050_length() {
    WaveBlock block{7, 3};
    WaveVoice voice{};
    voice.input.block = &block;
    WaveVoice saved = voice;
    assert(mono_22050_voice_length_004f1aa0(&voice) == 3);
    assert(std::memcmp(&voice, &saved, sizeof(voice)) == 0);
    block.size = -3;
    assert(mono_22050_voice_length_004f1aa0(&voice) == -3);
    block.size = 0;
    assert(mono_22050_voice_length_004f1aa0(&voice) == 0);
    voice.argument_2d = 1;
    assert(mono_22050_voice_length_004f1aa0(&voice) == -1);
    voice.input.block = nullptr;
    assert(mono_22050_voice_length_004f1aa0(&voice) == -1);
    voice.argument_2d = 0;
    assert(mono_22050_voice_length_004f1aa0(&voice) == 0);
    voice.argument_2d = 0xFF;
    assert(mono_22050_voice_length_004f1aa0(&voice) == -1);
    assert(block.references == 7);
}

}
