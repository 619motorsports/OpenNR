#include "wave_voice_mono_22050.h"

#include <cassert>
#include <cmath>
#include <cstring>

namespace nr2003::menus {

void check_wave_voice_mono_22050_playback() {
    struct Samples { WaveBlock block; std::uint8_t data[3]; std::uint8_t guard; };
    static_assert(offsetof(Samples, data) == 8);
    Samples samples{{7, 3}, {0, 0x80, 0xFF}, 0x4A};
    WaveVoice voice{};
    voice.input.block = &samples.block;
    reset_pcm_cursor_004edc60(&voice);
    std::uint16_t output[10];
    for (auto& sample : output) sample = 0xC0DE;
    assert(read_mono_22050_voice_004f1ac0(&voice, nullptr, output, 0, 0xDEADBEEF) == 0);
    assert(voice.data == samples.data && output[0] == 0xC0DE);
    assert(read_mono_22050_voice_004f1ac0(&voice, nullptr, output, 8, 0xDEADBEEF) == 3);
    const std::uint16_t expected[] = {0x8000, 0, 0x7F00};
    assert(std::memcmp(output, expected, sizeof(expected)) == 0);
    assert(output[3] == 0xC0DE && output[9] == 0xC0DE);
    assert(voice.data == samples.data + 3 && voice.cursor == samples.data);
    assert(read_mono_22050_voice_004f1ac0(&voice, nullptr, output, 1, 0) == 0);
    reset_pcm_cursor_004edc60(&voice);
    assert(read_mono_22050_voice_004f1ac0(&voice, nullptr, output, 1, 0) == 1);
    assert(skip_mono_22050_voice_004f1ba0(&voice, nullptr, 99) == 2);
    assert(voice.data == samples.data + 3);
    reset_pcm_cursor_004edc60(&voice);
    assert(skip_mono_22050_voice_004f1ba0(&voice, nullptr, 2) == 2);
    assert(read_mono_22050_voice_004f1ac0(&voice, nullptr, output, 1, 0) == 1);
    assert(output[0] == 0x7F00);
    voice.argument_2d = 1;
    reset_pcm_cursor_004edc60(&voice);
    assert(read_mono_22050_voice_004f1ac0(&voice, nullptr, output, 8, 0) == 8);
    for (std::size_t i = 0; i < 8; ++i) assert(output[i] == expected[i % 3]);
    assert(voice.data == samples.data + 2 && output[9] == 0xC0DE);
    reset_pcm_cursor_004edc60(&voice);
    assert(skip_mono_22050_voice_004f1ba0(&voice, nullptr, 9) == 9);
    assert(voice.data == samples.data);
    assert(skip_mono_22050_voice_004f1ba0(&voice, nullptr, 4) == 4);
    assert(voice.data == samples.data + 1);
    assert(read_mono_22050_voice_004f1ac0(&voice, nullptr, output, 2, 0) == 2);
    assert(output[0] == 0 && output[1] == 0x7F00 && voice.data == samples.data + 3);
    assert(read_mono_22050_voice_004f1ac0(&voice, nullptr, output, 1, 0) == 1);
    assert(output[0] == 0x8000 && voice.data == samples.data + 1);
    reset_pcm_cursor_004edc60(&voice);
    assert(mono_22050_voice_position_004f1c60(&voice) == 0.0f);
    seek_mono_22050_voice_004f1c20(&voice, nullptr, 0.0f);
    assert(reinterpret_cast<std::uintptr_t>(voice.data) == reinterpret_cast<std::uintptr_t>(samples.data) - 1);
    assert(std::fabs(mono_22050_voice_position_004f1c60(&voice) + 1.0f / 3.0f) < 0.000001f);
    seek_mono_22050_voice_004f1c20(&voice, nullptr, 0.5f);
    assert(voice.data == samples.data);
    seek_mono_22050_voice_004f1c20(&voice, nullptr, 1.0f);
    assert(voice.data == samples.data + 2);
    assert(std::fabs(mono_22050_voice_position_004f1c60(&voice) - 2.0f / 3.0f) < 0.000001f);
    WaveVoice empty{};
    reset_pcm_cursor_004edc60(&empty);
    assert(read_mono_22050_voice_004f1ac0(&empty, nullptr, output, 2, 0) == 0);
    assert(skip_mono_22050_voice_004f1ba0(&empty, nullptr, 2) == 0);
    empty.argument_2d = 1;
    assert(read_mono_22050_voice_004f1ac0(&empty, nullptr, output, 2, 0) == 0);
    assert(samples.guard == 0x4A && samples.block.references == 7);
}

}
