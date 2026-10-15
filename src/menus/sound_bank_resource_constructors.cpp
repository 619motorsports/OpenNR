#include "sound_bank_resource.h"

namespace nr2003::menus {

SoundBankResource* __fastcall initialize_sound_bank_zero_004ec2b0(
    SoundBankResource* resource, void*, SoundBank* bank, std::uint32_t key) {
    initialize_sound_bank_base_004ea810(resource, nullptr, bank);
    resource->table = sound_bank_zero_table_006f396c;
    resource->key = key;
    auto remaining = static_cast<volatile std::int32_t&>(bank->sample_count);
    auto cursor = reinterpret_cast<std::uintptr_t>(bank->ordered_samples);
    auto output = reinterpret_cast<std::uintptr_t>(resource->voices);
    while (remaining > 0) {
        auto* sample = *reinterpret_cast<SoundSample* volatile*>(cursor);
        auto* fields = static_cast<volatile SoundSample*>(sample);
        if (fields->value_a8 == 0 && fields->value_b0 == key) {
            auto* input = fields->resource;
            if (input) {
                using Clone = WaveVoice* (__thiscall*)(void*);
                auto* table = *static_cast<void***>(input);
                *reinterpret_cast<WaveVoice* volatile*>(output) = reinterpret_cast<Clone>(table[1])(input);
                if (fields->value_a4 == 0) {
                    for (std::int32_t first = 0; first != 2; ++first) {
                        for (std::int32_t second = 0; second != 2; ++second) {
                            const auto route = classify_sound_bank_route_004ec250(sample, first, second);
                            auto& bucket = resource->routed[(route & 0xFFu) ? 0 : 1][first][second];
                            const auto slot = reinterpret_cast<std::uintptr_t>(bucket.samples) + 4u * bucket.count;
                            *reinterpret_cast<SoundSample**>(slot) = sample;
                            bucket.count = bucket.count + 1;
                        }
                    }
                }
            }
        }
        output += 4;
        cursor += 4;
        --remaining;
    }

    remaining = static_cast<volatile std::int32_t&>(bank->sample_count);
    cursor = reinterpret_cast<std::uintptr_t>(bank->ordered_samples);
    while (remaining > 0) {
        auto* sample = *reinterpret_cast<SoundSample* volatile*>(cursor);
        auto* fields = static_cast<volatile SoundSample*>(sample);
        if (fields->value_a8 == 0 && fields->value_b0 == key && fields->resource) {
            const auto kind = fields->value_a4;
            for (std::int32_t second = 0; second != 2; ++second) {
                const auto route = classify_sound_bank_route_004ec250(sample, 1, second);
                if (kind == 1 || kind == 2) {
                    auto& bucket = resource->special[kind - 1][(route & 0xFFu) ? 0 : 1][second];
                    const auto slot = reinterpret_cast<std::uintptr_t>(bucket.samples) + 4u * bucket.count;
                    *reinterpret_cast<SoundSample**>(slot) = sample;
                    bucket.count = bucket.count + 1;
                }
            }
        }
        cursor += 4;
        --remaining;
    }
    return resource;
}

SoundBankResource* __fastcall initialize_sound_bank_one_004ecc20(
    SoundBankResource* resource, void*, SoundBank* bank, std::uint32_t key) {
    initialize_sound_bank_base_004ea810(resource, nullptr, bank);
    resource->table = sound_bank_one_table_006f39b0;
    resource->key = key;
    auto remaining = static_cast<volatile std::int32_t&>(bank->sample_count);
    auto cursor = reinterpret_cast<std::uintptr_t>(bank->ordered_samples);
    auto output = reinterpret_cast<std::uintptr_t>(resource->voices);
    while (remaining > 0) {
        auto* sample = *reinterpret_cast<SoundSample* volatile*>(cursor);
        auto* fields = static_cast<volatile SoundSample*>(sample);
        if (fields->value_a8 == 1 && fields->value_b0 == key && fields->value_a4 == 0) {
            auto* input = fields->resource;
            if (input) {
                using Clone = WaveVoice* (__thiscall*)(void*);
                auto* table = *static_cast<void***>(input);
                *reinterpret_cast<WaveVoice* volatile*>(output) = reinterpret_cast<Clone>(table[1])(input);
                for (std::int32_t first = 0; first != 2; ++first) {
                    for (std::int32_t second = 0; second != 2; ++second) {
                        const auto route = classify_sound_bank_route_004ec250(sample, first, second);
                        auto& bucket = resource->routed[(route & 0xFFu) ? 0 : 1][first][second];
                        const auto slot = reinterpret_cast<std::uintptr_t>(bucket.samples) + 4u * bucket.count;
                        *reinterpret_cast<SoundSample**>(slot) = sample;
                        bucket.count = bucket.count + 1;
                    }
                }
            }
        }
        output += 4;
        cursor += 4;
        --remaining;
    }
    return resource;
}

void* __cdecl create_sound_bank_resource_004ea990(void* bank, std::int32_t kind, std::uint32_t key) {
    if (kind == 0) {
        auto* entry = allocate_sound_bank_zero_004ecbc0(0x7C4);
        if (!entry) return nullptr;
        return initialize_sound_bank_zero_004ec2b0(
            reinterpret_cast<SoundBankResource*>(entry), nullptr, static_cast<SoundBank*>(bank), key);
    }
    if (kind == 1) {
        auto* entry = allocate_sound_bank_one_004ece40(0x7C4);
        if (!entry) return nullptr;
        return initialize_sound_bank_one_004ecc20(
            reinterpret_cast<SoundBankResource*>(entry), nullptr, static_cast<SoundBank*>(bank), key);
    }
    return nullptr;
}

}
