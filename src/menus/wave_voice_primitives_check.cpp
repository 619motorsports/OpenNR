#include "wave_voice_methods.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_wave_voice_primitives() {
    assert(voice_unit_004ecee0(nullptr) == 1.0f);
    assert(!voice_false_004ecef0(nullptr));
    assert(voice_true_004ecf00(nullptr));
    assert(pcm_one_004ee140(nullptr) == 1);
    assert(pcm_one_004ee150(nullptr) == 1);
    WaveVoice voice;
    std::memset(&voice, 0xA5, sizeof(voice));
    WaveBlock input{7, 15};
    voice.input.block = &input;
    const WaveVoice before = voice;
    reset_pcm_cursor_004edc60(&voice);
    assert(voice.data == reinterpret_cast<std::uint8_t*>(&input) + 8);
    assert(voice.cursor == voice.data && voice.unknown_28 == 0);
    assert(input.references == 7 && input.size == 15);
    const auto* old_bytes = reinterpret_cast<const std::uint8_t*>(&before);
    const auto* new_bytes = reinterpret_cast<const std::uint8_t*>(&voice);
    for (unsigned i = 0; i < sizeof(voice); ++i)
        if ((i < 0x14 || i >= 0x1C) && i != 0x28) assert(old_bytes[i] == new_bytes[i]);
    voice.input.block = nullptr;
    reset_pcm_cursor_004edc60(&voice);
    assert(reinterpret_cast<std::uintptr_t>(voice.data) == 8 && voice.cursor == voice.data);
}

}
