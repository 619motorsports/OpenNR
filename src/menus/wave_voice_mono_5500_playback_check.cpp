#include "wave_voice_mono_5500.h"

#include <cassert>
#include <cmath>
#include <cstring>
#include <initializer_list>
#include <xmmintrin.h>

namespace nr2003::menus {

void check_wave_voice_mono_5500_playback() {
    alignas(4) std::uint32_t saved_state[27];
    const auto saved_mxcsr = _mm_getcsr();
    __asm { fnsave saved_state }
    struct Samples { WaveBlock block; std::uint8_t data[3]; std::uint8_t guard; };
    static_assert(offsetof(Samples, data) == 8);
    Samples samples{{7, 3}, {0, 0x80, 0xFF}, 0x4A};
    WaveVoice voice{}, skipped{};
    voice.input.block = skipped.input.block = &samples.block;
    std::uint16_t output[30];
    const std::uint16_t expected[] = {0x8000, 0, 0x7F00};
    for (const auto looping : {0, 1}) {
        voice.argument_2d = skipped.argument_2d = static_cast<std::uint8_t>(looping);
        assert(mono_5500_voice_length_004f1de0(&voice) == (looping ? -1 : 12));
        for (const std::uint32_t count : {0U, 1U, 3U, 4U, 11U, 12U, 13U, 25U, 26U}) {
            reset_pcm_cursor_004edc60(&voice);
            reset_pcm_cursor_004edc60(&skipped);
            for (auto& sample : output) sample = 0xC0DE;
            const auto read = read_mono_5500_voice_004f1e00(&voice, nullptr, output, count, 0xDEADBEEF);
            const auto consumed = skip_mono_5500_voice_004f1f50(&skipped, nullptr, count);
            assert(read == (looping || count < 12 ? count : 12));
            assert(read == consumed && voice.data == skipped.data && voice.unknown_28 == skipped.unknown_28);
            for (std::uint32_t index = 0; index != read; ++index) assert(output[index] == expected[(index / 4) % 3]);
            assert(output[read] == 0xC0DE && output[29] == 0xC0DE);
            assert(voice.cursor == samples.data);
        }
    }
    reset_pcm_cursor_004edc60(&voice);
    voice.unknown_28 = 0xFF;
    assert(read_mono_5500_voice_004f1e00(&voice, nullptr, output, 1, 0) == 1);
    assert(voice.unknown_28 == 0 && voice.data == samples.data && output[0] == 0x8000);
    reset_pcm_cursor_004edc60(&skipped);
    skipped.unknown_28 = 0xFF;
    assert(skip_mono_5500_voice_004f1f50(&skipped, nullptr, 1) == 1);
    assert(skipped.unknown_28 == 0 && skipped.data == samples.data);
    reset_pcm_cursor_004edc60(&voice);
    voice.unknown_28 = 2;
    assert(read_mono_5500_voice_004f1e00(&voice, nullptr,
        reinterpret_cast<std::uint16_t*>(&voice.unknown_28), 1, 0) == 1);
    assert(voice.unknown_28 == 3 && (voice.unknown_29 & 0xFF) == 0x80 && voice.data == samples.data);
    struct Alias { WaveVoice voice; std::uint8_t extra[24]; } alias{};
    alias.voice.input.block = &samples.block;
    reset_pcm_cursor_004edc60(&alias.voice);
    alias.voice.data = samples.data + 3;
    alias.voice.argument_2d = 1;
    assert(read_mono_5500_voice_004f1e00(&alias.voice, nullptr,
        reinterpret_cast<std::uint16_t*>(&alias.voice.unknown_28), 12, 0) == 12);
    assert(alias.voice.unknown_28 == 0 && alias.voice.data == samples.data);
    Samples alias_samples{{7, 3}, {0xFF, 0, 1}, 0};
    voice.input.block = &alias_samples.block;
    reset_pcm_cursor_004edc60(&voice);
    auto* alias_output = reinterpret_cast<std::uint16_t*>(alias_samples.data);
    assert(read_mono_5500_voice_004f1e00(&voice, nullptr, alias_output, 2, 0) == 2);
    assert(alias_output[0] == 0x7F00 && alias_output[1] == 0x8000);
    voice.input.block = &samples.block;
    for (const std::uint16_t control : {std::uint16_t(0x027F), std::uint16_t(0x037F), std::uint16_t(0x0A7F)}) {
        __asm { fldcw control }
        _mm_setcsr((saved_mxcsr & ~0xE040U) | 0x2000U);
        reset_pcm_cursor_004edc60(&voice);
        voice.unknown_28 = 3;
        seek_mono_5500_voice_004f2010(&voice, nullptr, 0);
        assert(reinterpret_cast<std::uintptr_t>(voice.data) == reinterpret_cast<std::uintptr_t>(samples.data) - 1);
        assert(voice.unknown_28 == 3);
        seek_mono_5500_voice_004f2010(&voice, nullptr, 0.5f);
        assert(voice.data == samples.data);
        assert(mono_5500_voice_position_004f2050(&voice) == 0);
        seek_mono_5500_voice_004f2010(&voice, nullptr, 1);
        assert(voice.data == samples.data + 2);
        assert(std::fabs(mono_5500_voice_position_004f2050(&voice) - 2.0f / 3.0f) < 0.000001f);
        std::uint16_t current_control;
        __asm { fnstcw current_control }
        assert(current_control == control);
    }
    WaveVoice empty{};
    reset_pcm_cursor_004edc60(&empty);
    empty.argument_2d = 1;
    assert(read_mono_5500_voice_004f1e00(&empty, nullptr, output, 2, 0) == 0);
    assert(skip_mono_5500_voice_004f1f50(&empty, nullptr, 2) == 0);
    assert(mono_5500_voice_length_004f1de0(&empty) == -1);
    empty.argument_2d = 0;
    assert(mono_5500_voice_length_004f1de0(&empty) == 0);
    voice.argument_2d = 0;
    samples.block.size = 0x40000001;
    assert(mono_5500_voice_length_004f1de0(&voice) == 4);
    assert(samples.guard == 0x4A && samples.block.references == 7);
    __asm { frstor saved_state }
    _mm_setcsr(saved_mxcsr);
}

}
