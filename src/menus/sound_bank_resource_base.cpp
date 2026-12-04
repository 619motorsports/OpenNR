#include "sound_bank_resource.h"
#include "wave_voice.h"

namespace nr2003 {
namespace {

using menus::SoundBank;
using menus::SoundBankResource;

SoundBankResource* initialize_sound_bank_fields(SoundBankResource* resource, SoundBank* bank,
                                                void** table) {
    resource->table = table;
    resource->bank = bank;
    for (auto& value : resource->values_7a0) value = 0;
    resource->parent = nullptr;
    for (auto& value : resource->values_790) value = 0;
    resource->enabled = 1;
    resource->flag = 0;
    for (std::uint32_t first = 0; first != 2; ++first) {
        for (std::uint32_t second = 0; second != 2; ++second) {
            resource->routed[0][first][second].count = 0;
            resource->routed[1][first][second].count = 0;
        }
    }
    for (std::uint32_t second = 0; second != 2; ++second) {
        resource->special[0][0][second].count = 0;
        resource->special[0][1][second].count = 0;
        resource->special[1][0][second].count = 0;
        resource->special[1][1][second].count = 0;
    }
    for (std::uint32_t index = 0; index != 32; ++index) {
        resource->pending[index].state = nullptr;
        resource->channels[index].enabled = 1;
        resource->channels[index].first_gain = 0x3F800000;
        resource->channels[index].index = 0xFFFFFFFF;
        resource->channels[index].second_gain = 0x3F800000;
        resource->voices[index] = nullptr;
    }
    resource->owns_parent = 0;
    return resource;
}

using menus::SoundSample;

__forceinline std::uint32_t classify_sound_bank_route(
    SoundSample* sample, std::int32_t first, std::int32_t second) {
    const auto first_value = static_cast<volatile std::uint32_t&>(sample->value_a0);
    if (first_value == (first ? 1u : 2u)) return first_value & 0xFFFFFF00u;
    const auto second_value = static_cast<volatile std::uint32_t&>(sample->value_ac);
    return (second_value & 0xFFFFFF00u) | static_cast<std::uint32_t>(second_value != (second ? 1u : 2u));
}

__forceinline std::uint32_t finish_sound_bank_base(float* output) {
    *reinterpret_cast<std::uint32_t*>(output) = 0x3F800000;
    return 0;
}

}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {

SoundBankResource* __fastcall initialize_sound_bank_base_004ea810(
    SoundBankResource* resource, void*, SoundBank* bank) {
    initialize_voice_base_004ecf90(reinterpret_cast<WaveVoice*>(resource), nullptr, 1.0f, 0);
    return initialize_sound_bank_fields(resource, bank, sound_bank_base_table_006f38fc);
}

std::uint32_t __stdcall classify_sound_bank_route_004ec250(
    SoundSample* sample, std::int32_t first, std::int32_t second) {
    return classify_sound_bank_route(sample, first, second);
}

std::uint32_t __fastcall finish_sound_bank_base_004ec2a0(SoundBankResource*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, float* output) {
    return finish_sound_bank_base(output);
}

}
#else

namespace server {

menus::WaveVoice* __fastcall initialize_voice_base_004ecaa0(
    menus::WaveVoice*, void*, std::uint32_t scale_bits, std::uint32_t mode);

// Server 004EA32E calls the same base initializer as the PCM voice.
SoundBankResource* __fastcall initialize_sound_bank_base_004ea320(
    SoundBankResource* resource, void*, SoundBank* bank) {
    initialize_voice_base_004ecaa0(reinterpret_cast<menus::WaveVoice*>(resource),
        nullptr, 0x3F800000u, 0u);
    return initialize_sound_bank_fields(resource, bank, sound_bank_base_table_006f28fc);
}

std::uint32_t __stdcall classify_sound_bank_route_004ebd60(
    SoundSample* sample, std::int32_t first, std::int32_t second) {
    return classify_sound_bank_route(sample, first, second);
}

std::uint32_t __fastcall finish_sound_bank_base_004ebdb0(SoundBankResource*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, float* output) {
    return finish_sound_bank_base(output);
}

}
#endif

}
