#include "../platform/msvc_alias.h"
#include "sound_bank_playback_control.h"

NR_ASSERT_X87_80();

namespace nr2003 {
namespace {
using menus::SoundBankResource;
using menus::SoundSample;
using menus::WaveVoice;

template<bool Blend>
void transition_group(SoundBankResource* resource, unsigned group, std::int32_t remaining, WaveVoice* source = nullptr) {
    if (remaining <= 0) return;
    auto* samples = reinterpret_cast<SoundSample* const*>(resource->values_7a0[group]);
    do {
        auto* sample = *samples++;
        if constexpr (Blend) {
            using Metric = long double (__thiscall*)(WaveVoice*);
            using SetLevel = void (__thiscall*)(WaveVoice*, float);
            const auto metric = reinterpret_cast<Metric>(source->table[7]);
            auto* destination = resource->voices[sample->index];
            void* const volatile* destinationTable = destination->table;
            const float level = static_cast<float>(1.0L - metric(source));
            reinterpret_cast<SetLevel>(destinationTable[6])(destination, level);
        } else {
            using Reset = void (__thiscall*)(WaveVoice*);
            auto* voice = resource->voices[sample->index];
            reinterpret_cast<Reset>(voice->table[5])(voice);
        }
    } while (--remaining);
}

void transition_sound_bank_children(SoundBankResource* resource, std::uint32_t previous, std::uint32_t next) {
    if (next > 1) return;
    const unsigned group = 4 * next;
    const auto count = static_cast<std::int32_t>(resource->values_7a0[group + 1]);
    if (!count) return;
    if (previous == (next ^ 1u)) {
        const unsigned sourceGroup = 4 * previous;
        if (!resource->values_7a0[sourceGroup + 1]) return;
        const auto sourceIndex = (*reinterpret_cast<SoundSample* const*>(resource->values_7a0[sourceGroup]))->index;
        if (count > 0) transition_group<true>(resource, group, count, resource->voices[sourceIndex]);
        const auto secondCount = static_cast<std::int32_t>(resource->values_7a0[group + 3]);
        if (secondCount > 0)
            transition_group<true>(resource, group + 2, secondCount, resource->voices[sourceIndex]);
    } else {
        transition_group<false>(resource, group, count);
        transition_group<false>(resource, group + 2, static_cast<std::int32_t>(resource->values_7a0[group + 3]));
    }
}
}

namespace menus {
void __fastcall transition_sound_bank_children_004eaea0(
    SoundBankResource* resource, void*, std::uint32_t previous, std::uint32_t next) {
    transition_sound_bank_children(resource, previous, next);
}
}

namespace server {
void __fastcall transition_sound_bank_children_004ea9b0(
    SoundBankResource* resource, void*, std::uint32_t previous, std::uint32_t next) {
    transition_sound_bank_children(resource, previous, next);
}
}
}
