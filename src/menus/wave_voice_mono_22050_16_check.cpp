#include "wave_voice_mono_22050_16.h"

#include <cassert>
#include <cstring>
#include <limits>

namespace nr2003::menus {

void check_wave_voice_mono_22050_16_length() {
    WaveBlock block{7, 0};
    WaveVoice voice{};
    voice.input.block = &block;
    const WaveVoice saved = voice;
    const std::int32_t counts[] = {0, 1, 2, 3, 4, 5, -1, -2, -3, -4, -5,
        (std::numeric_limits<std::int32_t>::min)(), (std::numeric_limits<std::int32_t>::max)()};
    for (auto bytes : counts) {
        block.size = bytes;
        assert(mono_22050_16_voice_length_004f16e0(&voice) == bytes / 2);
        assert(std::memcmp(&voice, &saved, sizeof(voice)) == 0);
    }
    voice.argument_2d = 1;
    assert(mono_22050_16_voice_length_004f16e0(&voice) == -1);
    voice.input.block = nullptr;
    assert(mono_22050_16_voice_length_004f16e0(&voice) == -1);
    voice.argument_2d = 0;
    assert(mono_22050_16_voice_length_004f16e0(&voice) == 0);
    voice.argument_2d = 0xFF;
    assert(mono_22050_16_voice_length_004f16e0(&voice) == -1);
    assert(block.references == 7);
}

}
