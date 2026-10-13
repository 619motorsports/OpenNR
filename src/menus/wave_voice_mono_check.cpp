#include "wave_voice_methods.h"

#include <cassert>
#include <cmath>
#include <cstring>

namespace nr2003::menus {

void check_wave_voice_mono() {
    struct Samples { WaveBlock block; std::uint8_t data[3]; std::uint8_t guard; };
    static_assert(offsetof(Samples, data) == 8);
    Samples samples{{7, 3}, {0x00, 0x80, 0xFF}, 0x4A};
    WaveVoice object{};
    auto* voice = &object;
    voice->input.block = &samples.block;
    voice->data = samples.data;
    voice->cursor = samples.data + 1;

    assert(mono_voice_length_004f21d0(voice) == 6);
    std::uint16_t output[10];
    for (auto& sample : output) sample = 0xC0DE;
    assert(read_mono_voice_004f21f0(voice, nullptr, output, 8, 0xDEADBEEF) == 6);
    const std::uint16_t expected[] = {0x8000, 0x8000, 0, 0, 0x7F00, 0x7F00};
    assert(std::memcmp(output, expected, sizeof(expected)) == 0);
    assert(output[6] == 0xC0DE && output[9] == 0xC0DE);
    assert(voice->data == samples.data + 3 && voice->unknown_28 == 0);
    assert(read_mono_voice_004f21f0(voice, nullptr, output, 1, 0) == 0);
    reset_pcm_cursor_004edc60(voice);
    assert(read_mono_voice_004f21f0(voice, nullptr, output, 1, 0) == 1);
    assert(voice->data == samples.data && voice->unknown_28 == 1);
    assert(skip_mono_voice_004f2330(voice, nullptr, 99) == 5);
    assert(voice->data == samples.data + 3 && voice->unknown_28 == 0);

    voice->argument_2d = 1;
    assert(mono_voice_length_004f21d0(voice) == -1);
    reset_pcm_cursor_004edc60(voice);
    assert(read_mono_voice_004f21f0(voice, nullptr, output, 8, 0) == 8);
    assert(std::memcmp(output, expected, sizeof(expected)) == 0);
    assert(output[6] == 0x8000 && output[7] == 0x8000);
    assert(voice->data == samples.data + 1 && voice->unknown_28 == 0);
    reset_pcm_cursor_004edc60(voice);
    assert(skip_mono_voice_004f2330(voice, nullptr, 9) == 9);
    assert(voice->data == samples.data + 1 && voice->unknown_28 == 1);
    assert(read_mono_voice_004f21f0(voice, nullptr, output, 3, 0) == 3);
    assert(output[0] == 0 && output[1] == 0x7F00 && output[2] == 0x7F00);
    reset_pcm_cursor_004edc60(voice);
    assert(skip_mono_voice_004f2330(voice, nullptr, 12) == 12);
    assert(voice->data == samples.data && voice->unknown_28 == 0);

    assert(mono_voice_position_004f2430(voice) == 0.0f);
    voice->unknown_28 = 1;
    seek_mono_voice_004f23f0(voice, nullptr, 0.0f);
    assert(reinterpret_cast<std::uintptr_t>(voice->data) ==
        reinterpret_cast<std::uintptr_t>(samples.data) - 1 && voice->unknown_28 == 1);
    assert(std::fabs(mono_voice_position_004f2430(voice) + 1.0f / 3.0f) < 0.000001f);
    seek_mono_voice_004f23f0(voice, nullptr, 0.5f);
    assert(voice->data == samples.data);
    seek_mono_voice_004f23f0(voice, nullptr, 1.0f);
    assert(voice->data == samples.data + 2);
    assert(std::fabs(mono_voice_position_004f2430(voice) - 2.0f / 3.0f) < 0.000001f);

    WaveVoice empty{};
    reset_pcm_cursor_004edc60(&empty);
    assert(mono_voice_length_004f21d0(&empty) == 0);
    assert(read_mono_voice_004f21f0(&empty, nullptr, output, 2, 0) == 0);
    assert(skip_mono_voice_004f2330(&empty, nullptr, 2) == 0);
    empty.argument_2d = 1;
    assert(mono_voice_length_004f21d0(&empty) == -1);
    assert(read_mono_voice_004f21f0(&empty, nullptr, output, 2, 0) == 0);
    assert(skip_mono_voice_004f2330(&empty, nullptr, 2) == 0);
    assert(samples.guard == 0x4A);
    assert(samples.block.references == 7);
}

}
