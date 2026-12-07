#include "../platform/msvc_alias.h"
#include "sound_bank_pcm.h"
#include <cstring>

NR_ASSERT_X87_80();

namespace nr2003 {

namespace {
using menus::SoundBankResource;
using menus::SoundSample;
using menus::WaveVoice;

using Render = std::uint32_t (__thiscall*)(SoundBankResource*, void*, std::uint32_t,
    std::uint32_t, float, std::uint32_t, float*);
using Format = std::uint8_t (__thiscall*)(WaveVoice*);
using Read = std::uint32_t (__thiscall*)(WaveVoice*, void*, std::uint32_t, std::uint32_t);
using Seek = std::uint32_t (__thiscall*)(WaveVoice*, std::uint32_t);

template<auto Clock, auto Transition>
std::uint32_t mix_zero_phase(
    SoundBankResource* resource, void* output, std::uint32_t requested, std::uint32_t options) {
    float metric = 0.0f;
    auto render = reinterpret_cast<Render>(resource->table[14]);
    const auto frames = render(resource, output, requested, options, 1.0f, 0, &metric);
    auto* parent = resource->parent;
    if (parent && resource->owns_parent) {
        const bool pastThreshold = metric > 0.6f;
        if (frames < requested || pastThreshold) {
            resource->flag = pastThreshold;
            Transition(parent, nullptr, 2, Clock());
        }
    }
    return frames;
}

template<auto Clock, auto Transition, auto Copy, auto Downmix, auto Upmix>
std::uint32_t mix_one_phase(SoundBankResource* resource, unsigned char* scratch, void* output,
    std::uint32_t requested, std::uint8_t monoOutput) {
    if (!resource->values_7a0[5]) return 0;
    const auto* first = *reinterpret_cast<SoundSample* const*>(resource->values_7a0[4]);
    if (!resource->voices[first->index]) return 0;

    auto count = static_cast<std::int32_t>(resource->values_7a0[7]);
    if (count > 0) {
        auto* samples = reinterpret_cast<SoundSample* const*>(resource->values_7a0[6]);
        do {
            auto* voice = resource->voices[(*samples++)->index];
            reinterpret_cast<Seek>(voice->table[4])(voice, requested);
        } while (--count);
    }

    const auto outputChannels = monoOutput ? 1u : 2u;
    if (!first->flag_b8) {
        std::memset(output, 0, 2u * requested * outputChannels);
        return requested;
    }

    auto* voice = resource->voices[first->index];
    void* const volatile* methods = voice->table;
    const auto monoSource = reinterpret_cast<Format>(methods[9])(voice) == 0;
    const auto frames = reinterpret_cast<Read>(methods[3])(voice, scratch, requested, monoSource);
    const auto sourceChannels = reinterpret_cast<Format>(voice->table[9])(voice) ? 2u : 1u;

    const auto length = static_cast<std::int32_t>(resource->values_790[1]);
    long double total = 0.0L;
    for (std::int32_t i = 0; i < length; ++i)
        total += __builtin_bit_cast(float, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(resource->pending[i].state)));
    float level = static_cast<float>(total);
    if (total > 1.0L) level = 1.0f;

    if (reinterpret_cast<Format>(voice->table[9])(voice) == monoOutput) {
        // Unlike the zero phase, channel conversions use the source sample count.
        if (monoOutput) Downmix(output, scratch, frames * sourceChannels, level);
        else Upmix(output, scratch, frames * sourceChannels, level);
    } else if (static_cast<double>(level) > 0.9999) {
        std::memcpy(output, scratch, 2u * frames * sourceChannels);
    } else {
        Copy(output, scratch, frames * outputChannels, level);
    }

    if (frames < requested) {
        auto* parent = resource->parent;
        if (parent && resource->owns_parent) Transition(parent, nullptr, 3, Clock());
    }
    return frames;
}
}

#if !defined(NR2003_SERVER_AUDIO)
namespace core { extern unsigned char main_zero_state_00761000[0x84f000]; }

namespace menus {
std::uint32_t __fastcall mix_sound_bank_zero_phase_004ec8d0(
    SoundBankResource* resource, void*, void* output, std::uint32_t frames, std::uint32_t options) {
    return mix_zero_phase<sound_bank_time_004eebf0, transition_sound_bank_parent_004f02d0>(
        resource, output, frames, options);
}

std::uint32_t __fastcall mix_sound_bank_one_phase_004ec970(
    SoundBankResource* resource, void*, void* output, std::uint32_t frames, std::uint32_t options) {
    auto* scratch = core::main_zero_state_00761000 + (0x009a3790 - 0x00761000);
    return mix_one_phase<sound_bank_time_004eebf0, transition_sound_bank_parent_004f02d0,
        copy_sound_pcm_004eb960, copy_sound_pcm_stereo_mono_004eba10, copy_sound_pcm_mono_stereo_004ebae0>(
            resource, scratch, output, frames, static_cast<std::uint8_t>(options));
}
}

#else
namespace server {
extern unsigned char server_zero_state_00760000[0x84f000];

std::uint32_t __fastcall mix_sound_bank_zero_phase_004ec3e0(
    menus::SoundBankResource* resource, void*, void* output, std::uint32_t frames, std::uint32_t options) {
    return mix_zero_phase<sound_bank_time_004ee700, transition_sound_bank_parent_004efde0>(
        resource, output, frames, options);
}

std::uint32_t __fastcall mix_sound_bank_one_phase_004ec480(
    menus::SoundBankResource* resource, void*, void* output, std::uint32_t frames, std::uint32_t options) {
    auto* scratch = server_zero_state_00760000 + (0x009a2800 - 0x00760000);
    return mix_one_phase<sound_bank_time_004ee700, transition_sound_bank_parent_004efde0,
        copy_sound_pcm_004eb470, copy_sound_pcm_stereo_mono_004eb520, copy_sound_pcm_mono_stereo_004eb5f0>(
            resource, scratch, output, frames, static_cast<std::uint8_t>(options));
}
}
#endif
}
