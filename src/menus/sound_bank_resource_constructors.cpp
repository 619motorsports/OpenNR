#include "sound_bank_resource.h"

namespace nr2003 {
namespace {

using menus::SoundBank;
using menus::SoundBankResource;
using menus::SoundSample;
using menus::WaveVoice;

template<auto Initialize, auto Classify>
SoundBankResource* initialize_sound_bank_zero(
    SoundBankResource* resource, SoundBank* bank, std::uint32_t key, void** table) {
    Initialize(resource, nullptr, bank);
    resource->table = table;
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
                            const auto route = Classify(sample, first, second);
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
                const auto route = Classify(sample, 1, second);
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

template<auto Initialize, auto Classify>
SoundBankResource* initialize_sound_bank_one(
    SoundBankResource* resource, SoundBank* bank, std::uint32_t key, void** table) {
    Initialize(resource, nullptr, bank);
    resource->table = table;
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
                        const auto route = Classify(sample, first, second);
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

} // namespace

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {

SoundBankResource* __fastcall initialize_sound_bank_zero_004ec2b0(
    SoundBankResource* resource, void*, SoundBank* bank, std::uint32_t key) {
    return initialize_sound_bank_zero<initialize_sound_bank_base_004ea810, classify_sound_bank_route_004ec250>(
        resource, bank, key, sound_bank_zero_table_006f396c);
}

SoundBankResource* __fastcall initialize_sound_bank_one_004ecc20(
    SoundBankResource* resource, void*, SoundBank* bank, std::uint32_t key) {
    return initialize_sound_bank_one<initialize_sound_bank_base_004ea810, classify_sound_bank_route_004ec250>(
        resource, bank, key, sound_bank_one_table_006f39b0);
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

#else
namespace server {

extern unsigned char server_zero_state_00760000[0x84f000];
SoundBankResource* __fastcall initialize_sound_bank_base_004ea320(SoundBankResource*, void*, SoundBank*);

namespace {

menus::SoundBankPool* sound_bank_pool() {
    auto* const published = server_zero_state_00760000 + (0x00a4a81c - 0x00760000);
    return *reinterpret_cast<menus::SoundBankPool* volatile*>(published);
}

menus::SoundBankEntry* take_sound_bank_entry() {
    auto* const pool = sound_bank_pool();
    auto* const first = pool->first;
    if (first == pool->last) return nullptr;
    pool->first = static_cast<volatile menus::SoundBankEntry*>(first)->next;
    return first;
}

void return_sound_bank_entry(menus::SoundBankEntry* entry) {
    auto* const pool = sound_bank_pool();
    auto* const last = pool->last;
    pool->last = entry;
    static_cast<volatile menus::SoundBankEntry*>(last)->next = entry;
}

}

menus::SoundBankEntry* __cdecl allocate_sound_bank_zero_004ec6d0(std::uint32_t) {
    return take_sound_bank_entry();
}

void __cdecl free_sound_bank_zero_004ec6f0(menus::SoundBankEntry* entry, std::uint32_t) {
    return_sound_bank_entry(entry);
}

menus::SoundBankEntry* __cdecl allocate_sound_bank_one_004ec950(std::uint32_t) {
    return take_sound_bank_entry();
}

void __cdecl free_sound_bank_one_004ec970(menus::SoundBankEntry* entry, std::uint32_t) {
    return_sound_bank_entry(entry);
}

// Server 004EBDC0 and 004EC730 keep their own tables and allocator.
SoundBankResource* __fastcall initialize_sound_bank_zero_004ebdc0(
    SoundBankResource* resource, void*, SoundBank* bank, std::uint32_t key) {
    return initialize_sound_bank_zero<initialize_sound_bank_base_004ea320, classify_sound_bank_route_004ebd60>(
        resource, bank, key, sound_bank_zero_table_006f296c);
}

SoundBankResource* __fastcall initialize_sound_bank_one_004ec730(
    SoundBankResource* resource, void*, SoundBank* bank, std::uint32_t key) {
    return initialize_sound_bank_one<initialize_sound_bank_base_004ea320, classify_sound_bank_route_004ebd60>(
        resource, bank, key, sound_bank_one_table_006f29b0);
}

// Server 004EA4A0. The two modes take storage from the same pool.
void* __cdecl create_sound_bank_resource_004ea4a0(void* bank, std::int32_t kind, std::uint32_t key) {
    if (kind == 0) {
        auto* const entry = allocate_sound_bank_zero_004ec6d0(sizeof(SoundBankResource));
        return entry ? initialize_sound_bank_zero_004ebdc0(
            reinterpret_cast<SoundBankResource*>(entry), nullptr, static_cast<SoundBank*>(bank), key) : nullptr;
    }
    if (kind == 1) {
        auto* const entry = allocate_sound_bank_one_004ec950(sizeof(SoundBankResource));
        return entry ? initialize_sound_bank_one_004ec730(
            reinterpret_cast<SoundBankResource*>(entry), nullptr, static_cast<SoundBank*>(bank), key) : nullptr;
    }
    return nullptr;
}

}
#endif
} // namespace nr2003
