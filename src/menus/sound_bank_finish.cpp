#include "sound_bank_playback_control.h"

namespace nr2003 {
namespace {
using menus::SoundBankResource;
using menus::SoundSample;
using menus::WaveVoice;

template<auto Clock, auto Transition>
std::uint32_t finish_sound_bank_voice(SoundBankResource* resource, std::uint32_t value) {
    auto* parent = resource->parent;
    if (!parent) return 0;
    const auto mode = *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(parent) + 0x1C);
    if (mode == 2) {
        auto* bank = resource->bank;
        auto remaining = static_cast<volatile std::int32_t&>(bank->sample_count);
        auto voices = reinterpret_cast<std::uintptr_t>(resource->voices);
        auto samples = reinterpret_cast<std::uintptr_t>(bank->ordered_samples);
        while (remaining > 0) {
            auto* voice = *reinterpret_cast<WaveVoice* volatile*>(voices);
            if (voice) {
                auto* sample = *reinterpret_cast<SoundSample* volatile*>(samples);
                if (static_cast<volatile std::uint32_t&>(sample->value_a4) == 0) {
                    using Finish = std::uint32_t (__thiscall*)(WaveVoice*, std::uint32_t);
                    auto* table = voice->table;
                    reinterpret_cast<Finish>(table[4])(voice, value);
                }
            }
            voices += 4;
            samples += 4;
            --remaining;
        }
        return value;
    }
    if (mode != 0 && mode != 1) return value;
    const auto group = 4u * mode;
    auto first_count = static_cast<std::int32_t>(resource->values_7a0[group + 1]);
    if (first_count == 0) return value;
    auto remaining = static_cast<std::int32_t>(resource->values_7a0[group + 3]);
    bool matched = false;
    if (remaining > 0) {
        auto cursor = resource->values_7a0[group + 2];
        do {
            auto* sample = *reinterpret_cast<SoundSample* volatile*>(cursor);
            const auto index = static_cast<volatile std::uint32_t&>(sample->index);
            auto* voice = *reinterpret_cast<WaveVoice* volatile*>(reinterpret_cast<std::uintptr_t>(resource) + 0x610u + 4u * index);
            if (voice) {
                using Finish = std::uint32_t (__thiscall*)(WaveVoice*, std::uint32_t);
                auto* table = voice->table;
                if (reinterpret_cast<Finish>(table[4])(voice, value) == value) matched = true;
            }
            cursor += 4;
        } while (--remaining);
    }
    if (mode == 1) first_count = static_cast<std::int32_t>(resource->values_7a0[group + 1]);
    if (first_count > 0) {
        auto cursor = resource->values_7a0[group];
        do {
            auto* sample = *reinterpret_cast<SoundSample* volatile*>(cursor);
            const auto index = static_cast<volatile std::uint32_t&>(sample->index);
            auto* voice = *reinterpret_cast<WaveVoice* volatile*>(reinterpret_cast<std::uintptr_t>(resource) + 0x610u + 4u * index);
            if (voice) {
                using Finish = std::uint32_t (__thiscall*)(WaveVoice*, std::uint32_t);
                auto* table = voice->table;
                if (reinterpret_cast<Finish>(table[4])(voice, value) == value) matched = true;
            }
            cursor += 4;
        } while (--first_count);
    }
    if (matched || !resource->owns_parent) return value;
    if (mode == 0) resource->flag = 0;
    Transition(parent, nullptr, mode == 0 ? 2u : 3u, Clock());
    return value;
}

}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {
std::uint32_t __fastcall finish_sound_bank_voice_004ebe10(SoundBankResource* resource, void*, std::uint32_t value) {
    return finish_sound_bank_voice<sound_bank_time_004eebf0, transition_sound_bank_parent_004f02d0>(resource, value);
}
}

#else
namespace server {
std::uint32_t __fastcall finish_sound_bank_voice_004eb920(SoundBankResource* resource, void*, std::uint32_t value) {
    return finish_sound_bank_voice<sound_bank_time_004ee700, transition_sound_bank_parent_004efde0>(resource, value);
}
}
#endif
}
