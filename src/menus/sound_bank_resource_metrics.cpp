#include "../platform/msvc_alias.h"
#include "sound_bank_resource.h"
#include <cstring>

NR_ASSERT_X87_80();

namespace nr2003 {
namespace {
using menus::SoundBankResource;
using menus::SoundSample;
using menus::WaveVoice;

float voice_metric(WaveVoice* voice) {
    using Metric = float (__thiscall*)(WaveVoice*);
    return reinterpret_cast<Metric>(voice->table[7])(voice);
}

WaveVoice* selected_voice(SoundBankResource* resource, unsigned group) {
    if (!resource->values_7a0[group + 1]) return nullptr;
    auto* sample = *reinterpret_cast<SoundSample* const*>(resource->values_7a0[group]);
    return resource->voices[sample->index];
}

float sound_bank_child_metric(SoundBankResource* resource) {
    if (!resource->owns_parent) return 0.0f;
    const auto* parent = static_cast<const std::uint32_t*>(resource->parent);
    if (!parent) return 0.0f;
    const auto mode = parent[7];
    if (mode < 2) {
        auto* voice = selected_voice(resource, 4u * mode);
        return voice ? voice_metric(voice) : 0.0f;
    }
    if (mode == 2) {
        const auto* bank = resource->bank;
        const auto count = bank->sample_count;
        for (std::int32_t index = 0; index < count; ++index) {
            if (resource->voices[index] && !bank->ordered_samples[index]->value_a4)
                return voice_metric(resource->voices[index]);
        }
    }
    return 0.0f;
}

float sound_bank_zero_metric(SoundBankResource* resource) {
    auto* voice = selected_voice(resource, 0);
    return voice ? voice_metric(voice) : 1.0f;
}

float load_float(const void* storage) {
    float value;
    std::memcpy(&value, storage, sizeof(value));
    return value;
}

template<bool ModeOne>
long double sound_bank_rate(SoundBankResource* resource) {
    const auto key = resource->key;
    const auto* bank = resource->bank;
    const auto* rates = ModeOne ? bank->values_184c : bank->values_182c;
    auto rate = static_cast<long double>(load_float(resource->unknown_18)) / load_float(&rates[key]);
    if constexpr (ModeOne) rate *= load_float(resource->unknown_18 + 8);
    return rate < 0.25L ? 0.25L : rate;
}

long double parent_metric(void* parent) {
    auto* voice = static_cast<WaveVoice**>(parent)[1];
    using Metric = long double (__thiscall*)(WaveVoice*);
    return voice ? reinterpret_cast<Metric>(voice->table[7])(voice) : 0.0L;
}

template<bool ModeOne>
long double sound_bank_blend(SoundBankResource* resource) {
    const auto* bank = resource->bank;
    const auto* endpoints = bank->values_186c + (ModeOne ? 2 : 0);
    const auto low = load_float(endpoints);
    const auto difference = (static_cast<long double>(load_float(endpoints + 1)) - low)
        * load_float(resource->unknown_18 + 4);
    if constexpr (!ModeOne) {
        return difference + low;
    } else {
        auto* parent = resource->parent;
        const auto linear = difference + low;
        const float rounded = static_cast<float>(linear);
        if (!parent || static_cast<const std::uint32_t*>(parent)[7] != 0) return linear;

        const auto metric = parent_metric(parent);
        return metric > 0.75L ? (metric - 0.75L) * rounded * 4.0L : 0.0L;
    }
}
}

namespace menus {
float __fastcall sound_bank_child_metric_004ec170(SoundBankResource* resource, void*) {
    return sound_bank_child_metric(resource);
}

long double __fastcall sound_bank_zero_rate_004ecb70(SoundBankResource* resource, void*) {
    return sound_bank_rate<false>(resource);
}

long double __fastcall sound_bank_zero_blend_004ecba0(SoundBankResource* resource, void*) {
    return sound_bank_blend<false>(resource);
}

float __fastcall sound_bank_zero_metric_004ec610(SoundBankResource* resource, void*) {
    return sound_bank_zero_metric(resource);
}

long double __fastcall sound_bank_one_rate_004ecdb0(SoundBankResource* resource, void*) {
    return sound_bank_rate<true>(resource);
}

long double __fastcall sound_bank_one_blend_004ecde0(SoundBankResource* resource, void*) {
    return sound_bank_blend<true>(resource);
}

long double __fastcall sound_bank_parent_metric_004f03d0(void* parent, void*) {
    return parent_metric(parent);
}

}

namespace server {
float __fastcall sound_bank_child_metric_004ebc80(SoundBankResource* resource, void*) {
    return sound_bank_child_metric(resource);
}

float __fastcall sound_bank_zero_metric_004ec120(SoundBankResource* resource, void*) {
    return sound_bank_zero_metric(resource);
}

long double __fastcall sound_bank_zero_rate_004ec680(SoundBankResource* resource, void*) {
    return sound_bank_rate<false>(resource);
}

long double __fastcall sound_bank_zero_blend_004ec6b0(SoundBankResource* resource, void*) {
    return sound_bank_blend<false>(resource);
}

long double __fastcall sound_bank_one_rate_004ec8c0(SoundBankResource* resource, void*) {
    return sound_bank_rate<true>(resource);
}

long double __fastcall sound_bank_one_blend_004ec8f0(SoundBankResource* resource, void*) {
    return sound_bank_blend<true>(resource);
}

long double __fastcall sound_bank_parent_metric_004efee0(void* parent, void*) {
    return parent_metric(parent);
}
}
}
