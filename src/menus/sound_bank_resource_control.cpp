#include "sound_bank_resource.h"

#include <cstring>

namespace nr2003 {
namespace {
using menus::SoundBankResource;
using menus::SoundSample;
using menus::WaveVoice;

__forceinline void reset_sound_bank_children(SoundBankResource* resource) {
    auto* bank = resource->bank;
    auto remaining = static_cast<volatile std::int32_t&>(bank->sample_count);
    auto cursor = reinterpret_cast<std::uintptr_t>(resource->voices);
    while (remaining > 0) {
        auto* voice = *reinterpret_cast<WaveVoice* volatile*>(cursor);
        if (voice) {
            using Reset = void (__thiscall*)(WaveVoice*);
            auto* table = voice->table;
            reinterpret_cast<Reset>(table[5])(voice);
        }
        cursor += 4;
        --remaining;
    }
}

__forceinline void select_sound_bank_buckets(SoundBankResource* resource) {
    const auto first = static_cast<volatile std::uint8_t&>(resource->unknown_7c1) == 0 ? 1u : 0u;
    const auto second = resource->enabled == 0 ? 1u : 0u;
    resource->values_790[1] = resource->routed[0][first][second].count;
    resource->values_790[0] = reinterpret_cast<std::uintptr_t>(resource->routed[0][first][second].samples);
    resource->values_790[3] = resource->routed[1][first][second].count;
    resource->values_790[2] = reinterpret_cast<std::uintptr_t>(resource->routed[1][first][second].samples);
    resource->values_7a0[1] = resource->special[0][0][second].count;
    resource->values_7a0[0] = reinterpret_cast<std::uintptr_t>(resource->special[0][0][second].samples);
    resource->values_7a0[3] = resource->special[0][1][second].count;
    resource->values_7a0[2] = reinterpret_cast<std::uintptr_t>(resource->special[0][1][second].samples);
    resource->values_7a0[5] = resource->special[1][0][second].count;
    resource->values_7a0[4] = reinterpret_cast<std::uintptr_t>(resource->special[1][0][second].samples);
    resource->values_7a0[7] = resource->special[1][1][second].count;
    resource->values_7a0[6] = reinterpret_cast<std::uintptr_t>(resource->special[1][1][second].samples);
}

__forceinline void forward_sound_bank_value(SoundBankResource* resource, std::uint32_t value) {
    auto* parent = resource->parent;
    if (!parent) return;
    const auto mode = *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(parent) + 0x1C);
    if (mode == 0 || mode == 1) {
        const auto group = 4u * mode;
        auto remaining = static_cast<std::int32_t>(resource->values_7a0[group + 1]);
        const auto argument = value;
        if (remaining > 0) {
            auto cursor = resource->values_7a0[group];
            do {
                auto* sample = *reinterpret_cast<SoundSample* volatile*>(cursor);
                const auto index = static_cast<volatile std::uint32_t&>(sample->index);
                auto* voice = *reinterpret_cast<WaveVoice* volatile*>(reinterpret_cast<std::uintptr_t>(resource) + 0x610u + 4u * index);
                if (voice) {
                    using Forward = void (__thiscall*)(WaveVoice*, std::uint32_t);
                    auto* table = voice->table;
                    reinterpret_cast<Forward>(table[6])(voice, argument);
                }
                cursor += 4;
            } while (--remaining);
        }
        remaining = static_cast<std::int32_t>(resource->values_7a0[group + 3]);
        if (remaining > 0) {
            auto cursor = resource->values_7a0[group + 2];
            do {
                auto* sample = *reinterpret_cast<SoundSample* volatile*>(cursor);
                const auto index = static_cast<volatile std::uint32_t&>(sample->index);
                auto* voice = *reinterpret_cast<WaveVoice* volatile*>(reinterpret_cast<std::uintptr_t>(resource) + 0x610u + 4u * index);
                if (voice) {
                    using Forward = void (__thiscall*)(WaveVoice*, std::uint32_t);
                    auto* table = voice->table;
                    reinterpret_cast<Forward>(table[6])(voice, argument);
                }
                cursor += 4;
            } while (--remaining);
        }
    } else if (mode == 2) {
        auto* bank = resource->bank;
        auto remaining = static_cast<volatile std::int32_t&>(bank->sample_count);
        if (remaining <= 0) return;
        const auto argument = value;
        auto samples = reinterpret_cast<std::uintptr_t>(bank->ordered_samples);
        auto voices = reinterpret_cast<std::uintptr_t>(resource->voices);
        do {
            auto* voice = *reinterpret_cast<WaveVoice* volatile*>(voices);
            if (voice) {
                auto* sample = *reinterpret_cast<SoundSample* volatile*>(samples);
                if (static_cast<volatile std::uint32_t&>(sample->value_a4) == 0) {
                    using Forward = void (__thiscall*)(WaveVoice*, std::uint32_t);
                    auto* table = voice->table;
                    reinterpret_cast<Forward>(table[6])(voice, argument);
                }
            }
            samples += 4;
            voices += 4;
        } while (--remaining);
    }
}

std::uint8_t sound_bank_active(SoundBankResource* resource) {
    if (static_cast<std::int32_t>(resource->values_790[1]) <= 0) return 0;
    const auto* sample = *reinterpret_cast<SoundSample* const*>(resource->values_790[0]);
    if (!sample) return 0;
    auto* voice = resource->voices[sample->index];
    if (!voice) return 0;

    // The pending slot at +694 holds float bits on this path.
    const auto bits = reinterpret_cast<std::uintptr_t>(resource->pending[0].state);
    float weight;
    std::memcpy(&weight, &bits, sizeof(weight));
    if (!(weight > 0.0f)) return 0;
    using Active = std::uint8_t (__thiscall*)(WaveVoice*);
    return reinterpret_cast<Active>(voice->table[9])(voice) != 0;
}
}

namespace menus {

void __fastcall reset_sound_bank_children_004eb160(SoundBankResource* resource, void*) {
    reset_sound_bank_children(resource);
}

std::uint32_t __fastcall sound_bank_sentinel_004eb190(SoundBankResource*, void*) {
    return 0xFFFFFFFFu;
}

std::uint8_t __fastcall sound_bank_enabled_004eb4c0(SoundBankResource*, void*) {
    return 1;
}

std::uint8_t __fastcall sound_bank_active_004eb470(SoundBankResource* resource, void*) {
    return sound_bank_active(resource);
}

void __fastcall select_sound_bank_buckets_004eb1a0(SoundBankResource* resource, void*) {
    select_sound_bank_buckets(resource);
}

void __fastcall forward_sound_bank_value_004ec020(SoundBankResource* resource, void*, std::uint32_t value) {
    forward_sound_bank_value(resource, value);
}

}

namespace server {

void __fastcall reset_sound_bank_children_004eac70(SoundBankResource* resource, void*) {
    reset_sound_bank_children(resource);
}

std::uint32_t __fastcall sound_bank_sentinel_004eaca0(SoundBankResource*, void*) {
    return 0xFFFFFFFFu;
}

void __fastcall select_sound_bank_buckets_004eacb0(SoundBankResource* resource, void*) {
    select_sound_bank_buckets(resource);
}

std::uint8_t __fastcall sound_bank_enabled_004eafd0(SoundBankResource*, void*) {
    return 1;
}

std::uint8_t __fastcall sound_bank_active_004eaf80(SoundBankResource* resource, void*) {
    return sound_bank_active(resource);
}

void __fastcall forward_sound_bank_value_004ebb30(SoundBankResource* resource, void*, std::uint32_t value) {
    forward_sound_bank_value(resource, value);
}

}

}
