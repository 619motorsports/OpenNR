#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "sound_bank_pcm.h"
#include <intrin.h>

namespace nr2003 {

namespace {
using menus::SoundBankPending;
using menus::SoundBankResource;
using menus::SoundSample;
using menus::WaveVoice;
using Word = std::uint32_t;
using SampleList = SoundSample* const volatile*;
using VoiceTable = void* const volatile*;
using Skip = Word (__thiscall*)(WaveVoice*, Word);
using Read = Word (__thiscall*)(WaveVoice*, void*, Word, Word);
using Pcm = void (__cdecl*)(void*, const void*, Word, float);

struct MixerConstants {
    Word zero, one, fadeStart, fadeScale;
    std::uint64_t quietChannel;
};

// Both images store the same constant words at different addresses.
constexpr MixerConstants mixerConstants{0, 0x3f800000, 0x3f19999a, 0x40200001,
    0x3f50624dd2f1a9fc};

#if defined(NR2003_SERVER_AUDIO)
constexpr std::uint64_t quietGain = 0x3f1a36e2eb1c432d;
#else
constexpr const auto& quietGain = menus::sound_bank_mix_threshold_006ef6d8;
#endif

VoiceTable voice_table(WaveVoice* voice) {
    return static_cast<volatile WaveVoice*>(voice)->table;
}

void skip_voice(WaveVoice* voice, Word frames) {
    reinterpret_cast<Skip>(voice_table(voice)[4])(voice, frames);
}

std::uint8_t source_format(WaveVoice* voice) {
    using Format = std::uint8_t (__thiscall*)(WaveVoice*);
    return reinterpret_cast<Format>(voice_table(voice)[9])(voice);
}

// Slot 3 comes from the table captured before slot 9, while its receiver is
// looked up again after slot 9.
template<bool First>
__declspec(noinline) void read_voice(SoundBankResource* resource, SampleList sample,
    Word index, void* scratch, Word frames) {
    auto* voice = resource->voices[index];
    const auto table = voice_table(voice);
    using Format = std::uint8_t (__thiscall*)(WaveVoice*);
    const Word optionWord = reinterpret_cast<Format>(table[9])(voice) == 0 ? 1u : 0u;
    auto* receiver = resource->voices[(*sample)->index];
    reinterpret_cast<Read>(table[3])(receiver, scratch, frames, optionWord);
}

// Pass the gain as its raw stack word so an x87 load cannot touch MMX state.
using RawPcm = void (__cdecl*)(void*, const void*, Word, Word);
void apply_pcm(Pcm method, void* output, const void* scratch, Word count, Word gainBits) {
    __builtin_bit_cast(RawPcm, method)(output, scratch, count, gainBits);
}

Word render_fade(SoundBankResource* resource, void* output, Word frames,
    Word options, Word gainBits, float* metric) {
    using Render = Word (__thiscall*)(SoundBankResource*, void*, Word, Word, Word, Word, float*);
    return reinterpret_cast<Render>(resource->table[14])(
        resource, output, frames, options, gainBits, 1, metric);
}

float float_from_word(Word bits) {
    return __builtin_bit_cast(float, bits);
}

double double_from_qword(std::uint64_t bits) {
    return __builtin_bit_cast(double, bits);
}

Word prepare_fade(SoundBankResource* resource, const MixerConstants& constants, long double& fadeGain) {
    fadeGain = static_cast<long double>(float_from_word(constants.one));
    if (!resource->flag) return 0;

    using QueryFade = long double (__thiscall*)(SoundBankResource*);
    long double value = (reinterpret_cast<QueryFade>(resource->table[13])(resource) -
        static_cast<long double>(float_from_word(constants.fadeStart))) *
        static_cast<long double>(float_from_word(constants.fadeScale));
    if (value <= static_cast<long double>(float_from_word(constants.zero))) {
        value = static_cast<long double>(float_from_word(constants.zero));
    } else if (value > static_cast<long double>(float_from_word(constants.one))) {
        value = static_cast<long double>(float_from_word(constants.one));
    }
    fadeGain = value;
    const auto complement = static_cast<float>(
        static_cast<long double>(float_from_word(constants.one)) - fadeGain);
    return __builtin_bit_cast(Word, complement);
}

void scale_pending_gain(SoundBankPending& pending, long double fadeGain) {
    const auto raw = nr::platform::ptr_to_u32(pending.state);
    const auto scaled = static_cast<float>(fadeGain * static_cast<long double>(float_from_word(raw)));
    pending.state = reinterpret_cast<void*>(__builtin_bit_cast(Word, scaled));
}

std::int32_t primary_count(const SoundBankResource* resource) {
    return static_cast<std::int32_t>(resource->values_790[1]);
}

template<class Gain, class Threshold>
bool above_threshold(const volatile Gain& gain, const Threshold& threshold) {
    NR_ASSERT_LAYOUT_32((sizeof(Gain) == 4 && sizeof(Threshold) == 8), "");
    Word rawGain = 0;
    if constexpr (std::is_pointer_v<Gain>) {
        rawGain = static_cast<Word>(reinterpret_cast<std::uintptr_t>(static_cast<Gain>(gain)));
    } else {
        rawGain = __builtin_bit_cast(Word, static_cast<Gain>(gain));
    }
    const std::uint64_t rawThreshold = __builtin_bit_cast(std::uint64_t, threshold);
    return static_cast<double>(float_from_word(rawGain)) > double_from_qword(rawThreshold);
}

bool audible(const SoundBankResource* resource, SampleList sample, const SoundBankPending& pending,
    const MixerConstants& constants, Word& index) {
    if (!above_threshold(pending.state, quietGain)) return false;
    const auto* entry = *sample;
    if (!entry->flag_b8) return false;
    index = entry->index;
    const auto& channel = resource->channels[index];
    return channel.enabled || above_threshold(channel.second_gain, constants.quietChannel);
}

void clear_pcm(void* output, Word bytes) {
    const auto dwords = bytes >> 2;
    auto* base = static_cast<unsigned char*>(output);
    __stosd(reinterpret_cast<unsigned long*>(base), 0, dwords);
    if (bytes & 2u) __stosw(reinterpret_cast<unsigned short*>(base + 4u * dwords), 0, 1);
}

template<bool First, Pcm Same, Pcm StereoMono, Pcm MonoStereo>
void mix_voice(SoundBankResource* resource, SampleList sample, SoundBankPending& pending,
    void* scratch, void* output, Word frames, std::uint8_t monoOutput, Word samplesPerFrame, Word index) {
    read_voice<First>(resource, sample, index, scratch, frames);
    const auto format = source_format(resource->voices[(*sample)->index]);
    const auto gain = nr::platform::ptr_to_u32(pending.state);
    if (format != monoOutput)
        apply_pcm(Same, output, scratch, frames * samplesPerFrame, gain);
    else if (monoOutput)
        apply_pcm(StereoMono, output, scratch, frames, gain);
    else
        apply_pcm(MonoStereo, output, scratch, frames, gain);
}

template<Pcm Copy, Pcm CopyStereoMono, Pcm CopyMonoStereo, Pcm Add, Pcm AddStereoMono, Pcm AddMonoStereo>
Word mix_primary(SoundBankResource* resource, void* output, Word frames, Word options,
    void* scratch, const MixerConstants& constants) {
    auto skipped = static_cast<std::int32_t>(resource->values_790[3]);
    if (skipped > 0) {
        auto skippedSamples = reinterpret_cast<SampleList>(resource->values_790[2]);
        do {
            if (auto* voice = resource->voices[(*skippedSamples++)->index])
                skip_voice(voice, frames);
        } while (--skipped);
    }

    long double fadeGain = 1.0L;
    const auto fade = prepare_fade(resource, constants, fadeGain);
    if (primary_count(resource) <= 0) {
        return 0;
    }

    void* savedGains[32];
    if (resource->flag) {
        std::int32_t i = 0;
        do {
            savedGains[i] = resource->pending[i].state;
            scale_pending_gain(resource->pending[i], fadeGain);
        } while (++i < primary_count(resource));
    }
    auto sample = reinterpret_cast<SampleList>(resource->values_790[0]);
    const auto* first = *sample;

    const auto monoOutput = static_cast<std::uint8_t>(options);
    const auto outputSamplesPerFrame = monoOutput ? 1u : 2u;
    auto* voice = first ? resource->voices[first->index] : nullptr;
    Word index;
    if (voice) {
        const auto samplesPerFrame = source_format(voice) ? 2u : 1u;
        if (audible(resource, sample, resource->pending[0], constants, index)) {
            mix_voice<true, Copy, CopyStereoMono, CopyMonoStereo>(resource, sample,
                resource->pending[0], scratch, output, frames, monoOutput, samplesPerFrame, index);
        } else {
            skip_voice(resource->voices[(*sample)->index], frames);
            clear_pcm(output, 2u * frames * outputSamplesPerFrame);
        }
    } else {
        clear_pcm(output, 2u * frames * outputSamplesPerFrame);
    }

    float metric;
    const auto count = primary_count(resource);
    for (std::int32_t i = 1; i < count; ++i) {
        ++sample;
        const auto* entry = *sample;
        if (!entry) continue;
        auto* next = resource->voices[entry->index];
        if (!next) continue;
        const auto samplesPerFrame = source_format(next) ? 2u : 1u;
        __builtin_memcpy(&metric, &samplesPerFrame, sizeof(metric));
        if (audible(resource, sample, resource->pending[i], constants, index))
            mix_voice<false, Add, AddStereoMono, AddMonoStereo>(resource, sample,
                resource->pending[i], scratch, output, frames, monoOutput, samplesPerFrame, index);
        else
            skip_voice(resource->voices[(*sample)->index], frames);
    }

    if (resource->flag) {
        if (primary_count(resource) > 0) {
            std::int32_t i = 0;
            do {
                resource->pending[i].state = savedGains[i];
            } while (++i < primary_count(resource));
        }
        if (render_fade(resource, output, frames, options, fade, &metric) < frames)
            resource->flag = 0;
    }
    return frames;
}
}

#if !defined(NR2003_SERVER_AUDIO)
namespace core { extern unsigned char main_zero_state_00761000[0x84f000]; }

namespace menus {
std::uint32_t __fastcall mix_sound_bank_primary_004eb4d0(
    SoundBankResource* resource, void*, void* output, Word frames, Word options) {
    return mix_primary<copy_sound_pcm_004eb960, copy_sound_pcm_stereo_mono_004eba10,
        copy_sound_pcm_mono_stereo_004ebae0, add_sound_pcm_004ebb30, add_sound_pcm_stereo_mono_004ebc40,
        add_sound_pcm_mono_stereo_004ebdc0>(resource, output, frames, options,
        core::main_zero_state_00761000 + (0x00997c10 - 0x00761000), mixerConstants);
}
}

#else
namespace server {
extern unsigned char server_zero_state_00760000[0x84f000];

std::uint32_t __fastcall mix_sound_bank_primary_004eafe0(
    SoundBankResource* resource, void*, void* output, Word frames, Word options) {
    return mix_primary<copy_sound_pcm_004eb470, copy_sound_pcm_stereo_mono_004eb520,
        copy_sound_pcm_mono_stereo_004eb5f0, add_sound_pcm_004eb640, add_sound_pcm_stereo_mono_004eb750,
        add_sound_pcm_mono_stereo_004eb8d0>(resource, output, frames, options,
        server_zero_state_00760000 + (0x00996c80 - 0x00760000), mixerConstants);
}
}
#endif
}
