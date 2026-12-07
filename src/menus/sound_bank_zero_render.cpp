#include "../platform/msvc_alias.h"
#include "sound_bank_pcm.h"
#include <cstring>

NR_ASSERT_X87_80();

namespace nr2003 {

namespace {
using menus::SoundBankResource;
using menus::SoundSample;
using menus::WaveVoice;

using Active = std::uint8_t (__thiscall*)(WaveVoice*);
using Read = std::uint32_t (__thiscall*)(WaveVoice*, void*, std::uint32_t, std::uint32_t);
using Seek = std::uint32_t (__thiscall*)(WaveVoice*, std::uint32_t);
using Metric = long double (__thiscall*)(WaveVoice*);

void write_metric(WaveVoice* voice, void* const volatile* methods, float& result) {
    result = static_cast<float>(reinterpret_cast<Metric>(methods[7])(voice));
}

template<auto Copy, auto CopyStereoMono, auto CopyMonoStereo, auto Add, auto AddStereoMono, auto AddMonoStereo>
std::uint32_t render_sound_bank_zero(
    SoundBankResource* resource, unsigned char* scratch, void* output, std::uint32_t requested,
    std::uint8_t monoOutput, float gain, bool adding, float* metric) {
    if (!resource->values_7a0[1]) return 0;
    const auto* first = *reinterpret_cast<SoundSample* const*>(resource->values_7a0[0]);
    if (!resource->voices[first->index]) return 0;

    auto count = static_cast<std::int32_t>(resource->values_7a0[3]);
    if (count > 0) {
        auto* samples = reinterpret_cast<SoundSample* const*>(resource->values_7a0[2]);
        do {
            auto* voice = resource->voices[(*samples++)->index];
            reinterpret_cast<Seek>(voice->table[4])(voice, requested);
        } while (--count);
    }

    const bool audible = first->flag_b8 != 0;
    auto* voice = resource->voices[first->index];
    void* const volatile* methods = voice->table;
    const auto monoSource = reinterpret_cast<Active>(methods[9])(voice) == 0;
    const auto frames = reinterpret_cast<Read>(methods[3])(voice, scratch, requested, monoSource);
    const auto outputSamples = frames * (monoOutput ? 1u : 2u);
    if (!audible) {
        std::memset(output, 0, 2u * outputSamples);
        write_metric(voice, voice->table, *metric);
        return frames;
    }

    const auto sourceSamples = frames * (reinterpret_cast<Active>(voice->table[9])(voice) ? 2u : 1u);
    const auto length = static_cast<std::int32_t>(resource->values_790[1]);
    long double total = 0;
    for (std::int32_t i = 0; i < length; ++i)
        total += __builtin_bit_cast(float, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(resource->pending[i].state)));
    const float level = static_cast<float>((total > 1.0L ? 1.0L : total) * gain);

    if (reinterpret_cast<Active>(voice->table[9])(voice) == monoOutput) {
        if (monoOutput) {
            if (adding) AddStereoMono(output, scratch, frames, level);
            else CopyStereoMono(output, scratch, frames, level);
        } else {
            if (adding) AddMonoStereo(output, scratch, frames, level);
            else CopyMonoStereo(output, scratch, frames, level);
        }
    } else if (adding) {
        Add(output, scratch, outputSamples, level);
    } else if (static_cast<double>(level) > 0.9999) {
        const auto* const metricTable = voice->table;
        std::memcpy(output, scratch, 2u * sourceSamples);
        write_metric(voice, metricTable, *metric);
        return frames;
    } else {
        Copy(output, scratch, outputSamples, level);
    }
    write_metric(voice, voice->table, *metric);
    return frames;
}
}

#if !defined(NR2003_SERVER_AUDIO)
namespace core { extern unsigned char main_zero_state_00761000[0x84f000]; }

namespace menus {
std::uint32_t __fastcall render_sound_bank_zero_004ec640(
    SoundBankResource* resource, void*, void* output, std::uint32_t frames, std::uint32_t options,
    float gain, std::uint32_t adding, float* metric) {
    auto* scratch = core::main_zero_state_00761000 + (0x00a4b7b0 - 0x00761000);
    return render_sound_bank_zero<copy_sound_pcm_004eb960, copy_sound_pcm_stereo_mono_004eba10,
        copy_sound_pcm_mono_stereo_004ebae0, add_sound_pcm_004ebb30, add_sound_pcm_stereo_mono_004ebc40,
        add_sound_pcm_mono_stereo_004ebdc0>(resource, scratch, output, frames,
            static_cast<std::uint8_t>(options), gain, static_cast<std::uint8_t>(adding) != 0, metric);
}
}

#else
namespace server {
extern unsigned char server_zero_state_00760000[0x84f000];

std::uint32_t __fastcall render_sound_bank_zero_004ec150(
    menus::SoundBankResource* resource, void*, void* output, std::uint32_t frames, std::uint32_t options,
    float gain, std::uint32_t adding, float* metric) {
    auto* scratch = server_zero_state_00760000 + (0x00a4a820 - 0x00760000);
    return render_sound_bank_zero<copy_sound_pcm_004eb470, copy_sound_pcm_stereo_mono_004eb520,
        copy_sound_pcm_mono_stereo_004eb5f0, add_sound_pcm_004eb640, add_sound_pcm_stereo_mono_004eb750,
        add_sound_pcm_mono_stereo_004eb8d0>(resource, scratch, output, frames,
            static_cast<std::uint8_t>(options), gain, static_cast<std::uint8_t>(adding) != 0, metric);
}
}
#endif
}
