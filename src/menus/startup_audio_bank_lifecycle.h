#pragma once
#include "../platform/msvc_alias.h"

#include "sound_bank_layout.h"
#include "runtime/rts_startup.h"

namespace nr2003::menus { struct SoundBankResource; }

namespace nr2003::menus::sound_bank_startup {

constexpr int resource_count = 41;
constexpr int bank_count = 5;

#pragma pack(push, 1)
struct ModelBankDescriptor {
    SoundBank bank;
    SoundFieldPtr<SoundBankResource*> resources[4];
    std::int32_t resource_count;
    std::uint8_t load_failed;
    SoundFieldPtr<const char*> filename;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ModelBankDescriptor) == 0x1899), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelBankDescriptor, resources) == 0x1880 &&
    offsetof(ModelBankDescriptor, resource_count) == 0x1890 &&
    offsetof(ModelBankDescriptor, load_failed) == 0x1894 &&
    offsetof(ModelBankDescriptor, filename) == 0x1895), "");

template<auto LoadResource, auto ReleaseResource, auto ReadBank, auto LoadSample, auto CreateBank>
std::int32_t load_sound_banks(SoundBank* banks, SoundBank& engine, void* volatile* instances,
    const char* const* names, const char* directory, const char* engine_name) {
    for (int index = 0; index < resource_count; ++index) {
        if (LoadResource(index) != 0) continue;
        while (index != 0) ReleaseResource(--index);
        return 0;
    }
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) != 1 ||
        static_cast<int>(::fileChDir(directory)) != 1) return 1;

    for (int index = 1; index < bank_count; ++index) {
        ::PapyFile* file;
        if (static_cast<int>(::libfileOpenRead(&file, names[index - 1])) == 0) continue;
        auto& bank = static_cast<volatile SoundBank&>(banks[index]);
        ReadBank(&banks[index], nullptr, file);
        ::fileClose(file);
        for (int sample = 0; sample < bank.sample_count; ++sample) {
            if (LoadSample(bank.ordered_samples[sample], nullptr) != 1) return 0;
        }
        instances[index] = CreateBank(&banks[index], 0, 0);
    }

    ::PapyFile* file;
    if (static_cast<int>(::libfileOpenRead(&file, engine_name)) != 0) {
        ReadBank(&engine, nullptr, file);
        ::fileClose(file);
    } else {
        engine.sample_count = 0;
    }
    return 1;
}

inline void delete_sound_instance(void* instance) {
    auto** table = *static_cast<void** const volatile*>(instance);
    using Delete = void* (__thiscall*)(void*, std::uint32_t);
    reinterpret_cast<Delete>(table[0])(instance, 1);
}

inline void initialize_sound_sample(volatile SoundSample& sample, const void* const* methods) {
    for (auto& pair : sample.buffer_pairs) {
        for (auto& buffer : pair.buffers) {
            buffer.decoder_kind = 3;
            buffer.decoder = nullptr;
            buffer.table = methods;
        }
    }
    sample.filename[0] = '\0';
    sample.value_a0 = 0;
    sample.value_a4 = 0;
    sample.resource = nullptr;
    sample.flag_b8 = 1;
    sample.index = 0;
    sample.value_b0 = 0;
    sample.value_ac = 0;
}

inline void initialize_sound_bank(volatile SoundBank& bank, const void* const* methods) {
    for (auto& sample : bank.samples) initialize_sound_sample(sample, methods);
    bank.sample_count = 0;
    for (unsigned i = 0; i < 32; ++i)
        bank.ordered_samples[i] = const_cast<SoundSample*>(&bank.samples[i]);
}

// Main and Server 00411D20 initialize the normal bank before the alternate bank.
inline void initialize_model_bank_pair(volatile ModelBankDescriptor* pair, const void* const* methods) {
    static constexpr char normal[] = "winston.ces";
    static constexpr char alternate[] = "winston_nf.ces";
    auto& first = pair[0];
    initialize_sound_bank(first.bank, methods);
    first.resource_count = 0;
    first.resources[0] = nullptr;
    first.load_failed = 0;
    first.resources[1] = nullptr;
    first.filename = normal;
    first.resources[2] = nullptr;
    first.resources[3] = nullptr;

    auto& second = pair[1];
    initialize_sound_bank(second.bank, methods);
    second.resources[0] = nullptr;
    second.resource_count = 0;
    second.resources[1] = nullptr;
    second.load_failed = 0;
    second.resources[2] = nullptr;
    second.filename = alternate;
    second.resources[3] = nullptr;
}

inline void destroy_sound_buffer(volatile SoundBuffer& buffer, const void* const* methods) {
    buffer.table = methods;
    if (void* decoder = buffer.decoder) ::_memFree(decoder);
}

inline void destroy_sound_bank(volatile SoundBank& bank, const void* const* methods) {
    for (unsigned i = 32; i != 0;) {
        auto& sample = bank.samples[--i];
        if (void* instance = sample.resource) delete_sound_instance(instance);
        sample.resource = nullptr;
        for (unsigned pair = 2; pair != 0;) {
            auto& buffers = sample.buffer_pairs[--pair].buffers;
            destroy_sound_buffer(buffers[1], methods);
            destroy_sound_buffer(buffers[0], methods);
        }
    }
}

inline void destroy_model_bank_pair(volatile ModelBankDescriptor* pair, const void* const* methods) {
    destroy_sound_bank(pair[1].bank, methods);
    destroy_sound_bank(pair[0].bank, methods);
}

inline void release_buffer_pair(volatile SoundBufferPair& pair) {
    for (auto& buffer : pair.buffers) {
        if (void* decoder = buffer.decoder) {
            ::_memFree(decoder);
            buffer.decoder = nullptr;
        }
        buffer.decoder_kind = 3;
    }
}

template<auto ReleaseResource, auto ReleaseSample>
void release_sound_banks(volatile SoundBank* banks, volatile SoundBank& engine, void* volatile* instances) {
    for (int index = resource_count; index != 0;) ReleaseResource(--index);

    for (int index = 0; index < bank_count; ++index) {
        if (auto* instance = instances[index]) {
            delete_sound_instance(instance);
            instances[index] = nullptr;
        }
        auto& bank = banks[index];
        for (int sample = 0; sample < bank.sample_count; ++sample) {
            ReleaseSample(bank.ordered_samples[sample], nullptr);
            release_buffer_pair(bank.ordered_samples[sample]->buffer_pairs[0]);
            release_buffer_pair(bank.ordered_samples[sample]->buffer_pairs[1]);
        }
    }
    for (int sample = 0; sample < engine.sample_count; ++sample) {
        release_buffer_pair(engine.ordered_samples[sample]->buffer_pairs[0]);
        release_buffer_pair(engine.ordered_samples[sample]->buffer_pairs[1]);
    }
}

}
