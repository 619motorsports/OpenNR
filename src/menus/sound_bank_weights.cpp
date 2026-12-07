#include "../platform/msvc_alias.h"
#include "sound_bank_playback_control.h"
#include "../network/socket_startup.h"
#include <cstring>

NR_ASSERT_X87_80();

namespace nr2003 {
namespace {
using menus::SoundBankPending;
using menus::SoundBankResource;
using menus::SoundCurvePoint;
using menus::SoundSample;

float get_weight(const SoundBankPending& pending) {
    return __builtin_bit_cast(float, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pending.state)));
}

void set_weight(SoundBankPending& pending, float value) {
    pending.state = reinterpret_cast<void*>(static_cast<std::uintptr_t>(__builtin_bit_cast(std::uint32_t, value)));
}

std::uint32_t curve_input(const std::uint8_t* bytes) {
    std::uint32_t word;
    std::memcpy(&word, bytes, sizeof(word));
    return word;
}

std::int32_t selected_count(const SoundBankResource& resource) {
    return static_cast<std::int32_t>(resource.values_790[1]);
}

SoundSample* const* selected_samples(const SoundBankResource& resource) {
    return reinterpret_cast<SoundSample* const*>(resource.values_790[0]);
}

void advance_gain(SoundBankResource& resource, std::uint32_t index, std::uint32_t now) {
    auto& channel = resource.channels[index];
    const bool enabled = channel.enabled != 0;
    const auto ticks = static_cast<std::int32_t>(now - channel.index);
    const auto change = static_cast<long double>(ticks) * __builtin_bit_cast(float, std::uint32_t(channel.first_gain));
    const auto gain = __builtin_bit_cast(float, std::uint32_t(channel.second_gain));
    const auto next = enabled ? change + gain : gain - change;
    channel.second_gain = __builtin_bit_cast(std::uint32_t, static_cast<float>(next));
    if (enabled ? next > 1.0L : next < 0.0L)
        channel.second_gain = enabled ? 0x3f800000u : 0u;
    channel.index = now;
}

template<auto Select, auto Tick, auto Evaluate>
float update_sound_bank_weights(SoundBankResource* resource) {
    Select(resource, nullptr);
    if (selected_count(*resource) <= 0) return 0.0f;
    const auto now = static_cast<std::uint32_t>(Tick());
    float total = 0.0f;
    std::int32_t index = 0;
    do {
        if (const auto* samples = selected_samples(*resource)) {
            const auto channel = samples[index]->index;
            if (resource->voices[channel]) advance_gain(*resource, channel, now);
        }
        auto& pending = resource->pending[index];
        if (auto* sample = selected_samples(*resource)[index]; sample && resource->voices[sample->index]) {
            auto& buffers = sample->buffer_pairs[0].buffers;
            SoundCurvePoint first, second;
            const auto a = Evaluate(&buffers[0], nullptr, &first, curve_input(resource->unknown_18), 0);
            const auto b = Evaluate(&buffers[1], nullptr, &second, curve_input(resource->unknown_18 + 4), 0);
            set_weight(pending, static_cast<float>(static_cast<long double>(second.output) * first.output));
            if (a || b) {
                const auto channel = selected_samples(*resource)[index]->index;
                const auto gain = __builtin_bit_cast(float, std::uint32_t(resource->channels[channel].second_gain));
                const auto weighted = static_cast<long double>(gain) * get_weight(pending);
                set_weight(pending, static_cast<float>(weighted));
                total = static_cast<float>(weighted + total);
            } else {
                set_weight(pending, -1.0f);
            }
        } else {
            set_weight(pending, -1.0f);
        }
    } while (++index < selected_count(*resource));

    constexpr auto epsilon = __builtin_bit_cast(float, 0x3727c5acu);
    const auto scale = static_cast<float>(1.0L / (static_cast<long double>(total) + epsilon));
    for (std::int32_t i = 0; i < selected_count(*resource); ++i) {
        auto& pending = resource->pending[i];
        set_weight(pending, static_cast<float>(static_cast<long double>(scale) * get_weight(pending)));
    }
    return total > 1.0f ? 1.0f : total;
}
}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {
float __fastcall update_sound_bank_weights_004eb260(SoundBankResource* resource, void*) {
    return update_sound_bank_weights<select_sound_bank_buckets_004eb1a0,
        network::interrupt_count_005f7cd0, evaluate_sound_buffer_curve_004e9ce0>(resource);
}
}

#else
namespace server {
std::uint32_t __cdecl interrupt_count_005f77e0();

float __fastcall update_sound_bank_weights_004ead70(SoundBankResource* resource, void*) {
    return update_sound_bank_weights<select_sound_bank_buckets_004eacb0,
        interrupt_count_005f77e0, evaluate_sound_buffer_curve_004e97f0>(resource);
}
}
#endif
}
